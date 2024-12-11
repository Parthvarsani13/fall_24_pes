/**
 * @file	usart.h
 * @brief	USART initialization and interrupt function declarations
 * @author	Parth Varsani
 * @date	November 12th, 2024
 */

#ifndef USART_H
#define USART_H

// Default Standard Library
#include <stdint.h>
#include <stddef.h>

// Private Macros
// USART Configuration Parameters
#define USART_BAUD_RATE     19200		// Set baud rate to 19200
#define USART_STOP_BITS     1   		// 1 Stop bit
#define SYSCLK 				24000000	// System clock frequency (24 MHz)
#define USART_DATA_BITS 8
#define USART_PARITY_ODD 1    			// 1 for Odd, 0 for Even

// Function Declaration
void USART2_init(void);        	// Initializes USART2 with the defined parameters
void USART2_Write(char ch);		// Write via USART
char USART2_Read(void);			// Read from USART
void USART2_str(char *str);		// Write multiple char

// Helper functions to tie with standard C library
int __io_putchar(int ch);      	// Required for printf()
int __io_getchar(void);         // Required for getchar()


void gpio_init(void);

#endif // USART_H
