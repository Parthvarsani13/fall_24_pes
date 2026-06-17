/**
 * @file    tmp36.h
 * @brief   TMP36 Temperature Sensor Function Declarations
 *
 *          This header file contains the function prototypes for initializing
 *          and reading data from the TMP36 temperature sensor. It includes
 *          functions to initialize the ADC, read ADC values, and calculate
 *          the temperature in Celsius from the ADC readings.
 *
 * @version 1.0
 * @date    December 7th, 2024
 * @author  Parth Varsani
 */

#ifndef TMP36_H_
#define TMP36_H_

// Standard Library Includes
#include "stm32f091xc.h"            /**< STM32F091 microcontroller-specific definitions and libraries */

/**
 * @brief   Initialize the ADC for reading from the TMP36 temperature sensor.
 *
 *          This function configures the ADC (Analog-to-Digital Converter)
 *          to read analog signals from the TMP36 temperature sensor. It
 *          sets up the appropriate registers to enable ADC functionality.
 */
void ADC_Init(void);

/**
 * @brief   Read the ADC value from the TMP36 sensor.
 *
 * @return  uint16_t The ADC value read from the TMP36 sensor. This value
 *          represents the analog voltage corresponding to the temperature.
 */
uint16_t ADC_Read(void);

/**
 * @brief   Calculate the temperature in Celsius from the ADC value.
 *
 * @param   adc_value The ADC value read from the TMP36 sensor.
 *
 * @return  float The calculated temperature in Celsius.
 *
 *          This function converts the ADC value to a temperature in Celsius
 *          using the TMP36 sensor's conversion characteristics (typically a
 *          known formula or lookup table depending on the sensor).
 */
float Calculate_Temperature(uint16_t adc_value);

#endif /* TMP36_H_ */
