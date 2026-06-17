/**
 * @file    command.c
 * @brief   Implements command processing and handling logic for user inputs via USART.
 *          Supports commands such as Echo, LED control, HEX dump, temperature measurement, and help.
 *          The program processes and executes commands entered by the user.
 *
 * @version 1.0
 * @date    December 11th, 2024
 * @author  Parth Varsani
 */

#include <stdio.h>     /**< Standard I/O functions (printf) */
#include <string.h>    /**< String manipulation functions (strtok, strcmp, etc.) */
#include <ctype.h>     /**< Character handling functions (toupper) */
#include <stdlib.h>    /**< General utility functions (strtoul) */

#include "usart.h"     /**< USART communication functions */
#include "command.h"   /**< Command processing functions and definitions */
#include "delay.h"     /**< Delay functions for timing */
#include "i2c.h"       /**< I2C communication functions */
#include "tmp36.h"     /**< TMP36 temperature sensor functions */
#include "test.h"      /**< Test functions for various options */

/** Constants */
#define MAX_CMD_LENGTH 128  /**< Maximum length of a command */
#define MAX_ARGS 10         /**< Maximum number of arguments in a command */

/** Global variable to store the incoming command */
char cmd_buffer[MAX_CMD_LENGTH]; /**< Buffer to store the command as we read characters */

/**
 * @brief   Displays the available command menu to the user.
 *          Lists the available options for the user to select.
 *
 * @return  None
 */
void print_menu(void) {
	printf("+---------------------------------------+\r\n");
	printf("|     Welcome to Temperature System     |\r\n");
	printf("+---------------------------------------+\r\n");
	printf("|                                       |\r\n");
	printf("|       Please select an option:        |\r\n");
	printf("|                                       |\r\n");
	printf("|  +---------------------------------+  |\r\n");
	printf("|  | 'temp'   : Temperature C        |  |\r\n");
	printf("|  | 'test'   : Test all Options     |  |\r\n");
	printf("|  | 'help'   : List Options         |  |\r\n");
	printf("|  +---------------------------------+  |\r\n");
	printf("|                                       |\r\n");
	printf("+---------------------------------------+\r\n");
}

/**
 * @brief   Validates if the given string is a valid hexadecimal address.
 *          This function checks if the address starts with '0x' or '0X' and ensures
 *          all characters are valid hexadecimal digits.
 *
 * @param   addr_str The address string to be validated.
 *
 * @return  1 if the address is valid, 0 otherwise.
 */
int is_valid_hex_address(char *addr_str) {
	// Skip the "0x" prefix if present
	if (addr_str[0] == '0' && (addr_str[1] == 'x' || addr_str[1] == 'X')) {
		addr_str += 2; // Skip the "0x" prefix
	}

	// Check each character in the address string
	for (int i = 0; addr_str[i] != '\0'; i++) {
		if (!((addr_str[i] >= '0' && addr_str[i] <= '9')
				|| (addr_str[i] >= 'a' && addr_str[i] <= 'f')
				|| (addr_str[i] >= 'A' && addr_str[i] <= 'F'))) {
			return 0; // Invalid character found
		}
	}

	return 1; // All characters are valid
}

/**
 * @brief   Processes the received command and executes the appropriate actions.
 *          Supports commands such as Echo, LED control, HEXDUMP, and Help.
 *
 * @param   argc The number of arguments provided with the command.
 * @param   argv The array of arguments (command and its arguments).
 *
 * @return  None
 */
void process_command(int argc, char *argv[]) {
	// Error check: Ensure the command has arguments
	if (argc == 0 || argv[0] == NULL) {
		return;
	}

	// Copy the command and convert it to uppercase for comparison
	char command[MAX_CMD_LENGTH];
	strcpy(command, argv[0]);
	to_uppercase(command);

	// Process the command based on the argument
	if (strcmp(command, "TEMP") == 0) {
		// Measure temperature using TMP36 sensor
		uint16_t adc_value = ADC_Read();  // Read ADC value from TMP36
		float temperature = (((Calculate_Temperature(adc_value)) - 32) * 5.0)
				/ 9.0; // Convert to Celsius

		// Print temperature and display it
		printf("\r\nTemp = %.2fC\r\n", temperature);
		display_temperature((int) temperature);

		// Control LED if temperature exceeds threshold
		if ((int) temperature > 40) {
			led_on();
			delay_ms(100);   // Wait for 100ms
			led_off();
		}

	} else if (strcmp(command, "HELP") == 0) {
		// Display help menu
		printf("\r\n");
		print_menu();

	} else if (strcmp(command, "TEST") == 0) {
		// Execute all tests
		printf("\r\n");
		test_all();

	} else {
		// Handle unknown command
		printf("\r\nUnknown Command: %s\r\n", command);
	}
}

/**
 * @brief   Handles user input by reading the command, tokenizing it, and processing it.
 *          It supports reading characters from USART and interpreting commands.
 *
 * @return  None
 */
void handle_command(void) {
	size_t index = 0;
	char c;
	char *argv[MAX_ARGS];  // Array to hold tokenized arguments
	int argc;               // Number of arguments

	// Read characters from USART until newline or max length is reached
	while (index < MAX_CMD_LENGTH - 1) {
		c = USART2_Read(); // Read character from USART

		if (c != '\0') {  // Ignore null character
			if (c == '\r' || c == '\n') {   // End of command (Enter key)
				cmd_buffer[index] = '\0';  // Null-terminate the command string

				if (index > 0) {  // Only process if there is input
					// Tokenize the input into arguments
					argc = 0;
					char *token = strtok(cmd_buffer, " ");
					while (token != NULL && argc < MAX_ARGS) {
						argv[argc++] = token; // Store each token as an argument
						token = strtok(NULL, " ");
					}

					// Process the command with its arguments
					process_command(argc, argv);
				}
				index = 0;  // Reset index for the next command
				USART2_str("\r\033[32m$$ \033[0m"); // Prompt the user for the next command
			} else if (c == 8 || c == 127) { // Handle Backspace (ASCII 8) and Delete (ASCII 127)
				if (index > 0) {
					index--;  // Decrement the index to "remove" last character
					USART2_str("\b \b"); // Send backspace to USART to erase character in terminal
				}
			} else {
				// Store character in the buffer and echo it back
				cmd_buffer[index++] = c;
				USART2_Write(c);  // Echo the character back to USART
			}
		}
	}
}

/**
 * @brief   Converts a string to uppercase.
 *
 * @param   str The string to be converted to uppercase.
 *
 * @return  None
 */
void to_uppercase(char *str) {
	// Convert each character in the string to uppercase
	while (*str) {
		*str = toupper((unsigned char )*str);
		str++;
	}
}
