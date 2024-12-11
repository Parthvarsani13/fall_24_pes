/*
 * buzzer.c
 *
 *  Created on: Dec 5, 2024
 *      Author: Parth Varsani
 */

#include "buzzer.h"

// Delay function (approx. 1 second)
void delay_ms(uint32_t ms) {
	for (uint32_t i = 0; i < ms * 8000; i++) {
		__NOP(); // No operation
	}
}

void buzzer_gpio_init(void) {
	// Enable clock for GPIOA
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Set PA5 as output (MODER: 01 for general purpose output)
	BUZZER_PORT->MODER |= (1 << (BUZZER_PIN * 2));

	// Set PA5 as push-pull (OTYPER: 0 for push-pull)
	BUZZER_PORT->OTYPER &= ~(1 << BUZZER_PIN);

	// Set PA5 to high speed (OSPEEDR: 11 for high speed)
	BUZZER_PORT->OSPEEDR |= (3 << (BUZZER_PIN * 2));

	// No pull-up, no pull-down for PA5 (PUPDR: 00 for no pull-up/down)
	BUZZER_PORT->PUPDR &= ~(3 << (BUZZER_PIN * 2));
}

void play_buzzer(void) {
	for (int i = 0; i < 5; i++) {
		BUZZER_PORT->ODR |= (1 << BUZZER_PIN);  // Turn on buzzer
		delay_ms(100);  // Wait for 1 second
		BUZZER_PORT->ODR &= ~(1 << BUZZER_PIN);  // Turn off buzzer
		delay_ms(100);  // Wait for 1 second
	}
}
