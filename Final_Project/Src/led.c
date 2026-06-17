/**
 * @file    led.c
 * @brief   LED control logic: Turn ON/OFF the onboard LED and external LED.
 * @author  Parth Varsani
 * @date    December 11th, 2024
 */

// Standard Library Includes
#include <stdio.h>     	// Standard input-output library for printf

// Project-Specific Includes
#include "led.h"        // Header for LED control functions
#include "utilities.h"  // Utilities for GPIO configuration
#include "stm32f0xx.h"  // STM32F0 series microcontroller definitions

/**
 * @brief  Initializes the GPIO pins for controlling onboard and external LEDs.
 *         Configures GPIOA for onboard LED (PA5) and GPIOB for external LED.
 * @note   GPIOA (PA5) is used for the onboard LED, and GPIOB is configured for the external LED.
 */
void led_init(void) {
	// Enable clock for GPIOA (onboard LED) and GPIOB (external LED)
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN; // Enable GPIOA clock for onboard LED control
	RCC->AHBENR |= RCC_AHBENR_GPIOBEN; // Enable GPIOB clock for external LED control

	// Configure PA5 (USER LED) as output (GPIO Mode: Output)
	// This is for controlling the onboard LED (LD2)
	MODIFY_FIELD(GPIOA->MODER, GPIO_MODER_MODER5, ESF_GPIO_MODER_OUTPUT); // Set PA5 as output mode
}

/**
 * @brief  Turns the onboard LED on by setting the corresponding GPIO pin high.
 * @note   This function sets the PA5 pin high to turn on the onboard LED (LD2).
 */
void led_on(void) {
	// Set PA5 high to turn on the onboard LED (LD2)
	GPIOA->BSRR |= LD2_ON_MSK; 		// Set bit for LED ON
	printf("\r\nLed On\r\n"); // Print confirmation message to indicate the LED is on
}

/**
 * @brief  Turns the onboard LED off by setting the corresponding GPIO pin low.
 * @note   This function sets the PA5 pin low to turn off the onboard LED (LD2).
 */
void led_off(void) {
	// Set PA5 low to turn off the onboard LED (LD2)
	GPIOA->BSRR |= LD2_OFF_MSK; 	// Set bit for LED OFF
	printf("\r\nLed Off\r\n"); // Print confirmation message to indicate the LED is off
}
