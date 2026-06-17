/**
 * @file    delay.h
 * @brief   Delay Utility Functions for PES Project
 *
 *          This header file provides the prototype for a millisecond
 *          delay function. The delay function is typically implemented
 *          using a timer or busy-wait loop and is useful for time-based
 *          operations in embedded systems.
 *
 * @version 1.0
 * @date    December 12th, 2024
 * @author  Parth Varsani
 */

#ifndef DELAY_H_
#define DELAY_H_

// Standard Library Includes
#include <stdint.h>         /**< For uint32_t type */
#include "stm32f091xc.h"    /**< For NOP */

/**
 * @brief   Create a delay in milliseconds.
 *
 * @param   ms Number of milliseconds to delay.
 *
 * @note    The implementation of this function depends on the system clock
 *          and underlying hardware (e.g., timers). It may use a busy-wait
 *          loop or hardware timer to achieve the delay.
 */
void delay_ms(uint32_t ms);

#endif /* DELAY_H_ */
