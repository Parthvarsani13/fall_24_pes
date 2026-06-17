/**
 * @file    i2c.h
 * @brief   I2C Communication and SSD1306 OLED Display Functions for PES Project
 *
 *          This header file defines functions and macros for initializing
 *          and using the I2C communication protocol. It provides functionality
 *          to communicate with I2C-based devices, specifically the BME688 sensor
 *          and SSD1306 OLED display. Functions for sending commands and data
 *          to the SSD1306 display are also included.
 *
 * @version 1.0
 * @date    December 5th, 2024
 * @author  Parth Varsani
 */

#ifndef I2C_H_
#define I2C_H_

// Standard Library Includes
#include <stdint.h>           /**< For uint8_t, uint32_t, etc. */
#include "stm32f091xc.h"      /**< For STM32F091 microcontroller specific definitions */

/** SSD1306 OLED Display I2C Commands and Address */
#define SSD1306_ADDR   0x78  /**< I2C address for the SSD1306 (Write) */
#define SSD1306_CMD     0x00  /**< Command mode for SSD1306 */
#define SSD1306_DATA    0x40  /**< Data mode for SSD1306 */

/**
 * @brief   Initialize GPIO pins required for I2C communication.
 *
 *          This function configures the necessary GPIO pins for I2C communication
 *          between the microcontroller and external devices like the BME688 sensor
 *          and SSD1306 OLED display.
 */
void gpio_init(void);

/**
 * @brief   Start the I2C communication.
 *
 *          This function generates the start condition for I2C communication.
 */
void i2c_start(void);

/**
 * @brief   Stop the I2C communication.
 *
 *          This function generates the stop condition for I2C communication.
 */
void i2c_stop(void);

/**
 * @brief   Write a single byte of data via I2C.
 *
 * @param   data Byte of data to be transmitted over I2C.
 *
 * @note    This function writes a byte to the I2C bus and is typically used for
 *          sending commands or data to external devices like the SSD1306 display.
 */
void i2c_write_byte(uint8_t data);

/**
 * @brief   Read a single byte of data via I2C.
 *
 * @param   ack Acknowledge flag (1 to send ACK, 0 to send NACK after reading).
 *
 * @return  uint8_t The byte of data received via I2C.
 */
uint8_t i2c_read_byte(uint8_t ack);

/** SSD1306 OLED Display Functions */

/**
 * @brief   Send a command to the SSD1306 OLED display.
 *
 * @param   command Command byte to send to the SSD1306 display.
 */
void ssd1306_send_command(uint8_t command);

/**
 * @brief   Send data to the SSD1306 OLED display.
 *
 * @param   data Data byte to send to the display for rendering.
 */
void ssd1306_send_data(uint8_t data);

/**
 * @brief   Initialize the SSD1306 OLED display.
 *
 *          This function configures the SSD1306 OLED display for use and
 *          sends the necessary initialization commands.
 */
void ssd1306_init(void);

/**
 * @brief   Clear the SSD1306 OLED display.
 *
 *          This function clears the display by writing blank data to all pixels.
 */
void ssd1306_clear(void);

/**
 * @brief   Write a single character to the SSD1306 OLED display.
 *
 * @param   c Character to display on the OLED.
 */
void ssd1306_write_char(char c);

/**
 * @brief   Write a string to the SSD1306 OLED display.
 *
 * @param   str Null-terminated string to display on the OLED.
 */
void ssd1306_write_string(const char *str);

/**
 * @brief   Set the cursor position on the SSD1306 OLED display.
 *
 * @param   page   The page (vertical segment) to position the cursor.
 * @param   column The column (horizontal segment) to position the cursor.
 */
void ssd1306_set_cursor(uint8_t page, uint8_t column);

/**
 * @brief   Display the temperature value on the SSD1306 OLED display.
 *
 * @param   temperature Integer temperature value to display.
 */
void display_temperature(int temperature);

/**
 * @brief   Move the cursor to the next line on the SSD1306 OLED display.
 */
void ssd1306_next_line(void);

/**
 * @brief   Display a string at the current cursor position on the OLED display.
 *
 * @param   str String to be displayed.
 */
void ssd1306_display_string(char *str);

/**
 * @brief   Display a welcome message on the OLED.
 */
void welcome_print_oled(void);

/**
 * @brief   Write a custom message on the OLED display.
 *
 * @param   message The message to display on the OLED.
 */
void write_on_oled(char *message);

/**
 * @brief   Handle OLED display command input.
 *
 *          This function processes user input or pre-defined commands
 *          to control the OLED display.
 */
void oled_command_handler(void);

/**
 * @brief   Display a number at a specific position on the OLED.
 *
 * @param   number The number to display.
 * @param   page   The page (vertical segment) to display the number.
 * @param   col    The column (horizontal segment) to display the number.
 */
void ssd1306_write_number(uint8_t number, uint8_t page, uint8_t col);

/**
 * @brief   Introduce a delay for I2C operations.
 *
 *          This function provides a short delay to ensure proper timing for
 *          I2C operations and prevent communication issues.
 */
void i2c_delay(void);

#endif /* I2C_H_ */
