/**
 * @file    main.c
 * @brief   PES Project Fall-2024 Main Application File
 *
 *          This file contains the main function, which initializes
 *          the hardware and enters the main application loop.
 *          The application processes user commands and interacts
 *          with connected peripherals such as LED, TMP36, and an OLED display.
 *
 * @author  Parth Varsani
 * @date    December 11th, 2024
 * @ref		-> Circular Buffer & UART functions are taken from Existing Assignment 6 of PES
 * 			-> Used I2C Bit banging to communicate with SSD1306
 * 			-> Took help of AI Tool to generate good comments for header & source files
 */

// Standard Library Includes
#include <stdlib.h>         // Standard library for general utilities
#include <stdbool.h>        // Library for boolean data type
#include <stdio.h>          // Standard input-output library
#include <string.h>         // String handling library

// Project-Specific Includes
#include "usart.h"          // Header for USART initialization and communication
#include "circular_buffer.h"// Circular buffer implementation
#include "command.h"        // Command handling functions
#include "led.h"            // LED control functions
#include "delay.h"          // Delay function
#include "i2c.h"            // I2C interface functions
#include "tmp36.h"          // TMP36 analog temperature sensor functions

/**
 * @brief   Main entry point of the application.
 *
 *          The function initializes the system peripherals, clears
 *          the terminal display, and enters a loop to handle user
 *          commands and interact with peripherals.
 *
 * @return  int Always returns 0. This should typically never occur.
 */
int main(void) {
	// Initialize USART2 peripheral for communication
	USART2_init();

	// Initialize onboard LED for status indication
	led_init();

	// Initialize ADC for TMP36 or other analog sensors
	ADC_Init();

	// Initialize the SSD1306 OLED display
	ssd1306_init();

	// Clear terminal screen and print a welcome message
	printf("\033[H\033[J");                 // ANSI escape codes to clear screen
	printf("\033[33mWelcome to PES Project 2024!\033[0m\n\r"); // Welcome message in yellow
	USART2_str("\r\033[32m$$ \033[0m");             // Green prompt for user

	// Display welcome message on OLED
	welcome_print_oled();

	// Clear OLED display
	ssd1306_clear();

	// Main execution loop
	while (1) {
		handle_command();  // Process incoming user commands
	}

	return 0; // Code should never reach here in normal operation
}
