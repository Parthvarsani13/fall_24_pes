/**
 * @file 	led.h
 * @brief	LED control declarations
 * @author	Parth Varsani
 * @date	November 12th, 2024
 */

// Private Library
#include "stm32f0xx.h"

// Private macros
#define USER_LED 5 						// On-board LED connected to D13 pin of Port A

// Define bit masks for setting/resetting specific bits in GPIO BSRR register
#define GPIO_BSRR_BS_5 (0x00000020U) 	// Set bit 5 of GPIOA (USER LED)
#define GPIO_BSRR_BR_5 (0x00200000U) 	// Reset bit 5 of GPIOA (USER LED)

// Define macros for turning LEDs on/off using BSRR register
#define LD2_OFF_MSK (1 << 21) 			// Set PA5 (USER LED) low
#define LD2_ON_MSK (1 << 5)	  			// Set PA5 (USER LED) high
#define MODIFY_FIELD(reg, field, value) \
   ((reg) = ((reg & ~(field ## _Msk)) | \
	           (((uint32_t) (value)  << field ## _Pos) & field ## _Msk)))
#define ESF_GPIO_MODER_INPUT     (0)
#define ESF_GPIO_MODER_OUTPUT    (1)
#define ESF_GPIO_MODER_ALT_FUNC  (2)
#define ESF_GPIO_MODER_ANALOG    (3)
#define UNUSED(X)  (void)X

// Function Declaration
void led_init(void);	   	// Initialize the LED GPIOs
void led_on(void);			// Turn on the LED
void led_off(void);			// Turn off the LED
