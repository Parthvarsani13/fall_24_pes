/**
 * @file	command.c
 * @brief	Implements command processing and handling logic. It supports commands such as Echo, LED control, and HEX dump.
 *          The user can input commands via USART, and the program will process and execute them.
 * @author	Parth Varsani
 * @date	November 12th, 2024
 */

// Default Standard Library
#include <stdio.h>
#include <string.h> // // String manipulation functions (strtok, strcmp, etc.)
#include <ctype.h>	// Character handling functions (toupper)
#include <stdlib.h> // General utility functions (strtoul)

// Private Library
#include "usart.h"
#include "command.h"
#include "hexdump.h"
#include "buzzer.h"
#include "ldr.h"
#include "i2c.h"
#include "bme.h"
#include "dht11.h"
#include "tmp36.h"
#include "test.h"

#define MAX_CMD_LENGTH 128 // Maximum command length to handle
#define MAX_ARGS 10		   // Maximum number of arguments to handle

// Global Declaration
char cmd_buffer[MAX_CMD_LENGTH]; // Buffer to store the command as we read characters

/**
 * @brief  Displays the available command menu to the user.
 *         It includes options for Echo, LED control, Hexdump, and Help.
 */
void print_menu(void) {
	printf("+---------------------------------------+\r\n");
	printf("|     Welcome to Temperature System     |\r\n");
	printf("+---------------------------------------+\r\n");
	printf("|                                       |\r\n");
	printf("|       Please select an option:        |\r\n");
	printf("|                                       |\r\n");
	printf("|  +---------------------------------+  |\r\n");
	printf("|  | 'temp'   : Temperature C & F    |  |\r\n");
	printf("|  | 'test'   : Test all Options     |  |\r\n");
	printf("|  | 'help'   : List Options         |  |\r\n");
	printf("|  +---------------------------------+  |\r\n");
	printf("|                                       |\r\n");
	printf("+---------------------------------------+\r\n");
}

/**
 * @brief will validae the hex address
 * @ref took reference from ChatGPT to immplement this function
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
			return 0; // Invalid character found, return 0 (false)
		}
	}

	return 1; // All characters are valid, return 1 (true)
}

/**
 * @brief  Processes the received command and executes the appropriate actions.
 *         Supports commands: Echo, LED control, HEXDUMP, and Help.
 *
 * @param  argc  The number of arguments provided with the command.
 * @param  argv  The array of arguments (command and its arguments).
 */
void process_command(int argc, char *argv[]) {
	// Error Case Checking
	if (argc == 0 || argv[0] == NULL) {
		return;
	}

	// Make a copy of the first argument (command) and convert it to uppercase for comparison
	char command[MAX_CMD_LENGTH];
	strcpy(command, argv[0]);

	to_uppercase(command);
	// First argument is the command
	if (strcmp(command, "TEMP") == 0) {
		// Measure temperature using TMP36
		uint16_t adc_value = ADC_Read();  // ADC read function
		float temperature = (((Calculate_Temperature(adc_value)) - 32) * 5.0)
				/ 9.0; // Conversion to °C

		printf("\r\nTemp = %.2fC\r\n", temperature);
		display_temperature((int) temperature);

		if ((int) temperature > 40) {
			led_on();
			delay_ms(100);
			led_off();
		}

	} else if (strcmp(command, "HELP") == 0) {
		printf("\r\n");
		print_menu();
	} else if (strcmp(command, "TEST") == 0) {
		printf("\r\n");
		test_all();
	} else {
		printf("\r\nUnknown Command: %s\r\n", command);
	}
}

/**
 * @brief  Handles user input by reading the command, tokenizing it, and processing it.
 *         It supports reading characters from USART and interpreting commands.
 */
void handle_command(void) {
	size_t index = 0;
	char c;
	char *argv[MAX_ARGS];
	int argc;

	// will read from USART until the newline
	while (index < MAX_CMD_LENGTH - 1) {
		c = USART2_Read(); // read the character

		if (c != '\0') { // read until you got null char
			if (c == '\r' || c == '\n') {			// End of command on Enter
				cmd_buffer[index] = '\0'; // Null terminate the command

				if (index > 0) { // Only process if something was typed
								 // Tokenize the input into argc and argv
					argc = 0;
					char *token = strtok(cmd_buffer, " ");
					while (token != NULL && argc < MAX_ARGS) {
						argv[argc++] = token; // Store the token in argv array
						token = strtok(NULL, " ");
					}

					// Process the command with argc and argv
					process_command(argc, argv);
				}
				index = 0; // Reset index for the next command
				USART2_str("\r\033[32m$$ \033[0m");
			} else if (c == 8 || c == 127) { // Handle Backspace (ASCII 8) and Delete (ASCII 127)
				if (index > 0) {
					index--; // Decrement the index to "remove" the last character
					// Send backspace to USART to erase the character from terminal
					USART2_str("\b \b"); // Send backspace followed by space and another backspace to "erase" on terminal
				}
			} else {
				// Store the character in the buffer and echo it back
				cmd_buffer[index++] = c;
				USART2_Write(c); // Echo back the character
			}
		}
	}
}

/**
 * @brief  Converts a string to uppercase.
 *
 * @param  str  The string to be converted to uppercase.
 */
void to_uppercase(char *str) {
	while (*str) {
		*str = toupper((unsigned char )*str); // Convert each character to uppercase
		str++;
	}
}
