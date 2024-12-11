/**
 * @file    cbfifo.c
 * @brief   Circular Buffer FIFO Implementation
 * @author  Parth Varsani
 * @date    November 12th, 2024
 * @ref     Reference for head and tail operations are taken from Professor's week-5 ppt
 *
 */

// Default System Library
#include <stddef.h>
#include <stdint.h>

// Private Library
#include "stm32f091xc.h"
#include "circular_buffer.h"

/*
 * cbfifo_init - Initializes the circular buffer.
 */
void cbfifo_init(cbfifo_t *cb) {
	cb->head = 0;
	cb->tail = 0;
	cb->length = 0;
}

/*
 * cbfifo_enqueue - Enqueues data into the FIFO
 *
 * @param buf - Pointer to the circular buffer
 * @param data - Pointer to the data to be added to the buffer
 * @param nbyte - Number of bytes to enqueue
 *
 * @return The number of bytes successfully enqueued, or an error code if
 *         there is an issue (e.g., buffer is full or data is NULL).
 */
size_t cbfifo_enqueue(cbfifo_t *buf, void *data, size_t nbyte) {

	// Disable the global interrupt to interfere
	__disable_irq();

	// Error checks:- if FIFO is invalid or data is NULL, no enqueueing allowed
	if (!buf || !data || nbyte == 0 || buf->length == FIFO_CAPACITY) {
		// Enable the global interrupt
		__enable_irq();
		return ERROR_BUF_NULL;  	// Buffer is full or invalid
	}

	// Calculate how much space is available in the buffer
	size_t available_space = FIFO_CAPACITY - buf->length;

	// If nbyte exceeds the available space, limit it to available space
	if (nbyte > available_space) {
		nbyte = available_space;
	}

	// Add data byte by byte to the buffer
	for (size_t i = 0; i < nbyte; i++) {
		buf->cbfifo[buf->head] = ((uint8_t*) data)[i];
		buf->head = (buf->head + 1) & (FIFO_CAPACITY - 1); // Wrap around
	}

	// Update buffer length
	buf->length += nbyte;

	// Enable the global interrupt
	__enable_irq();

	return nbyte;
}

/*
 * cbfifo_dequeue - Dequeues data from the FIFO
 *
 * @param buf - Pointer to the circular buffer
 * @param data - Pointer to the buffer where the dequeued data will be stored
 * @param nbyte - Number of bytes to dequeue
 *
 * @return The number of bytes successfully dequeued, or an error code if
 *         there is an issue (e.g., buffer is empty or data is NULL).
 */
size_t cbfifo_dequeue(cbfifo_t *buf, void *data, size_t nbyte) {
	// Disable the global interrupt to interfere
	__disable_irq();

	// Error check: if FIFO is invalid or no data available
	if (!buf || !data || nbyte == 0 || buf->length == 0) {
		// Enable the global interrupt
		__enable_irq();

		return ERROR_BUF_NULL;  // Empty or invalid buffer
	}

	// If nbyte exceeds available data, limit to the available data
	if (nbyte > buf->length) {
		nbyte = buf->length;
	}

	// Dequeue data byte by byte from the buffer
	for (size_t i = 0; i < nbyte; i++) {
		((uint8_t*) data)[i] = buf->cbfifo[buf->tail];
		buf->tail = (buf->tail + 1) & (FIFO_CAPACITY - 1); // Wrap around
	}

	// Update buffer length
	buf->length -= nbyte;

	// Enable the global interrupt
	__enable_irq();

	return nbyte;
}

/*
 * cbfifo_length - Returns the number of bytes currently in the FIFO
 *
 * @param buf - Pointer to the circular buffer
 *
 * @return The number of bytes currently in the FIFO.
 */
size_t cbfifo_length(cbfifo_t *buf) {
	return buf->length;
}

/*
 * cbfifo_capacity - Returns the capacity of the FIFO
 *
 * @param buf - Pointer to the circular buffer
 *
 * @return The total capacity of the FIFO.
 */
size_t cbfifo_capacity(cbfifo_t *buf) {
	return FIFO_CAPACITY;
}

/*
 * cbfifo_is_full - Returns whether the FIFO is full
 *
 * @param buf - Pointer to the circular buffer
 *
 * @return True if the buffer is full, false otherwise.
 */
bool cbfifo_is_full(cbfifo_t *buf) {
	return buf->length == FIFO_CAPACITY;
}

/*
 * cbfifo_is_empty - Returns whether the FIFO is empty
 *
 * @param buf - Pointer to the circular buffer
 *
 * @return True if the buffer is empty, false otherwise.
 */
bool cbfifo_is_empty(cbfifo_t *buf) {
	return buf->length == 0;
}
