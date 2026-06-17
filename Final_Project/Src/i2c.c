/**
 * @file i2c.c
 * @brief This file contains functions for controlling the SSD1306 OLED display over I2C.
 *        It includes functions for initialization, sending commands, data, and rendering characters.
 *
 * @author Parth Varsani
 * @date Decembeer 11th, 2024
 * @version 1.0
 */

#include "stm32f0xx.h"  // Include STM32F0 header for device-specific functions
#include "i2c.h"         // Include custom I2C header file
#include <string.h>      // Standard library for string manipulation
#include <stdio.h>       // Standard library for input/output operations
#include "delay.h"       // Include custom delay functions
#include "command.h"     // Include custom command functions
#include "usart.h"       // Include USART functions for serial communication
#include "led.h"         // Include LED control functions

// Define GPIO pins for SDA and SCL (PA9 and PA10 in this example)
#define I2C_SDA_PIN   GPIOA->ODR  // Output Data Register for SDA
#define I2C_SCL_PIN   GPIOA->ODR  // Output Data Register for SCL
#define I2C_SDA_MASK  (1 << 9)    // Mask for PA9 (SDA)
#define I2C_SCL_MASK  (1 << 10)   // Mask for PA10 (SCL)
#define FONT_WIDTH 5   // Width of each character
#define FONT_HEIGHT 7  // Height of each character

// OLED initialization commands
const uint8_t SSD1306_Init_Cmds[] = { 0xAE, // Display off
		0xD5, 0x80, // Set display clock divide ratio
		0xA8, 0x3F, // Set multiplex ratio
		0xD3, 0x00, // Set display offset
		0x40, // Set start line
		0x8D, 0x14, // Charge pump enable
		0x20, 0x02, // Set memory addressing mode (Page addressing mode)
		0xA1, // Set segment re-map
		0xC8, // Set COM output scan direction
		0xDA, 0x12, // Set COM pins hardware configuration
		0x81, 0x7F, // Set contrast control
		0xD9, 0xF1, // Set pre-charge period
		0xDB, 0x40, // Set VCOMH deselect level
		0xA4, // Entire display ON (resume to RAM content display)
		0xA6, // Set normal display (not inverted)
		0xAF  // Display ON
		};

const uint8_t font5x7[96][5] = {
// 'A' to 'Z'
		{ 0x7E, 0x09, 0x09, 0x09, 0x7E },  // A
		{ 0x7F, 0x49, 0x49, 0x49, 0x36 },  // B
		{ 0x3E, 0x41, 0x41, 0x41, 0x22 },  // C
		{ 0x7F, 0x41, 0x41, 0x41, 0x3E },  // D
		{ 0x7F, 0x49, 0x49, 0x49, 0x41 },  // E
		{ 0x7F, 0x09, 0x09, 0x09, 0x01 },  // F
		{ 0x3E, 0x41, 0x49, 0x49, 0x2E },  // G
		{ 0x7F, 0x08, 0x08, 0x08, 0x7F },  // H
		{ 0x41, 0x41, 0x7F, 0x41, 0x41 },  // I
		{ 0x20, 0x40, 0x40, 0x40, 0x3F },  // J
		{ 0x7F, 0x08, 0x14, 0x22, 0x41 },  // K
		{ 0x7F, 0x40, 0x40, 0x40, 0x40 },  // L
		{ 0x7F, 0x02, 0x04, 0x02, 0x7F },  // M
		{ 0x7F, 0x02, 0x04, 0x08, 0x7F },  // N
		{ 0x3E, 0x41, 0x41, 0x41, 0x3E },  // O
		{ 0x7F, 0x09, 0x09, 0x09, 0x06 },  // P
		{ 0x3E, 0x41, 0x49, 0x49, 0x3E },  // Q
		{ 0x7F, 0x09, 0x19, 0x29, 0x46 },  // R
		{ 0x26, 0x49, 0x49, 0x49, 0x32 },  // S
		{ 0x01, 0x01, 0x7F, 0x01, 0x01 },  // T
		{ 0x3F, 0x40, 0x40, 0x40, 0x3F },  // U
		{ 0x1F, 0x20, 0x40, 0x20, 0x1F },  // V
		{ 0x3F, 0x40, 0x30, 0x40, 0x3F },  // W
		{ 0x63, 0x14, 0x08, 0x14, 0x63 },  // X
		{ 0x07, 0x08, 0x70, 0x08, 0x07 },  // Y
		{ 0x61, 0x51, 0x49, 0x45, 0x43 },  // Z

		};

// Define the 5x7 font for numbers (0-9)
const uint8_t font5x7_numbers[10][5] = { { 0x3E, 0x51, 0x49, 0x45, 0x3E }, // '0'
		{ 0x00, 0x42, 0x7F, 0x40, 0x00 }, // '1'
		{ 0x42, 0x61, 0x51, 0x49, 0x46 }, // '2'
		{ 0x21, 0x41, 0x45, 0x4B, 0x31 }, // '3'
		{ 0x18, 0x14, 0x12, 0x7F, 0x10 }, // '4'
		{ 0x27, 0x45, 0x45, 0x45, 0x39 }, // '5'
		{ 0x3C, 0x4A, 0x49, 0x49, 0x30 }, // '6'
		{ 0x01, 0x71, 0x09, 0x05, 0x03 }, // '7'
		{ 0x36, 0x49, 0x49, 0x49, 0x36 }, // '8'
		{ 0x06, 0x49, 0x49, 0x29, 0x1E }  // '9'
};

// 6x8 font (one byte per row, 6 columns)
const uint8_t font6x8[10][6] = { { 0x3F, 0x24, 0x24, 0x24, 0x3F, 0x00 }, // 0
		{ 0x18, 0x38, 0x18, 0x18, 0x3F, 0x00 }, // 1
		{ 0x3F, 0x04, 0x3F, 0x20, 0x3F, 0x00 }, // 2
		{ 0x3F, 0x04, 0x3F, 0x04, 0x3F, 0x00 }, // 3
		{ 0x24, 0x24, 0x3F, 0x04, 0x04, 0x00 }, // 4
		{ 0x3F, 0x20, 0x3F, 0x04, 0x3F, 0x00 }, // 5
		{ 0x3F, 0x20, 0x3F, 0x24, 0x3F, 0x00 }, // 6
		{ 0x3F, 0x04, 0x08, 0x08, 0x08, 0x00 }, // 7
		{ 0x3F, 0x24, 0x3F, 0x24, 0x3F, 0x00 }, // 8
		{ 0x3F, 0x24, 0x3F, 0x04, 0x3F, 0x00 }  // 9
};

/**
 * @brief  Initializes the GPIO pins for I2C communication (SDA and SCL).
 * @retval None
 */
void gpio_init(void) {
	// Enable GPIOA clock (for PA9 and PA10)
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Configure PA9 (SDA) and PA10 (SCL) as output, push-pull
	GPIOA->MODER |= (GPIO_MODER_MODER9_0 | GPIO_MODER_MODER10_0); // Set PA9 and PA10 as output
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_9 | GPIO_OTYPER_OT_10);      // Push-pull
	GPIOA->OSPEEDR |= (GPIO_OSPEEDR_OSPEEDR9 | GPIO_OSPEEDR_OSPEEDR10); // High speed
}

/**
 * @brief  Provides a delay by iterating a fixed number of times.
 * @retval None
 */
void i2c_delay(void) {
	for (volatile int i = 0; i < 100; i++)
		;
}

/**
 * @brief  Generates the I2C start condition.
 * @retval None
 */
void i2c_start(void) {
	I2C_SDA_PIN |= I2C_SDA_MASK;  // SDA high
	I2C_SCL_PIN |= I2C_SCL_MASK;  // SCL high
	i2c_delay();
	I2C_SDA_PIN &= ~I2C_SDA_MASK; // SDA low
	i2c_delay();
	I2C_SCL_PIN &= ~I2C_SCL_MASK; // SCL low
}

/**
 * @brief  Generates an I2C stop condition to release the bus.
 * @retval None
 */
void i2c_stop(void) {
	I2C_SDA_PIN &= ~I2C_SDA_MASK;  // Set SDA low to signal stop condition
	I2C_SCL_PIN |= I2C_SCL_MASK;   // Set SCL high
	i2c_delay();                   // Small delay for timing
	I2C_SDA_PIN |= I2C_SDA_MASK;   // Set SDA high to complete stop condition
	i2c_delay();                   // Small delay for timing
}

/**
 * @brief  Writes a single byte of data to the I2C bus.
 * @param  data: The byte of data to be sent.
 * @retval None
 */
void i2c_write_byte(uint8_t data) {
	uint8_t i;

	// Write the 8 bits of the data byte to the bus
	for (i = 0; i < 8; i++) {
		if (data & 0x80)
			I2C_SDA_PIN |= I2C_SDA_MASK;  // Set SDA to 1 (MSB first)
		else
			I2C_SDA_PIN &= ~I2C_SDA_MASK; // Set SDA to 0

		I2C_SCL_PIN |= I2C_SCL_MASK;  // Set SCL high (clock the bit out)
		i2c_delay();                  // Small delay for timing
		I2C_SCL_PIN &= ~I2C_SCL_MASK; // Set SCL low
		data <<= 1;                   // Shift left to prepare the next bit
	}

	// Release SDA to check for ACK (Acknowledgement)
	I2C_SDA_PIN |= I2C_SDA_MASK;   // Release SDA
	I2C_SCL_PIN |= I2C_SCL_MASK;   // Set SCL high
	i2c_delay();                   // Small delay for timing
	I2C_SCL_PIN &= ~I2C_SCL_MASK;  // Set SCL low
}

/**
 * @brief  Reads a single byte of data from the I2C bus.
 * @param  ack: Acknowledgement flag (1 = ACK, 0 = NACK).
 * @retval The byte of data read from the I2C bus.
 */
uint8_t i2c_read_byte(uint8_t ack) {
	uint8_t data = 0, i;

	// Release SDA (set it to input) to read data
	I2C_SDA_PIN |= I2C_SDA_MASK;

	// Read 8 bits from SDA
	for (i = 0; i < 8; i++) {
		I2C_SCL_PIN |= I2C_SCL_MASK;  // Set SCL high (clock for reading)
		data = (data << 1) | ((I2C_SDA_PIN & I2C_SDA_MASK) ? 1 : 0); // Read SDA
		I2C_SCL_PIN &= ~I2C_SCL_MASK; // Set SCL low
	}

	// Send ACK or NACK based on the ack parameter
	if (ack)
		I2C_SDA_PIN &= ~I2C_SDA_MASK;  // ACK (SDA low)
	else
		I2C_SDA_PIN |= I2C_SDA_MASK;   // NACK (SDA high)

	I2C_SCL_PIN |= I2C_SCL_MASK;   // Set SCL high to send ACK/NACK
	I2C_SCL_PIN &= ~I2C_SCL_MASK;  // Set SCL low
	I2C_SDA_PIN |= I2C_SDA_MASK;  // Release SDA for the next byte

	return data;  // Return the received byte
}

/**
 * @brief  Sends a command to the SSD1306 OLED display.
 * @param  command: The command byte to be sent.
 * @retval None
 */
void ssd1306_send_command(uint8_t command) {
	i2c_start();                      // Generate I2C start condition
	i2c_write_byte(SSD1306_ADDR);      // Write SSD1306 address
	i2c_write_byte(SSD1306_CMD);       // Write command mode byte
	i2c_write_byte(command);           // Send the command byte
	i2c_stop();                        // Generate I2C stop condition
}

/**
 * @brief  Sends data to the SSD1306 OLED display.
 * @param  data: The data byte to be sent.
 * @retval None
 */
void ssd1306_send_data(uint8_t data) {
	i2c_start();                      // Generate I2C start condition
	i2c_write_byte(SSD1306_ADDR);      // Write SSD1306 address
	i2c_write_byte(SSD1306_DATA);      // Write data mode byte
	i2c_write_byte(data);              // Send the data byte
	i2c_stop();                        // Generate I2C stop condition
}

/**
 * @brief  Initializes the SSD1306 OLED display by sending initialization commands.
 * @retval None
 */
void ssd1306_init(void) {
	uint8_t i;

	// Initialize I2C (using gpio_init from previous I2C setup)
	gpio_init();

	// Send each initialization command to SSD1306
	for (i = 0; i < sizeof(SSD1306_Init_Cmds); i++) {
		ssd1306_send_command(SSD1306_Init_Cmds[i]);  // Send each command
	}
}

/**
 * @brief  Function to clear the screen.
 * @retval None
 */
void ssd1306_clear(void) {
	uint8_t i, j;

	for (i = 0; i < 8; i++) {
		ssd1306_send_command(0xB0 + i);  // Set page address
		ssd1306_send_command(0x00);      // Set lower column address
		ssd1306_send_command(0x10);      // Set higher column address

		// Clear 128 columns of data for the current page
		for (j = 0; j < 128; j++) {
			ssd1306_send_data(0x00);  // Send 0 for each pixel
		}
	}
}

/**
 * @brief  Function to write the char on the screen.
 * @retval None
 */
void ssd1306_write_char(char c) {
	// Check if character is a printable character (ASCII 32-126)
	if (c < 32 || c > 126) {
		return;  // Ignore non-printable characters
	}

	// Calculate the index for the font5x7 array
	uint8_t char_index = c - 32;  // ASCII ' ' (space) is the first character

	// Loop through each byte of the character
	for (uint8_t i = 0; i < 5; i++) {  // 5 bytes per character
		ssd1306_send_data(font5x7[char_index][i]);
	}

}

/**
 * @brief  Write a single number.
 * @retval None
 */
void ssd1306_write_number(uint8_t number, uint8_t page, uint8_t col) {
	if (number > 9)
		return; // Only 0-9 are valid

	ssd1306_send_command(0xB0 + page); // Set page address
	ssd1306_send_command(0x00 + (col & 0x0F)); // Set lower column address
	ssd1306_send_command(0x10 + (col >> 4));  // Set higher column address

	for (uint8_t i = 0; i < 5; i++) {
		ssd1306_send_data(font5x7_numbers[number][i]);
	}
	ssd1306_send_data(0x00); // Add a blank column for spacing
}

/**
 * @brief  Function to write a string to the display.
 * @retval None
 */
void ssd1306_write_string(const char *str) {
	while (*str) {
		ssd1306_write_char(*str);
		str++;
	}
}

/**
 * @brief  Function to display a string on the display.
 * @retval None
 */
void ssd1306_display_string(char *str) {
	while (*str) {
		char c = *str;

		// Check if the character is a digit
		if (c >= '0' && c <= '9') {
			// Display number using the 6x8 font
			// ssd1306_write_number(i, 0, 0);(c);
			break;
		} else if (c >= 'A' && c <= 'Z') {
			// Display uppercase character using the 5x7 font
			for (uint8_t i = 0; i < 5; i++) {
				ssd1306_send_data(font5x7[c - 'A'][i]);
			}
		} else if (c >= 'a' && c <= 'z') {
			// Display lowercase character using the 5x7 font
			for (uint8_t i = 0; i < 5; i++) {
				ssd1306_send_data(font5x7[c - 'a'][i]);
			}
		} else {
			// Handle any other characters (like spaces)
			for (uint8_t i = 0; i < 5; i++) {
				ssd1306_send_data(0x00);  // Empty column for space
			}
		}
		// After each character, move to the next column
		ssd1306_next_line();
		str++;
	}
}

/**
 * @brief  Function to set cursor on the display.
 * @retval None
 */
void ssd1306_set_cursor(uint8_t page, uint8_t column) {

	// Set the page address (row)
	ssd1306_send_command(0xB0 | (page & 0x07)); // Limit to 0-7 pages

	// Set the column start address (0-127)
	ssd1306_send_command(0x00 | (column & 0x0F)); // Lower nibble
	ssd1306_send_command(0x10 | (column >> 4));   // Higher nibble
}

/**
 * @brief  Function to move to the next line.
 * @retval None
 */
void ssd1306_next_line(void) {
	static uint8_t current_page = 0;
	static uint8_t current_column = 0;

	current_column += FONT_WIDTH;
	if (current_column >= 128) {
		current_column = 0;
		current_page++;
		if (current_page > 7) {
			current_page = 0;
		}
	}
	ssd1306_set_cursor(current_page, current_column);
}

/**
 * @brief  Function to display the temperature.
 * @retval None
 */
void display_temperature(int temperature) {
	// Clear the OLED
	ssd1306_clear();
	ssd1306_set_cursor(0, 0);

	char temp_str[4]; // String to hold temperature (e.g., "25")
	snprintf(temp_str, sizeof(temp_str), "%d", temperature); // Format temperature as string

	// Calculate the width of the temperature string
	uint8_t temp_str_width = 0;
	for (uint8_t i = 0; temp_str[i] != '\0'; i++) {
		temp_str_width += 6; // Assuming each digit is 6 pixels wide
	}

	uint8_t col = 0; // Starting column
	for (uint8_t i = 0; temp_str[i] != '\0'; i++) {
		if (temp_str[i] >= '0' && temp_str[i] <= '9') {
			ssd1306_write_number(temp_str[i] - '0', 2, col); // Write number on page 1
		}
		col += 6; // Move to the next position
	}

	// Display "CELCIUS" below the temperature
	ssd1306_set_cursor(2,10); // Next the text
	ssd1306_display_string(" CELCIUS");
	delay_ms(500);
	ssd1306_clear();
}

/**
 * @brief  Function to display a welcome message on the OLED screen.
 * @retval None
 */
void welcome_print_oled(void) {
	ssd1306_clear();  // Clear the display to ensure no residual data
	ssd1306_display_string("WELCOME TO PES PROJECT"); // Display the welcome message
	delay_ms(1000);  // Wait for 1 second to show the message
	ssd1306_clear();  // Clear the display after the message is shown
}

/**
 * @brief  Function to write a user-defined message on the OLED display.
 * @retval None
 */
void write_on_oled(char *message) {
	ssd1306_clear();  // Clear the display before writing a new message
	ssd1306_set_cursor(0, 0); // Set cursor position to the top-left corner (page 0, column 0)
	ssd1306_display_string(message);  // Write the user's message on the display
}

/**
 * @brief  Function to handle user input from USART and display it on the OLED.
 * @retval None
 */
void oled_command_handler(void) {
	char input_buffer[32]; // Buffer to store the user input (maximum 32 characters)
	uint8_t index = 0;  // Index to track the position in the input buffer
	char ch;  // Variable to store the character read from USART

	// Prompt the user for input
	USART2_str("\rEnter the message to display on OLED: ");

	// Clear the input buffer before starting
	memset(input_buffer, 0, sizeof(input_buffer));

	// Loop to read characters from USART until enter key is pressed
	while (1) {
		ch = USART2_Read();  // Read a character from USART

		// Echo the character back to the user (for feedback)
		if (ch != '\r' && ch != '\n') {
			USART2_Write(ch);  // Write the character back to the console
		}

		// If enter key is pressed, break the loop to stop input
		if (ch == '\n' || ch == '\r') {
			break;
		}

		// Handle backspace: erase the last character from the input
		if ((ch == '\b' || ch == 127) && index > 0) {
			USART2_str("\b \b");  // Visually erase the last character
			index--;  // Adjust the index to point to the previous character
			input_buffer[index] = '\0'; // Null-terminate the string after removal
			continue;  // Skip the rest of the loop and wait for next input
		}

		// Append the character to the buffer if it's a printable ASCII character
		if (index < sizeof(input_buffer) - 1 && ch >= 32 && ch <= 126) {
			input_buffer[index++] = ch;  // Store the character in the buffer
			input_buffer[index] = '\0';  // Null-terminate the string
		}
	}

	// Check if the input buffer is empty (no message entered)
	if (strlen(input_buffer) == 0) {
		USART2_str("\r\nNo message entered. Exiting handler.\n");
		return;  // Exit the function if no message was entered
	}

	// Convert the input string to uppercase (if needed)
	to_uppercase(input_buffer);

	// Display the entered message on the OLED
	ssd1306_display_string(input_buffer); // Call the function to display the string on OLED
	USART2_str("\r\nMessage displayed on OLED: ");
	USART2_str(input_buffer);  // Confirm the message on the console
	USART2_str("\r\n");
}
