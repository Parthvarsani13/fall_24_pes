/**
 * @file	command.h
 * @brief	Command interpreter declarations
 * @author	Parth Varsani
 * @date	November 12th, 2024
 */

#ifndef COMMAND_H
#define COMMAND_H

// Private Library
#include "led.h"

// Function Declaration
void handle_command(void);						// Handles the command input by the user.
void process_command(int argc, char *argv[]);	// Processes the given command with its arguments.
void to_uppercase(char *str);					// Converts the given string to uppercase.
void print_menu(void);							// Displays the available commands to the user.
int is_valid_hex_address(char *addr_str);		// Will do start_addr validation

#endif
