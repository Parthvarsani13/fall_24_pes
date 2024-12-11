/*
 * ldr.h
 *
 *  Created on: Dec 5, 2024
 *      Author: Parth Varsani
 */

#ifndef LDR_H_
#define LDR_H_

#include "stm32f091xc.h"
#include "buzzer.h"

#define LIGHT_THRESHOLD    100  // Threshold ADC value for light detection (adjust as needed)

void LDR_Init(void);
uint16_t LDR_Read(void);
void check_light_and_play_buzzer(void);

#endif /* LDR_H_ */
