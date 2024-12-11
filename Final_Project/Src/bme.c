/*
 * bme.c
 *
 *  Created on: Dec 6, 2024
 *      Author: Parth Varsani
 */

#include "bme.h"
#include "stm32f091xc.h"
#include <stdio.h>
#include "usart.h"
#include "utilities.h"

void bme_gpio_init(void) {
	// Clock gating for I2C1 and GPIO B
	RCC->APB1ENR |= RCC_APB1ENR_I2C1EN;
	RCC->AHBENR |= RCC_AHBENR_GPIOBEN;

	// GPIO B pin 8 and 9 in alternate function
	MODIFY_FIELD(GPIOB->MODER, GPIO_MODER_MODER8, ESF_GPIO_MODER_ALT_FUNC);
	MODIFY_FIELD(GPIOB->MODER, GPIO_MODER_MODER9, ESF_GPIO_MODER_ALT_FUNC);
	// Select I2C1 (AF = 1) as alternate function
	MODIFY_FIELD(GPIOB->AFR[1], GPIO_AFRH_AFSEL8, 1);
	MODIFY_FIELD(GPIOB->AFR[1], GPIO_AFRH_AFSEL9, 1);

	// I2C1 Configuration
	I2C1->CR1 = 0; // Default configuration, peripheral disabled
	I2C1->CR2 = 0; // Default configuration, 7 bit addressing
	I2C1->TIMINGR = 0x00B01A4B; // about 71 kbaud

	MODIFY_FIELD(I2C1->CR1, I2C_CR1_PE, 1); // Enable peripheral
}

void bme_i2c_start(void) {
	I2C_SDA_PIN |= I2C_SDA_MASK;  // SDA high
	I2C_SCL_PIN |= I2C_SCL_MASK;  // SCL high
	I2C_SDA_PIN &= ~I2C_SDA_MASK; // SDA low
	I2C_SCL_PIN &= ~I2C_SCL_MASK; // SCL low
}

void bme_i2c_stop(void) {
	I2C_SDA_PIN &= ~I2C_SDA_MASK; // SDA low
	I2C_SCL_PIN |= I2C_SCL_MASK;  // SCL high
	I2C_SDA_PIN |= I2C_SDA_MASK;  // SDA high
}

void bme_i2c_write_byte(uint8_t data) {
	uint8_t i;

	// Write the 8 bits of the data byte to the bus
	for (i = 0; i < 8; i++) {
		if (data & 0x80)
			I2C_SDA_PIN |= I2C_SDA_MASK;  // Set SDA to 1 (MSB first)
		else
			I2C_SDA_PIN &= ~I2C_SDA_MASK; // Set SDA to 0

		I2C_SCL_PIN |= I2C_SCL_MASK;  // Clock high
		I2C_SCL_PIN &= ~I2C_SCL_MASK; // Clock low

		data <<= 1; // Shift left to prepare the next bit
	}

	// Release SDA to check for ACK
	I2C_SDA_PIN |= I2C_SDA_MASK;
	I2C_SCL_PIN |= I2C_SCL_MASK;  // Clock high
	I2C_SCL_PIN &= ~I2C_SCL_MASK; // Clock low
}

uint8_t bme_i2c_read_byte(uint8_t ack) {
	uint8_t data = 0, i;

	// Release SDA (set it to input) to read data
	I2C_SDA_PIN |= I2C_SDA_MASK;

	for (i = 0; i < 8; i++) {
		I2C_SCL_PIN |= I2C_SCL_MASK;  // Clock high
		data = (data << 1) | ((I2C_SDA_PIN & I2C_SDA_MASK) ? 1 : 0); // Read SDA
		I2C_SCL_PIN &= ~I2C_SCL_MASK; // Clock low
	}

	// Send ACK or NACK
	if (ack)
		I2C_SDA_PIN &= ~I2C_SDA_MASK;  // ACK (SDA low)
	else
		I2C_SDA_PIN |= I2C_SDA_MASK;   // NACK (SDA high)

	I2C_SCL_PIN |= I2C_SCL_MASK;  // Clock high
	I2C_SCL_PIN &= ~I2C_SCL_MASK; // Clock low
	I2C_SDA_PIN |= I2C_SDA_MASK;  // Release SDA

	return data;
}

uint16_t bme688_read_temperature(void) {
	uint8_t msb, lsb;
	uint16_t temperature;

	// Start I2C communication
	bme_i2c_start();

	// Send BME688 address with write command (write bit = 0)
	bme_i2c_write_byte(BME680_ADDR << 1);

	// Send the register address for temperature data (refer to the datasheet)
	bme_i2c_write_byte(0x22); // Adjust if the address is different

	// Wait for the sensor to process (if necessary, refer to datasheet for delays)

	// Restart communication for reading data
	bme_i2c_start();
	bme_i2c_write_byte((BME680_ADDR << 1) | 1); // Read command (read bit = 1)

	// Read the MSB and LSB
	msb = bme_i2c_read_byte(1);  // ACK
	lsb = bme_i2c_read_byte(0);  // NACK

	// Stop I2C communication
	bme_i2c_stop();

	// Combine MSB and LSB to get the temperature value
	temperature = (msb << 8) | lsb;

	// Check if the reading is valid or return an error value
	if (temperature == 0xFFFF) {
		// Error handling: sensor did not return valid data
		return 0;  // or some error code
	}

	return temperature;
}

