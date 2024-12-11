/*
 * buzzer.h
 *
 *  Created on: Dec 5, 2024
 *      Author: Parth Varsani
 */

#ifndef BUZZER_H_
#define BUZZER_H_

#include "stm32f091xc.h"

// Define the GPIO pin for the buzzer
#define BUZZER_PIN 0
#define BUZZER_PORT GPIOA

void buzzer_gpio_init(void);
void delay_ms(uint32_t ms);
void play_buzzer(void);

#endif /* BUZZER_H_ */
