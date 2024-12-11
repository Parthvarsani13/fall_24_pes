#include "stm32f0xx.h"  // Include STM32F0 header file for device specific functions
#include "i2c.h"
#include <string.h>
#include <stdio.h>
#include "buzzer.h"
#include "command.h"
#include "usart.h"
#include "led.h"

// Define GPIO pins for SDA and SCL (PA9 and PA10 in this example)
#define I2C_SDA_PIN   GPIOA->ODR  // Output Data Register for SDA
#define I2C_SCL_PIN   GPIOA->ODR  // Output Data Register for SCL
#define I2C_SDA_MASK  (1 << 9)    // Mask for PA9 (SDA)
#define I2C_SCL_MASK  (1 << 10)   // Mask for PA10 (SCL)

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

#define FONT_WIDTH 5   // Width of each character
#define FONT_HEIGHT 7  // Height of each character
// Function to initialize the GPIO pins for SDA and SCL
void gpio_init(void) {
	// Enable GPIOA clock (for PA9 and PA10)
	RCC->AHBENR |= RCC_AHBENR_GPIOAEN;

	// Configure PA9 (SDA) and PA10 (SCL) as output, push-pull
	GPIOA->MODER |= (GPIO_MODER_MODER9_0 | GPIO_MODER_MODER10_0); // Set PA9 and PA10 as output
	GPIOA->OTYPER &= ~(GPIO_OTYPER_OT_9 | GPIO_OTYPER_OT_10);      // Push-pull
	GPIOA->OSPEEDR |= (GPIO_OSPEEDR_OSPEEDR9 | GPIO_OSPEEDR_OSPEEDR10); // High speed
}

void i2c_delay(void) {
	for (volatile int i = 0; i < 100; i++)
		;
}

// Function to generate the I2C start condition
void i2c_start(void) {
	I2C_SDA_PIN |= I2C_SDA_MASK;  // SDA high
	I2C_SCL_PIN |= I2C_SCL_MASK;  // SCL high
	i2c_delay();
	I2C_SDA_PIN &= ~I2C_SDA_MASK; // SDA low
	i2c_delay();
	I2C_SCL_PIN &= ~I2C_SCL_MASK; // SCL low
}

// Function to generate the I2C stop condition
void i2c_stop(void) {
	I2C_SDA_PIN &= ~I2C_SDA_MASK; // SDA low
	I2C_SCL_PIN |= I2C_SCL_MASK;  // SCL high
	i2c_delay();
	I2C_SDA_PIN |= I2C_SDA_MASK;  // SDA high
	i2c_delay();
}

// Function to write a byte to I2C bus
void i2c_write_byte(uint8_t data) {
	uint8_t i;

	// Write the 8 bits of the data byte to the bus
	for (i = 0; i < 8; i++) {
		if (data & 0x80)
			I2C_SDA_PIN |= I2C_SDA_MASK;  // Set SDA to 1 (MSB first)
		else
			I2C_SDA_PIN &= ~I2C_SDA_MASK; // Set SDA to 0

		I2C_SCL_PIN |= I2C_SCL_MASK;  // Clock high
		i2c_delay();
		I2C_SCL_PIN &= ~I2C_SCL_MASK; // Clock low

		data <<= 1; // Shift left to prepare the next bit
	}

	// Release SDA to check for ACK
	I2C_SDA_PIN |= I2C_SDA_MASK;
	I2C_SCL_PIN |= I2C_SCL_MASK;  // Clock high
	i2c_delay();
	I2C_SCL_PIN &= ~I2C_SCL_MASK; // Clock low
}

// Function to read a byte from I2C bus
uint8_t i2c_read_byte(uint8_t ack) {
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

// Function to send a command to the SSD1306
void ssd1306_send_command(uint8_t command) {
	i2c_start();  // Start condition
	i2c_write_byte(SSD1306_ADDR);  // Write command address
	i2c_write_byte(SSD1306_CMD);   // Command mode
	i2c_write_byte(command);       // Send the command
	i2c_stop();  // Stop condition
}

// Function to send data to the SSD1306
void ssd1306_send_data(uint8_t data) {
	i2c_start();  // Start condition
	i2c_write_byte(SSD1306_ADDR);  // Write command address
	i2c_write_byte(SSD1306_DATA);  // Data mode
	i2c_write_byte(data);          // Send data byte
	i2c_stop();  // Stop condition
}

// Function to initialize the SSD1306 OLED display
void ssd1306_init(void) {
	uint8_t i;

	// Initialize I2C (using gpio_init from previous I2C setup)
	gpio_init();

	// Send initialization commands to the SSD1306
	for (i = 0; i < sizeof(SSD1306_Init_Cmds); i++) {
		ssd1306_send_command(SSD1306_Init_Cmds[i]);
	}
}

// Function to clear the screen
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

void ssd1306_write_char(char c) {
	// Check if character is a printable character (ASCII 32-126)
	if (c < 32 || c > 126) {
		return;  // Ignore non-printable characters
	}

	// Calculate the index for the font5x7 array
	uint8_t char_index = c - 32;  // ASCII ' ' (space) is the first character
	//printf("\r\nCharacter: %c, Index: %d\n", c, char_index);  // Debug print

	// Loop through each byte of the character
	for (uint8_t i = 0; i < 5; i++) {  // 5 bytes per character
		//printf("\r\nSending Data: 0x%02X\n", font5x7[char_index][i]); // Debug print

		ssd1306_send_data(font5x7[char_index][i]);
	}

	// After each character, write a small space (1 pixel gap between characters)
	// ssd1306_send_data(0x00);  // Empty column for space
}

// Write a single number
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
// Function to write a string to the display
void ssd1306_write_string(const char *str) {
	while (*str) {
		ssd1306_write_char(*str);
		str++;
	}
}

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

void ssd1306_set_cursor(uint8_t page, uint8_t column) {

	// Set the page address (row)
	ssd1306_send_command(0xB0 | (page & 0x07)); // Limit to 0-7 pages

	// Set the column start address (0-127)
	ssd1306_send_command(0x00 | (column & 0x0F)); // Lower nibble
	ssd1306_send_command(0x10 | (column >> 4));   // Higher nibble
}

// Function to move to the next line (if necessary)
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

void display_temperature(int temperature) {
	// Clear the OLED
	ssd1306_clear();
	ssd1306_set_cursor(0, 0);
// 	i2c_delay();

	char temp_str[8]; // String to hold temperature (e.g., "25")
	snprintf(temp_str, sizeof(temp_str), "%d", temperature); // Format temperature as string

	uint8_t col = 0; // Starting column
	for (uint8_t i = 0; temp_str[i] != '\0'; i++) {
		if (temp_str[i] >= '0' && temp_str[i] <= '9') {
			ssd1306_write_number(temp_str[i] - '0', 0, col); // Write number on page 1
		}
		col += 6; // Move to the next position
	}

	delay_ms(50);
	ssd1306_clear();
	ssd1306_set_cursor(0, 1);
	ssd1306_display_string("C");
	delay_ms(50);
	ssd1306_clear();

	float temp_f = (((temperature * 9) / 5) + 32);

	snprintf(temp_str, sizeof(temp_str), "%d", (int) temp_f); // Format temperature as string

	col = 0; // Starting column
	for (uint8_t i = 0; temp_str[i] != '\0'; i++) {
		if (temp_str[i] >= '0' && temp_str[i] <= '9') {
			ssd1306_write_number(temp_str[i] - '0', 0, col); // Write number on page 1
		}
		col += 6; // Move to the next position
	}
	delay_ms(50);
	ssd1306_clear();

	ssd1306_set_cursor(0, 0);
	ssd1306_display_string("F");
	delay_ms(50);
	ssd1306_clear();
}

void welcome_print_oled(void) {
	ssd1306_clear();
	ssd1306_display_string("WELCOME TO PES PROJECT");
	delay_ms(1000);
	ssd1306_clear();

}

// Function to write a word or phrase on the OLED display
void write_on_oled(char *message) {
	ssd1306_clear(); // Clear the display before printing new content
	ssd1306_set_cursor(0, 0); // Set cursor to the top-left corner
	ssd1306_display_string(message); // Write the user's message
}

void oled_command_handler(void) {

	char input_buffer[32]; // Buffer to hold user input
	uint8_t index = 0;
	char ch;

	// Prompt the user
	USART2_str("\rEnter the message to display on OLED: ");

	// Clear the input buffer
	memset(input_buffer, 0, sizeof(input_buffer));

	// Wait for user input
	while (1) {
		ch = USART2_Read(); // Read a character from USART

		// Echo the character back for user feedback
		if (ch != '\r' && ch != '\n') {
			USART2_Write(ch); // Echo the character back
		}

		// Handle enter key (end of input)
		if (ch == '\n' || ch == '\r') {
			break;
		}

		// Handle backspace (if terminal sends '\b' or ASCII 127)
		if ((ch == '\b' || ch == 127) && index > 0) {
			USART2_str("\b \b"); // Erase last character visually
			index--;             // Adjust index
			input_buffer[index] = '\0'; // Null-terminate
			continue;
		}

		// Append character to buffer if within bounds
		if (index < sizeof(input_buffer) - 1 && ch >= 32 && ch <= 126) {
			// Only store printable ASCII characters
			input_buffer[index++] = ch;
			input_buffer[index] = '\0'; // Null-terminate
		}
	}

	// Check if the input buffer is empty
	if (strlen(input_buffer) == 0) {
		USART2_str("\r\nNo message entered. Exiting handler.\n");
		return;
	}

	// Convert to uppercase (if needed)
	to_uppercase(input_buffer);

//	ssd1306_clear();
//	ssd1306_set_cursor(3, 0);

	// Display the string on the OLED
	ssd1306_display_string(input_buffer); // Call the OLED display function
	USART2_str("\r\nMessage displayed on OLED: ");
	USART2_str(input_buffer); // Confirm the message
	USART2_str("\r\n");
}

