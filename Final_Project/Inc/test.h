/**
 * @file    test.h
 * @brief   Function Declaration for System Test Functions
 *
 *          This header file contains the function prototype for performing
 *          system-wide tests, ensuring that all hardware components and
 *          peripherals are functioning correctly. It is intended for testing
 *          purposes within the PES project to verify the integration and
 *          operation of various system components.
 *
 * @version 1.0
 * @date    December 11th, 2024
 * @author  Parth Varsani
 */

#ifndef TEST_H_
#define TEST_H_

/**
 * @brief   Perform system-wide tests to verify hardware functionality.
 *
 *          This function is designed to test all the integrated components
 *          in the system, ensuring that each hardware element, such as sensors,
 *          LEDs, displays, and communication interfaces, is functioning as expected.
 */
void test_all(void);

#endif /* TEST_H_ */
