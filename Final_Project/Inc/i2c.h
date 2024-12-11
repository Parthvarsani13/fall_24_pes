/*
 * i2c.h
 *
 *  Created on: Dec 5, 2024
 *      Author: Parth Varsani
 */

#ifndef I2C_H_
#define I2C_H_

#include <stdint.h>
#include "stm32f091xc.h"

// SSD1306 Commands
#define SSD1306_ADDR   0x78  // I2C address for SSD1306 (Write)
#define SSD1306_CMD     0x00  // Command mode
#define SSD1306_DATA    0x40  // Data mode

// func will init i2c to communicate with bme688 sensor
void gpio_init(void);
void i2c_start(void);
void i2c_stop(void);
void i2c_write_byte(uint8_t data);
uint8_t i2c_read_byte(uint8_t ack);

void ssd1306_send_command(uint8_t command);
void ssd1306_send_data(uint8_t data);
void ssd1306_init(void);
void ssd1306_clear(void);
void ssd1306_write_char(char c);
void ssd1306_write_string(const char *str);
void ssd1306_set_cursor(uint8_t page, uint8_t column);
void display_temperature(int temperature);
void ssd1306_next_line(void);
void ssd1306_display_string(char *str);
void welcome_print_oled(void);
void write_on_oled(char *message);
void oled_command_handler(void);
void ssd1306_write_number(uint8_t number, uint8_t page, uint8_t col);
void i2c_delay(void);

#endif /* I2C_H_ */
