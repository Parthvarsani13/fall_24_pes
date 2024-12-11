/*
 * tmp36.c
 *
 *  Created on: Dec 7, 2024
 *      Author: Parth Varsani
 */

#include "tmp36.h"

void ADC_Init(void) {
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;  // Enable GPIOA clock
	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN; // Enable ADC1 clock

	GPIOA->MODER |= GPIO_MODER_MODER0; // PA0 in analog mode

	ADC1->CR |= ADC_CR_ADCAL;           // Start ADC calibration
	while (ADC1->CR & ADC_CR_ADCAL)
		;    // Wait until calibration is complete

	ADC1->CFGR1 &= ~ADC_CFGR1_ALIGN;   // Right-aligned data
	ADC1->CFGR1 &= ~ADC_CFGR1_CONT;    // Single conversion mode

	ADC1->CHSELR = ADC_CHSELR_CHSEL1;  // Select ADC_IN1

	ADC1->CR |= ADC_CR_ADEN;           // Enable ADC
	while (!(ADC1->ISR & ADC_ISR_ADRDY))
		; // Wait until ADC is ready
}

uint16_t ADC_Read(void) {
	ADC1->CR |= ADC_CR_ADSTART;        // Start conversion
	while (!(ADC1->ISR & ADC_ISR_EOC))
		; // Wait for conversion complete
	return ADC1->DR;                   // Return ADC result
}

float Calculate_Temperature(uint16_t adc_value) {
	float v_ref = 3.3;  // Reference voltage
	float v_out = (adc_value * v_ref) / 4096.0; // Voltage from ADC value
	return ((v_out - 0.500) / 0.01);  // Convert to temperature in °C
}
