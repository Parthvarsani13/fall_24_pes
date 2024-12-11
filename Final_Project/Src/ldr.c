#include "ldr.h"
#include "stm32f091xc.h"
#include "usart.h"
#include <stdio.h>

#define LDR_ADC_CHANNEL    1  // ADC1 Channel 1 for PA1

void LDR_Init(void) {
	// Enable the clock for GPIOA (assuming LDR is connected to PA1)
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Configure PA1 as analog input
	GPIOA->MODER |= GPIO_MODER_MODER1;  // Set mode to analog for PA1

	// Enable the clock for ADC1
	RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;

	// Reset ADC1 to default state
	ADC1->CR = 0;

	// Configure the ADC
	ADC1->CFGR1 &= ~ADC_CFGR1_CONT;   // Set the ADC in single conversion mode
	ADC1->CFGR1 |= ADC_CFGR1_RES_0; // Set ADC resolution to 8 bits (change to 12 bits if required)

	// Enable the ADC
	ADC1->CR |= ADC_CR_ADEN;
	while (!(ADC1->ISR & ADC_ISR_ADRDY)) {
	}  // Wait until ADC is ready
}

uint16_t LDR_Read(void) {
	// Configure the ADC channel
	ADC1->CHSELR = (1 << LDR_ADC_CHANNEL); // Select the appropriate channel (Channel 1 for PA1)

	// Start a conversion
	ADC1->CR |= ADC_CR_ADSTART;

	// Wait for the conversion to complete
	while (!(ADC1->ISR & ADC_ISR_EOC)) {
	}  // Wait until conversion is complete

	// Read the conversion result
	uint16_t value = ADC1->DR;

	// Clear the end-of-conversion flag
	ADC1->ISR |= ADC_ISR_EOC;

	return value; // Return the ADC result (in the range 0-255 for 8-bit resolution)
}

void check_light_and_play_buzzer(void) {
	uint16_t ldr_value = LDR_Read();

	// If light is detected (ADC value above threshold), play the buzzer tone
	if (ldr_value > LIGHT_THRESHOLD) {
		play_buzzer();  // Play buzzer if light is detected
	} else {
		printf("\r\nlight not detected\r\n");
	}

	delay_ms(500);
}
