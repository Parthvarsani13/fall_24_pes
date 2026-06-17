/**
 * @file    delay.c
 * @brief   Provides delay functions for time-based operations.
 *          Includes a function for generating approximate millisecond delays.
 *
 * @version 1.0
 * @date    December 5, 2024
 * @author  Parth Varsani
 */

#include "delay.h"  /**< Header file for delay functions */

/**
 * @brief   Generates a delay for a specified number of milliseconds.
 *          The function uses a simple loop to create an approximate delay.
 *
 * @param   ms The number of milliseconds to delay.
 *
 * @return  None
 *
 * @note    The delay time is approximate and depends on the system clock speed.
 *          For more accurate timing, hardware timers or interrupts should be used.
 */
void delay_ms(uint32_t ms) {
	// Loop to create the approximate delay
	for (uint32_t i = 0; i < ms * 8000; i++) {
		__NOP();  // No operation (used to create time delay)
	}
}
