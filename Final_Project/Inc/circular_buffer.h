/**
 * @file    circular_buffer.h
 * @brief   Circular Buffer Interface for PES Project
 *
 *          This header file provides the structure definition and function
 *          prototypes for implementing and using a circular buffer (FIFO).
 *          It includes functions to initialize the buffer, enqueue and dequeue
 *          data, and check buffer properties such as capacity and fullness.
 *
 * @author  Parth Varsani
 * @date    December 11th, 2024
 */

#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

// Standard Library Includes
#include <stddef.h>         // For size_t
#include <stdint.h>         // For uint8_t
#include <stdbool.h>        // For boolean type

// Macros
#define FIFO_CAPACITY 128   /**< Maximum size of the circular buffer in bytes */
#define ERROR_BUF_NULL -1   /**< Error code for invalid buffer or null data */

/**
 * @brief Circular Buffer Data Structure
 *
 *        This structure represents a circular buffer used for FIFO data
 *        storage. It tracks the buffer array, head, tail, and current length.
 */
typedef struct {
	uint8_t cbfifo[FIFO_CAPACITY]; /**< Buffer array to hold data */
	size_t head; /**< Index of the next byte to write */
	size_t tail; /**< Index of the next byte to read */
	size_t length; /**< Current number of elements in the buffer */
} cbfifo_t;

// Function Prototypes

/**
 * @brief   Initialize the circular buffer.
 *
 * @param   cb Pointer to the circular buffer structure.
 */
void cbfifo_init(cbfifo_t *cb);

/**
 * @brief   Add data to the circular buffer.
 *
 * @param   buf    Pointer to the circular buffer structure.
 * @param   data   Pointer to the data to be enqueued.
 * @param   nbyte  Number of bytes to enqueue.
 *
 * @return  size_t Number of bytes successfully enqueued.
 *                  Returns 0 if the buffer is full or input is invalid.
 */
size_t cbfifo_enqueue(cbfifo_t *buf, void *data, size_t nbyte);

/**
 * @brief   Remove data from the circular buffer.
 *
 * @param   buf    Pointer to the circular buffer structure.
 * @param   data   Pointer to the destination buffer to store dequeued data.
 * @param   nbyte  Number of bytes to dequeue.
 *
 * @return  size_t Number of bytes successfully dequeued.
 *                  Returns 0 if the buffer is empty or input is invalid.
 */
size_t cbfifo_dequeue(cbfifo_t *buf, void *data, size_t nbyte);

/**
 * @brief   Get the current length of the circular buffer.
 *
 * @param   buf Pointer to the circular buffer structure.
 *
 * @return  size_t The number of bytes currently stored in the buffer.
 */
size_t cbfifo_length(cbfifo_t *buf);

/**
 * @brief   Get the capacity of the circular buffer.
 *
 * @param   buf Pointer to the circular buffer structure.
 *
 * @return  size_t The maximum number of bytes the buffer can hold.
 */
size_t cbfifo_capacity(cbfifo_t *buf);

/**
 * @brief   Check if the circular buffer is full.
 *
 * @param   buf Pointer to the circular buffer structure.
 *
 * @return  bool True if the buffer is full, false otherwise.
 */
bool cbfifo_is_full(cbfifo_t *buf);

/**
 * @brief   Check if the circular buffer is empty.
 *
 * @param   buf Pointer to the circular buffer structure.
 *
 * @return  bool True if the buffer is empty, false otherwise.
 */
bool cbfifo_is_empty(cbfifo_t *buf);

#endif // CIRCULAR_BUFFER_H
