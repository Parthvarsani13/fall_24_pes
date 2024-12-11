/*
 * tmp36.h
 *
 *  Created on: Dec 7, 2024
 *      Author: Parth Varsani
 */

#ifndef TMP36_H_
#define TMP36_H_

#include "stm32f091xc.h"

void ADC_Init(void);
uint16_t ADC_Read(void);
float Calculate_Temperature(uint16_t adc_value);

#endif /* TMP36_H_ */
