/**
 * @file    command.h
 * @brief   Command Interpreter Declarations for PES Project
 *
 *          This header file provides function prototypes for handling
 *          and processing user commands. It includes utility functions
 *          for string manipulation, command validation, and displaying
 *          a menu of available commands to the user.
 *
 *          The command interpreter interacts with project-specific
 *          peripherals such as LEDs and provides a user-friendly
 *          interface for control and debugging.
 *
 * @note    Dependencies: Requires the "led.h" library for LED control.
 *
 * @version 1.0
 * @author  Parth Varsani
 * @date    December 11th, 2024
 */

#ifndef COMMAND_H
#define COMMAND_H

// Project-Specific Includes
#include "led.h"           /**< LED control functions and macros */

/**
 * @brief   Main handler for processing user commands.
 *
 *          This function reads user input from a terminal or communication
 *          interface, parses the command, and invokes the corresponding
 *          action or function.
 */
void handle_command(void);

/**
 * @brief   Process a parsed command and its arguments.
 *
 * @param   argc    Number of arguments, including the command itself.
 * @param   argv    Array of strings containing the command and its arguments.
 *
 * @note    This function validates and executes the command provided by the user.
 */
void process_command(int argc, char *argv[]);

/**
 * @brief   Convert a string to uppercase.
 *
 * @param   str Pointer to the null-terminated string to convert.
 *
 * @note    The function modifies the input string in place.
 */
void to_uppercase(char *str);

/**
 * @brief   Display the list of available commands.
 *
 *          This function prints a menu of commands to the user interface,
 *          providing instructions for interacting with the system.
 */
void print_menu(void);

/**
 * @brief   Validate a hexadecimal memory address.
 *
 * @param   addr_str Pointer to the string containing the address to validate.
 *
 * @return  int Returns 1 if the address is valid, 0 otherwise.
 */
int is_valid_hex_address(char *addr_str);

#endif // COMMAND_H
