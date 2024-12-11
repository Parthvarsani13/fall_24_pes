/**
 * @file	circular_buffer.h
 * @brief	cbfifo function declaration
 * @author	Parth Varsani
 * @date	November 12th, 2024
 */

#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

// Default Standard Library
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

// Private Macros
#define FIFO_CAPACITY 128      		// Define the buffer size
#define ERROR_BUF_NULL  -1     		// Error code for invalid buffer or null data

// Circular Buffer structure
typedef struct {
	uint8_t cbfifo[FIFO_CAPACITY];  // The buffer array
	size_t head;        			// Points to the next byte to write
	size_t tail;        			// Points to the next byte to read
	size_t length;      			// The current length of the buffer
} cbfifo_t;

// Function declarations
void cbfifo_init(cbfifo_t *cb);
size_t cbfifo_enqueue(cbfifo_t *buf, void *data, size_t nbyte);
size_t cbfifo_dequeue(cbfifo_t *buf, void *data, size_t nbyte);
size_t cbfifo_length(cbfifo_t *buf);
size_t cbfifo_capacity(cbfifo_t *buf);
bool cbfifo_is_full(cbfifo_t *buf);
bool cbfifo_is_empty(cbfifo_t *buf);

#endif // CIRCULAR_BUFFER_H
