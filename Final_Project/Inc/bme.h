/*
 * bme.h
 *
 *  Created on: Dec 6, 2024
 *      Author: Parth Varsani
 */

#ifndef BME_H_
#define BME_H_

#include "i2c.h"

// I2C pins (change according to your setup)
#define I2C_SDA_PIN   GPIOA->ODR
#define I2C_SCL_PIN   GPIOA->ODR
#define I2C_SDA_MASK  (1 << 6)  // PA6 for SDA
#define I2C_SCL_MASK  (1 << 7) // PA7 for SCL

// BME680 I2C address (you might need to adjust this based on your sensor)
#define BME680_ADDR    0x76  // Use 0x77 for alternative address

// Function prototypes
void bme_gpio_init(void);
void bme_i2c_start(void);
void bme_i2c_stop(void);
void bme_i2c_write_byte(uint8_t data);
uint8_t bme_i2c_read_byte(uint8_t ack);
uint16_t bme688_read_temperature(void);

#endif /* BME_H_ */
