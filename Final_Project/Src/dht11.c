/*
 * dht11.c
 *
 * Created on: Dec 6, 2024
 * Author: Parth Varsani
 */

#include "dht11.h"
#include "stm32f091xc.h"

void dht11_gpio_init(void) {
	// Enable GPIOA clock
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Configure PA6 (SDA) and PA7 (SCL) as alternate function
	GPIOA->MODER &= ~(GPIO_MODER_MODER6 | GPIO_MODER_MODER7);
	GPIOA->MODER |= (GPIO_MODER_MODER6_1 | GPIO_MODER_MODER7_1); // Alternate function

	// Set AF1 for I2C on PA6 and PA7
	GPIOA->AFR[0] |= (1 << GPIO_AFRL_AFSEL6_Pos) | (1 << GPIO_AFRL_AFSEL7_Pos);

	// Enable internal pull-up resistors
	GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPDR6 | GPIO_PUPDR_PUPDR7);
	GPIOA->PUPDR |= (GPIO_PUPDR_PUPDR6_0 | GPIO_PUPDR_PUPDR7_0); // Pull-up
}

void dht11_i2c_start(void) {
	GPIOA->ODR |= GPIO_ODR_6; // SDA high
	GPIOA->ODR |= GPIO_ODR_7; // SCL high
	GPIOA->ODR &= ~GPIO_ODR_6; // SDA low
	GPIOA->ODR &= ~GPIO_ODR_7; // SCL low
}

void dht11_i2c_stop(void) {
	GPIOA->ODR &= ~GPIO_ODR_6; // SDA low
	GPIOA->ODR |= GPIO_ODR_7;  // SCL high
	GPIOA->ODR |= GPIO_ODR_6;  // SDA high
}

void dht11_i2c_write_byte(uint8_t data) {
	for (int i = 0; i < 8; i++) {
		if (data & 0x80)
			GPIOA->ODR |= GPIO_ODR_6; // SDA high
		else
			GPIOA->ODR &= ~GPIO_ODR_6; // SDA low

		GPIOA->ODR |= GPIO_ODR_7; // Clock high
		GPIOA->ODR &= ~GPIO_ODR_7; // Clock low
		data <<= 1;
	}

	// Release SDA (acknowledge phase)
	GPIOA->ODR |= GPIO_ODR_6;
	GPIOA->ODR |= GPIO_ODR_7;
	GPIOA->ODR &= ~GPIO_ODR_7;
}

uint8_t dht11_i2c_read_bit(void) {
	uint8_t bit;

	// Set SDA as input
	GPIOA->MODER &= ~GPIO_MODER_MODER6;

	GPIOA->ODR |= GPIO_ODR_7; // Clock high
	bit = (GPIOA->IDR & GPIO_IDR_6) ? 1 : 0;
	GPIOA->ODR &= ~GPIO_ODR_7; // Clock low

	// Set SDA back to output
	GPIOA->MODER |= GPIO_MODER_MODER6_0;

	return bit;
}

uint8_t dht11_i2c_read_byte(void) {
	uint8_t data = 0;
	for (int i = 0; i < 8; i++) {
		data = (data << 1) | dht11_i2c_read_bit();
	}
	return data;
}

void dht11_read_data(uint8_t *data) {
	uint8_t checksum = 0;

	// Start I2C communication
	dht11_i2c_start();

	// Send DHT11 address with write command
	dht11_i2c_write_byte(DHT11_ADDR << 1);

	// Send start signal as per DHT11 timing diagram
	dht11_i2c_write_byte(0x00); // Dummy byte or start signal

	// Wait for response from DHT11 (refer datasheet for timing)
	for (volatile int i = 0; i < 1000; i++)
		;

	// Start I2C communication to read data
	dht11_i2c_start();
	dht11_i2c_write_byte((DHT11_ADDR << 1) | 1); // Read command

	// Read 5 bytes (40 bits: 8-bit humidity integral, 8-bit humidity decimal, 8-bit temperature integral, 8-bit temperature decimal, checksum)
	for (int i = 0; i < 5; i++) {
		data[i] = dht11_i2c_read_byte();
		checksum += data[i];
	}

	// Validate checksum (sum of first four bytes should equal the checksum byte)
	if (checksum != data[4]) {
		// Handle checksum error
		for (int i = 0; i < 5; i++) {
			data[i] = 0; // Reset data
		}
	}

	// Stop I2C communication
	dht11_i2c_stop();
}

uint8_t dht11_scan_address(void) {
	uint8_t address = 0x40; // Test specific address

	dht11_i2c_start(); // Send START condition

	// Send address with write bit (0)
	dht11_i2c_write_byte(address << 1);

	// Generate 9th clock pulse and check SDA for ACK
	GPIOA->MODER &= ~GPIO_MODER_MODER6; // Set SDA as input to read ACK
	GPIOA->ODR |= GPIO_ODR_7;          // Clock high (SCL)
	for (volatile int delay = 0; delay < 1000; delay++)
		; // Small delay for stable clock

	if (!(GPIOA->IDR & GPIO_IDR_6)) { // Check if SDA is low (ACK received)
		GPIOA->ODR &= ~GPIO_ODR_7;    // Clock low
		GPIOA->MODER |= GPIO_MODER_MODER6_0; // Set SDA back to output
		dht11_i2c_stop();             // Send STOP condition
		return address;               // Device found
	}

	// If no ACK, proceed
	GPIOA->ODR &= ~GPIO_ODR_7;        // Clock low
	GPIOA->MODER |= GPIO_MODER_MODER6_0; // Set SDA back to output
	dht11_i2c_stop();                 // Send STOP condition

	return 0xFF; // No device found
}

