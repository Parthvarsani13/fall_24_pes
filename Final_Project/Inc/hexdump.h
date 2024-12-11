/**
 * @file	hexdump.h
 * @brief	Hexdump function declarations
 * @author	Parth Varsani
 * @data	November 12th, 2024
 */

#ifndef HEXDUMP_H
#define HEXDUMP_H

// Default Standard Library
#include <stdint.h>

// function declaration
void hexdump(uint8_t *start_addr, uint32_t length);		// hexdump func declaration

#endif
