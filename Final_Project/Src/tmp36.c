/*
 * @file	tmp36.c
 *
 *  Created on: Dec 7, 2024
 *      Author: Parth Varsani
 *
 * @brief  This file contains functions for initializing and reading data from the TMP36 temperature sensor.
 *         It includes ADC initialization, ADC value reading, and conversion of the ADC value to temperature.
 */

#include "tmp36.h" // Include TMP36 sensor header for function prototypes

/**
 * @brief  Initializes the ADC (Analog-to-Digital Converter) for reading the TMP36 sensor's output.
 *         Configures GPIO, calibrates the ADC, and sets the appropriate settings for single conversion mode.
 */
void ADC_Init(void) {
	// Enable clocks for GPIOA and ADC1 peripherals
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;   // Enable GPIOA clock
	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;  // Enable ADC1 clock

	// Configure PA0 as an analog input pin (ADC input channel)
	GPIOA->MODER |= GPIO_MODER_MODER0;   // Set PA0 in analog mode

	// Start ADC calibration process
	ADC1->CR |= ADC_CR_ADCAL;            // Initiate ADC calibration
	while (ADC1->CR & ADC_CR_ADCAL)
		// Wait for calibration to complete
		;

	// Configure ADC for right-aligned data and single conversion mode
	ADC1->CFGR1 &= ~ADC_CFGR1_ALIGN;    // Set data alignment to right (default)
	ADC1->CFGR1 &= ~ADC_CFGR1_CONT;     // Set ADC to single conversion mode

	// Select ADC channel 1 (PA1) for reading the TMP36 sensor
	ADC1->CHSELR = ADC_CHSELR_CHSEL1; // Select ADC_IN1 (PA1) as the input channel

	// Enable the ADC and wait for it to become ready
	ADC1->CR |= ADC_CR_ADEN;            // Enable the ADC
	while (!(ADC1->ISR & ADC_ISR_ADRDY))
		// Wait until ADC is ready
		;
}

/**
 * @brief  Starts an ADC conversion and waits for it to complete.
 *         Returns the ADC value that represents the sensor reading.
 * @return uint16_t The ADC result (raw sensor data).
 */
uint16_t ADC_Read(void) {
	// Start the ADC conversion process
	ADC1->CR |= ADC_CR_ADSTART;          // Initiate ADC conversion
	while (!(ADC1->ISR & ADC_ISR_EOC))
		// Wait for the conversion to complete
		;
	return ADC1->DR;                    // Return the ADC result (data register)
}

/**
 * @brief  Converts the raw ADC value into a temperature value in Celsius.
 *         The TMP36 sensor outputs a voltage proportional to the temperature,
 *         which is then converted to Celsius using the known formula.
 * @param  adc_value The raw ADC value (16-bit) obtained from ADC_Read().
 * @return float The calculated temperature in Celsius.
 */
float Calculate_Temperature(uint16_t adc_value) {
	float v_ref = 3.3;                     // Reference voltage (typically 3.3V)
	// Convert the ADC value to an output voltage (scaled to the reference voltage)
	float v_out = (adc_value * v_ref) / 4096.0; // Convert ADC value to voltage
	// Convert the output voltage to temperature in Celsius (TMP36: Vout = 500mV + 20mV/°C)
	return ((v_out - 0.500) / 0.01); // TMP36 has a 500mV offset and a 20mV/°C sensitivity
}
