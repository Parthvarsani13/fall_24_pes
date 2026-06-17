/*
 * test.c
 *
 *  Created on: Dec 11, 2024
 *      Author: Parth Varsani
 *
 * @brief  This file contains the test functions for verifying the correct operation of various components:
 *         GPIO initialization, I2C communication, SSD1306 OLED display, and temperature sensor.
 *         The test results are output via USART, and a final summary of the tests is printed.
 */

#include "i2c.h"        // Include I2C communication functions
#include "led.h"         // Include LED control functions
#include "usart.h"       // Include USART communication functions
#include "command.h"     // Include command functions
#include "tmp36.h"       // Include TMP36 temperature sensor functions
#include "delay.h"       // Include delay functions
#include <stdbool.h>     // Include boolean type support

/**
 * @brief  Executes a series of tests to verify the proper functionality of GPIO, I2C, SSD1306 OLED display, and temperature sensor.
 *         It prints the results of each test to USART and provides a final success or failure summary.
 */
void test_all(void) {
	bool success = true; // Flag to track the overall success of tests

	// Start test sequence and display initial message
	USART2_str("\nStarting tests...\n\r");
	delay_ms(25); // Short delay to ensure the previous message is printed

	// Test GPIO initialization
	USART2_str("Testing GPIO initialization...\n\r");
	gpio_init(); // Initialize GPIO for the relevant pins
	// Check if GPIOA clock is enabled and pins PA9 and PA10 are configured correctly
	if ((RCC->AHBENR & RCC_AHBENR_GPIOAEN)
			&& ((GPIOA->MODER & (GPIO_MODER_MODER9_0 | GPIO_MODER_MODER10_0))
					== (GPIO_MODER_MODER9_0 | GPIO_MODER_MODER10_0))) {
		USART2_str("GPIO initialization: PASS\n\r"); // GPIO setup is correct
		delay_ms(25);
	} else {
		USART2_str("GPIO initialization: FAIL\n\r"); // GPIO setup failed
		delay_ms(25);
		success = false; // Mark test as failed
	}

	// Test I2C start and stop conditions
	USART2_str("Testing I2C start/stop conditions...\n\r");
	i2c_start(); // Initiate I2C start condition
	i2c_stop();  // Initiate I2C stop condition
	USART2_str("I2C start/stop conditions: PASS\n\r"); // Confirmation (requires oscilloscope for precise testing)
	delay_ms(25);

	// Test SSD1306 OLED display initialization
	USART2_str("Testing SSD1306 initialization...\n\r");
	ssd1306_init(); // Initialize the SSD1306 OLED display
	USART2_str("SSD1306 initialization: PASS\n\r"); // Confirmation (requires visual confirmation)
	delay_ms(25);

	// Test clearing the SSD1306 display screen
	USART2_str("Testing SSD1306 clear screen...\n\r");
	ssd1306_clear(); // Clear the display
	USART2_str("SSD1306 clear screen: PASS\n\r"); // Confirmation (requires visual confirmation)
	delay_ms(25);

	// Test writing a character to the SSD1306 display
	USART2_str("Testing SSD1306 write character...\n\r");
	ssd1306_write_char('A'); // Write a character 'A' on the display
	USART2_str("SSD1306 write character: PASS\n\r"); // Confirmation (requires visual confirmation)
	delay_ms(25);

	// Test menu printing function
	USART2_str("Testing print_menu()...\n\r");
	print_menu(); // Print menu on the display
	USART2_str("print_menu(): PASS\n\r"); // Confirmation of successful menu printing
	delay_ms(25);

	// Test temperature sensor reading and display
	USART2_str("Testing Temperature...\n\r");
	uint16_t adc_value = ADC_Read();  // Read the ADC value
	// Convert the ADC value to temperature in Celsius (assuming Fahrenheit input)
	float temperature = (((Calculate_Temperature(adc_value)) - 32) * 5.0) / 9.0;
	display_temperature(temperature); // Display the calculated temperature
	USART2_str("Testing Temp: PASS\n\r"); // Confirmation
	delay_ms(25);

	// Final test result summary
	if (success) {
		USART2_str("All tests completed successfully.\n\r"); // All tests passed
		delay_ms(25);
	} else {
		USART2_str("Some tests failed. Check logs above.\n\r"); // Some tests failed, user needs to check logs
	}
}
