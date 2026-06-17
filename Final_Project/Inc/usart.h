/**
 * @file    usart.h
 * @brief   USART Initialization and Interrupt Function Declarations
 *
 *          This header file contains function prototypes for initializing and
 *          configuring the USART2 (Universal Synchronous Asynchronous Receiver
 *          Transmitter) peripheral. It includes functions for reading and writing
 *          characters or strings via USART2 and handling USART-based communication.
 *          The file also includes helper functions to tie USART functionality to
 *          the standard C library functions, such as `printf()` and `getchar()`.
 *
 * @version 1.0
 * @date    December 7th, 2024
 * @author  Parth Varsani
 */

#ifndef USART_H
#define USART_H

// Standard Library Includes
#include <stdint.h>  /**< Includes standard integer types (uint8_t, uint16_t, etc.) */
#include <stddef.h>  /**< Includes standard size-related types (size_t) */

// Private Macros for USART Configuration
#define USART_BAUD_RATE     19200        /**< Baud rate for communication (19200 bps) */
#define USART_STOP_BITS     1            /**< Number of stop bits (1 stop bit) */
#define SYSCLK              24000000     /**< System clock frequency (24 MHz) */
#define USART_DATA_BITS     8            /**< Data bits for USART communication (8 bits) */
#define USART_PARITY_ODD    1            /**< Parity configuration: 1 for Odd parity, 0 for Even parity */

/**
 * @brief   Initialize USART2 with the defined configuration parameters.
 *
 *          This function configures the USART2 peripheral with the following settings:
 *          - Baud rate: 19200
 *          - Data bits: 8
 *          - Stop bits: 1
 *          - Parity: Odd
 *          It also configures the necessary GPIO pins for TX and RX.
 */
void USART2_init(void);

/**
 * @brief   Write a single character via USART2.
 *
 * @param   ch The character to be transmitted.
 *
 * @return  None
 *
 *          This function transmits a single character via USART2. It waits for
 *          the transmit buffer to be empty before sending the next character.
 */
void USART2_Write(char ch);

/**
 * @brief   Read a single character from USART2.
 *
 * @return  char The character received from USART2.
 *
 *          This function waits for a character to be received via USART2 and
 *          returns the received character.
 */
char USART2_Read(void);

/**
 * @brief   Write a string of characters via USART2.
 *
 * @param   str The null-terminated string to be transmitted.
 *
 * @return  None
 *
 *          This function sends each character of the string via USART2 until
 *          a null terminator (`\0`) is encountered.
 */
void USART2_str(char *str);

/** Helper functions required for standard C library I/O functions */

/**
 * @brief   Required function for `printf()` to work with USART2.
 *
 * @param   ch The character to be printed.
 *
 * @return  int The transmitted character (used by `printf()`).
 *
 *          This function writes a single character to USART2 to support the
 *          `printf()` function. It is part of the standard C library's I/O system.
 */
int __io_putchar(int ch);

/**
 * @brief   Required function for `getchar()` to work with USART2.
 *
 * @return  int The character read from USART2.
 *
 *          This function reads a single character from USART2 to support the
 *          `getchar()` function. It is part of the standard C library's I/O system.
 */
int __io_getchar(void);

/**
 * @brief   Initialize the necessary GPIO for USART2 communication.
 *
 *          This function configures the GPIO pins for USART2 TX and RX, setting
 *          them to the appropriate alternate function mode.
 */
void gpio_init(void);

#endif // USART_H
