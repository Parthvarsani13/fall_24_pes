/**
 * @file    cbfifo.c
 * @brief   Circular Buffer FIFO Implementation
 *
 *          This file implements the functions to interact with a circular buffer
 *          FIFO (First In First Out) structure. The functions include initialization,
 *          enqueueing, dequeueing, checking buffer status, and retrieving buffer
 *          properties such as length and capacity. The FIFO operates in a circular
 *          manner where the head and tail pointers wrap around when they reach the
 *          buffer's boundaries.
 *
 * @version 1.0
 * @date    December 11th, 2024
 * @author  Parth Varsani
 * @ref     Reference for head and tail operations are taken from Professor's week-5 ppt
 */

#include <stddef.h>   /**< Standard library header for size_t and NULL */
#include <stdint.h>   /**< Standard library header for integer types (uint8_t, uint16_t, etc.) */

#include "stm32f091xc.h"   /**< STM32F091 microcontroller specific definitions */
#include "circular_buffer.h"   /**< Circular buffer data structure and function declarations */

/**
 * @brief   Initializes the circular buffer.
 *
 *          This function initializes the buffer structure by setting the head,
 *          tail, and length values to 0, indicating an empty buffer.
 *
 * @param   cb Pointer to the circular buffer structure to be initialized.
 *
 * @return  None
 */
void cbfifo_init(cbfifo_t *cb) {
	cb->head = 0;
	cb->tail = 0;
	cb->length = 0;
}

/**
 * @brief   Enqueues data into the FIFO buffer.
 *
 *          This function adds data into the buffer, starting at the head pointer.
 *          If there is not enough space in the buffer, it limits the amount of
 *          data added. It ensures atomicity by disabling and enabling interrupts
 *          during the operation.
 *
 * @param   buf Pointer to the circular buffer.
 * @param   data Pointer to the data to be added to the buffer.
 * @param   nbyte Number of bytes to enqueue.
 *
 * @return  The number of bytes successfully enqueued, or an error code if the buffer
 *          is full or the data is invalid.
 */
size_t cbfifo_enqueue(cbfifo_t *buf, void *data, size_t nbyte) {
	// Disable interrupts to ensure atomicity of the operation
	__disable_irq();

	// Error checks: invalid buffer or data, or full buffer
	if (!buf || !data || nbyte == 0 || buf->length == FIFO_CAPACITY) {
		// Re-enable interrupts before returning
		__enable_irq();
		return ERROR_BUF_NULL; // Return error code for invalid buffer or full buffer
	}

	// Calculate available space in the buffer
	size_t available_space = FIFO_CAPACITY - buf->length;

	// Limit the number of bytes to the available space
	if (nbyte > available_space) {
		nbyte = available_space;
	}

	// Add data byte by byte into the buffer, wrapping around when necessary
	for (size_t i = 0; i < nbyte; i++) {
		buf->cbfifo[buf->head] = ((uint8_t*) data)[i];
		buf->head = (buf->head + 1) & (FIFO_CAPACITY - 1); // Wrap around using bitwise AND
	}

	// Update the buffer length
	buf->length += nbyte;

	// Re-enable interrupts
	__enable_irq();

	return nbyte;
}

/**
 * @brief   Dequeues data from the FIFO buffer.
 *
 *          This function removes data from the buffer, starting at the tail pointer.
 *          If there is not enough data in the buffer, it limits the amount of data
 *          returned. It ensures atomicity by disabling and enabling interrupts
 *          during the operation.
 *
 * @param   buf Pointer to the circular buffer.
 * @param   data Pointer to the buffer where the dequeued data will be stored.
 * @param   nbyte Number of bytes to dequeue.
 *
 * @return  The number of bytes successfully dequeued, or an error code if the buffer
 *          is empty or the data is invalid.
 */
size_t cbfifo_dequeue(cbfifo_t *buf, void *data, size_t nbyte) {
	// Disable interrupts to ensure atomicity of the operation
	__disable_irq();

	// Error check: invalid buffer or empty buffer
	if (!buf || !data || nbyte == 0 || buf->length == 0) {
		// Re-enable interrupts before returning
		__enable_irq();
		return ERROR_BUF_NULL;  // Return error code for empty or invalid buffer
	}

	// Limit nbyte to the available data in the buffer
	if (nbyte > buf->length) {
		nbyte = buf->length;
	}

	// Remove data byte by byte from the buffer, wrapping around when necessary
	for (size_t i = 0; i < nbyte; i++) {
		((uint8_t*) data)[i] = buf->cbfifo[buf->tail];
		buf->tail = (buf->tail + 1) & (FIFO_CAPACITY - 1); // Wrap around using bitwise AND
	}

	// Update the buffer length
	buf->length -= nbyte;

	// Re-enable interrupts
	__enable_irq();

	return nbyte;
}

/**
 * @brief   Returns the number of bytes currently in the FIFO buffer.
 *
 * @param   buf Pointer to the circular buffer.
 *
 * @return  The number of bytes currently in the FIFO buffer.
 */
size_t cbfifo_length(cbfifo_t *buf) {
	return buf->length;
}

/**
 * @brief   Returns the total capacity of the FIFO buffer.
 *
 * @param   buf Pointer to the circular buffer.
 *
 * @return  The total capacity of the FIFO buffer (FIFO_CAPACITY).
 */
size_t cbfifo_capacity(cbfifo_t *buf) {
	return FIFO_CAPACITY;
}

/**
 * @brief   Returns whether the FIFO buffer is full.
 *
 * @param   buf Pointer to the circular buffer.
 *
 * @return  True if the buffer is full, false otherwise.
 */
bool cbfifo_is_full(cbfifo_t *buf) {
	return buf->length == FIFO_CAPACITY;
}

/**
 * @brief   Returns whether the FIFO buffer is empty.
 *
 * @param   buf Pointer to the circular buffer.
 *
 * @return  True if the buffer is empty, false otherwise.
 */
bool cbfifo_is_empty(cbfifo_t *buf) {
	return buf->length == 0;
}
