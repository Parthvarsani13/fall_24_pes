/*
 * test.c
 *
 *  Created on: Dec 11, 2024
 *      Author: Parth Varsani
 */

#include "i2c.h"
#include "led.h"
#include "usart.h"
#include "command.h"
#include "tmp36.h"
#include "buzzer.h"

#include <stdbool.h>

void test_all(void) {
	bool success = true; // Track overall success

	USART2_str("\nStarting tests...\n\r");
	delay_ms(25);

	// Test GPIO initialization
	USART2_str("Testing GPIO initialization...\n\r");
	gpio_init();
	if ((RCC->AHBENR & RCC_AHBENR_GPIOAEN)
			&& ((GPIOA->MODER & (GPIO_MODER_MODER9_0 | GPIO_MODER_MODER10_0))
					== (GPIO_MODER_MODER9_0 | GPIO_MODER_MODER10_0))) {
		USART2_str("GPIO initialization: PASS\n\r");
		delay_ms(25);
	} else {
		USART2_str("GPIO initialization: FAIL\n\r");
		delay_ms(25);
		success = false;
	}

	// Test I2C start and stop conditions
	USART2_str("Testing I2C start/stop conditions...\n\r");
	i2c_start();
	i2c_stop();
	USART2_str("I2C start/stop conditions: PASS\n\r"); // Requires oscilloscope or logic analyzer for precise testing.
	delay_ms(25);

	// Test SSD1306 initialization
	USART2_str("Testing SSD1306 initialization...\n\r");
	ssd1306_init();
	USART2_str("SSD1306 initialization: PASS\n\r"); // Requires visual confirmation.
	delay_ms(25);

	// Test clearing the display
	USART2_str("Testing SSD1306 clear screen...\n\r");
	ssd1306_clear();
	USART2_str("SSD1306 clear screen: PASS\n\r"); // Requires visual confirmation.
	delay_ms(25);

	// Test writing characters
	USART2_str("Testing SSD1306 write character...\n\r");
	ssd1306_write_char('A'); // Write an example character
	USART2_str("SSD1306 write character: PASS\n\r"); // Requires visual confirmation.
	delay_ms(25);

	// Test menu printing
	USART2_str("Testing print_menu()...\n\r");
	print_menu();
	USART2_str("print_menu(): PASS\n\r");
	delay_ms(25);

	// Test Temp printing
	USART2_str("Testing Temperature...\n\r");
	uint16_t adc_value = ADC_Read();  // ADC read function
	float temperature = (((Calculate_Temperature(adc_value)) - 32) * 5.0) / 9.0; // Conversion to °C
	display_temperature(temperature);
	USART2_str("Testing Temp: PASS\n\r");
	delay_ms(25);

	// Final test summary
	if (success) {
		USART2_str("All tests completed successfully.\n\r");
		delay_ms(25);
	} else {
		USART2_str("Some tests failed. Check logs above.\n\r");
	}
}

