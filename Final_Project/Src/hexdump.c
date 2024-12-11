/**
 * @file    hexdump.c
 * @brief   Implementation of the hexdump function to print memory content in hexadecimal format.
 * @author  Parth Varsani
 * @date    November 12th, 2024
 */

// Standard Library Includes
#include <stdio.h>     		// Standard input-output functions for printing
#include <stdlib.h>    		// General utilities
#include <ctype.h>     		// For character handling (if needed in future enhancements)

// Project-Specific Includes
#include "hexdump.h"   		// Header for the hexdump function

// Private Macros
#define BYTES_PER_LINE 8  	// Number of bytes to display per line in the hexdump

/**
 * @brief  Prints the contents of memory starting from the specified address in hexadecimal format.
 *         Each line will display 8 bytes,
 *         followed by their corresponding ASCII representation (if needed).
 *
 * @param  start_addr  The starting memory address to begin the hexdump.
 * @param  length      The number of bytes to dump starting from the given address.
 */
void hexdump(uint8_t *start_addr, uint32_t length) {
	// Start with a newline before the dump output
	printf("\n\r");

	// Loop through the memory and print 8 bytes per line
	for (uint32_t i = 0; i < length; i++) {
		if (i % BYTES_PER_LINE == 0) {
			// Print the memory address at the beginning of each line, in the format 0000_0000
			printf("%04X_%04X  ", (unsigned int) (start_addr + i) >> 16,
					(unsigned int) (start_addr + i) & 0xFFFF);
		}

// Print the current byte in hexadecimal format
		printf("%02X ", start_addr[i]);

// If we've printed 8 bytes or it's the last byte, end the current line
		if ((i + 1) % BYTES_PER_LINE == 0 || i == length - 1) {
			printf("\r\n");  	// End line after every 8 bytes or the last byte
		}
	}
}
