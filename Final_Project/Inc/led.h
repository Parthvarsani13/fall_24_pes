/**
 * @file    led.h
 * @brief   LED Control Function Declarations for PES Project
 *
 *          This header file contains the function prototypes and macros for controlling
 *          the onboard user LED. It includes functions for initializing the LED GPIO,
 *          turning the LED on and off, and bitwise operations for manipulating the LED's
 *          GPIO registers.
 *
 * @version 1.0
 * @date    December 11th, 2024
 * @author  Parth Varsani
 */

#ifndef LED_H_
#define LED_H_

// Standard Library Includes
#include "stm32f0xx.h"           /**< STM32F0 microcontroller-specific definitions and libraries */

/** Private Macros for LED Control */

// On-board user LED connected to pin PA5 (D13)
#define USER_LED 5                /**< On-board LED is connected to D13 (PA5) pin */

/** Bit masks for controlling the GPIO BSRR (Bit Set/Reset Register) */
#define GPIO_BSRR_BS_5 (0x00000020U)  /**< Set bit 5 of GPIOA to turn the LED on */
#define GPIO_BSRR_BR_5 (0x00200000U)  /**< Reset bit 5 of GPIOA to turn the LED off */

/** Macros for turning the LED on and off */
#define LD2_OFF_MSK (1 << 21)        /**< Mask for setting PA5 (USER LED) low */
#define LD2_ON_MSK  (1 << 5)         /**< Mask for setting PA5 (USER LED) high */

/** Macro for modifying specific bits in a register */
#define MODIFY_FIELD(reg, field, value) \
   ((reg) = ((reg & ~(field ## _Msk)) | \
	           (((uint32_t) (value)  << field ## _Pos) & field ## _Msk)))

/** GPIO Modes */
#define ESF_GPIO_MODER_INPUT     (0)  /**< GPIO input mode */
#define ESF_GPIO_MODER_OUTPUT    (1)  /**< GPIO output mode */
#define ESF_GPIO_MODER_ALT_FUNC  (2)  /**< GPIO alternate function mode */
#define ESF_GPIO_MODER_ANALOG    (3)  /**< GPIO analog mode */

/** Macro to mark unused variables to avoid compiler warnings */
#define UNUSED(X)  (void)X          /**< Marks the variable X as unused */

/**
 * @brief   Initialize the GPIO for controlling the user LED.
 *
 *          This function configures the GPIO pin connected to the on-board LED
 *          (PA5) as an output pin and sets it to a known state (off initially).
 */
void led_init(void);

/**
 * @brief   Turn on the user LED.
 *
 *          This function sets the GPIO pin PA5 high, turning the LED on.
 */
void led_on(void);

/**
 * @brief   Turn off the user LED.
 *
 *          This function sets the GPIO pin PA5 low, turning the LED off.
 */
void led_off(void);

#endif /* LED_H_ */
