/**
 * @file 	main.c
 * @brief	PES Project Fall-2024
 *
 * @author	Parth Varsani
 * @date	November 12th, 2024
 */

// Standard Library Includes
#include <stdlib.h>     	// Standard library for general utilities
#include <stdbool.h>    	// Library for boolean data type
#include <stdio.h>      	// Standard input-output library
#include <string.h>     	// String handling library

// Project-Specific Includes
#include "usart.h"      	// Header for USART initialization and functions
#include "circular_buffer.h"// Circular buffer implementation
#include "command.h"    	// Command handling functions
#include "led.h"        	// LED control functions
#include "buzzer.h"
#include "ldr.h"
#include "i2c.h"
#include "bme.h"
#include "dht11.h"
#include "tmp36.h"

/**
 * @brief 	Main entry point of the application.
 *          Initializes system components and enters the main loop.
 *
 * @return 	int Always returns 0 (should never reach here).
 */
int main(void) {

	// Initialize USART2 peripheral for communication
	USART2_init();

	// Initialize onboard LED for status control
	led_init();
//	bme_i2c_init();
	dht11_gpio_init();
	ADC_Init();
	ssd1306_init();
	// Clear terminal screen and print a welcome message
	printf("\033[H\033[J");  									// Clear screen

	// Display command menu to guide user interaction
	print_menu();

	// Display prompt to indicate readiness for user input
	USART2_str("\r\n\r\033[32m$$ \033[0m");  	// Prompt in green
	printf("\033[33mWelcome to PES Project 2024!\033[0m\n\r"); // Print welcome in yellow
	USART2_str("\r\033[32m$$ \033[0m");  	// Prompt in green

	welcome_print_oled();
	ssd1306_clear();          // Clear the screen

//	delay_ms(2000);

	ssd1306_clear();
	// Main execution loop, constantly processing commands
	while (1) {
		handle_command();  					// Process incoming user commands
	}

	return 0;
}
