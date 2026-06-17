/**
 * @file    usart.c
 * @brief   USART-related operations: initialization, interrupt handling,
 *          and integration with system I/O functions (putchar and getchar)
 *          for communication with the Nucleo board over USART.
 * @author  Parth Varsani
 * @date    December 11th, 2024
 */

// Standard Library Includes
#include <stdio.h>      		// Standard input-output library for printf/getchar

// Project-Specific Includes
#include "usart.h"      		// Header file for USART initialization and functions
#include "stm32f091xc.h" 		// STM32F091 MCU-specific definitions
#include "circular_buffer.h" 	// Circular buffer for TX and RX buffers

// Declare global circular buffers for transmit (TX) and receive (RX)
cbfifo_t tx_fifo, rx_fifo;

/**
 * @brief  Initializes USART2 peripheral for communication.
 *         Configures GPIO pins, baud rate, parity, and enables USART2 interrupts.
 */
void USART2_init(void) {
	// Enable clock for GPIOA (assumed to use PA2 for TX and PA3 for RX)
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Set PA2 (TX) and PA3 (RX) to alternate function (AF) mode for USART2
	GPIOA->MODER &= ~(GPIO_MODER_MODER2 | GPIO_MODER_MODER3); // Clear mode bits
	GPIOA->MODER |= (GPIO_MODER_MODER2_1 | GPIO_MODER_MODER3_1); // Set AF mode

	// Set alternate function (AF7) for PA2 (TX) and PA3 (RX)
	GPIOA->AFR[0] &=
			~(0xF << GPIO_AFRL_AFSEL2_Pos | 0xF << GPIO_AFRL_AFSEL3_Pos); // Clear AF bits
	GPIOA->AFR[0] |= (1 << GPIO_AFRL_AFSEL2_Pos) | (1 << GPIO_AFRL_AFSEL3_Pos);	// Set AF7

	// Enable clock for USART2 peripheral
	RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

	// Configure USART2 for 19200 baud rate, 8 data bits, odd parity, and 1 stop bit
	USART2->BRR = SYSCLK / USART_BAUD_RATE; // Set baud rate to 19200 for 24 MHz clock
	USART2->CR1 = USART_CR1_TE | USART_CR1_RE; // Enable transmitter and receiver

	// Configure parity
	if (USART_PARITY_ODD) {
		USART2->CR1 |= USART_CR1_PCE | USART_CR1_PS; // Odd parity
	} else {
		USART2->CR1 |= USART_CR1_PCE; // Even parity
	}

	USART2->CR1 &= ~USART_CR1_M1; // Set 8 data bits + 1 parity bit (M1 = 0, M0 = 1)
	USART2->CR1 |= USART_CR1_M0;

	// Configure stop bits (1 or 2)
	if (USART_STOP_BITS == 2) {
		USART2->CR2 |= USART_CR2_STOP_1;  // 2 stop bits
	} else {
		USART2->CR2 &= ~USART_CR2_STOP_1; // 1 stop bit
	}

	// Enable RX interrupt to handle incoming data
	USART2->CR1 |= USART_CR1_RXNEIE;
	USART2->CR1 |= USART_CR1_UE;              	 // Enable USART2

	// Initialize the circular buffers for TX and RX
	cbfifo_init(&tx_fifo);
	cbfifo_init(&rx_fifo);

	// Enable USART2 interrupt in NVIC and set priority to 2
	NVIC_EnableIRQ(USART2_IRQn);
	NVIC_SetPriority(USART2_IRQn, 2);
}

/**
 * @brief  Interrupt service routine for USART2.
 *         Handles both RX and TX interrupts.
 */
void USART2_IRQHandler(void) {
	// Disable global interrupts during ISR execution
	__disable_irq();

	// RXNE interrupt: data received
	if (USART2->ISR & USART_ISR_RXNE) {
		uint8_t received_byte = (uint8_t) (USART2->RDR); // Read received byte from RDR
		cbfifo_enqueue(&rx_fifo, &received_byte, 1); // Enqueue byte into RX FIFO
	}

	// TXE interrupt: ready to transmit data
	if (USART2->ISR & USART_ISR_TXE) {
		uint8_t byte;
		// Check if there is data to send in the TX FIFO
		if (cbfifo_length(&tx_fifo) > 0) {
			cbfifo_dequeue(&tx_fifo, &byte, 1); // Dequeue next byte from TX FIFO
			USART2->TDR = byte;                         // Transmit byte via TDR
		} else {
			// Disable TXE interrupt if no data to send
			USART2->CR1 &= ~USART_CR1_TXEIE;
		}
	}

	// Re-enable global interrupts after ISR
	__enable_irq();
}

/**
 * @brief  Write a single character to the TX buffer and trigger transmission.
 * @param  ch Character to be transmitted.
 * @ref	   timeout logic has been refrred from existing	example over web.
 */
void USART2_Write(char ch) {
	int timeout = 100000;   	// Timeout for ensuring space in the TX buffer

	// Wait for space in the TX buffer (with timeout)
	while (cbfifo_capacity(&tx_fifo) - cbfifo_length(&tx_fifo) == 0
			&& timeout-- > 0)
		;

	// If timeout occurs, reset the TX buffer
	if (timeout == 0) {
		cbfifo_init(&tx_fifo);  // Reinitialize TX buffer
		printf("TX buffer cleared after timeout\n"); // Debug message (optional)
	}

	// Enqueue the character to the TX FIFO
	cbfifo_enqueue(&tx_fifo, &ch, 1);

	// Enable TXE interrupt to start transmission
	USART2->CR1 |= USART_CR1_TXEIE;
}

/**
 * @brief  Transmit a string over USART2.
 * @param  str Pointer to the null-terminated string to transmit.
 */
void USART2_str(char *str) {
	// Transmit each character in the string
	while (*str) {
		USART2_Write(*str++);   				// Write each character
	}
}

/**
 * @brief  Read a character from the RX buffer.
 * @return The received character, or '\0' if no data is available.
 */
char USART2_Read(void) {
	uint8_t byte;
	// Check if RX buffer has data
	if (cbfifo_length(&rx_fifo) > 0) {
		cbfifo_dequeue(&rx_fifo, &byte, 1);    // Dequeue the received byte
		return (char) byte;                    // Return the received character
	}
	return '\0';  // Return null if no data available
}

/**
 * @brief  Overrides putchar for printf to send characters via USART2.
 * @param  ch Character to be transmitted.
 * @return Always returns 1.
 */
int __io_putchar(int ch) {
	USART2_Write((char) ch);   	// Transmit the character
	return 1;
}

/**
 * @brief  Overrides getchar for scanf to receive characters via USART2.
 * @return The received character.
 */
int __io_getchar(void) {
	return USART2_Read();  		// Receive and return a character from USART2
}
