# Embedded Systems: USART Command Interpreter

## Overview

This project is a USART2-based command interpreter for an embedded system, developed in C. 
The system uses a circular buffer FIFO mechanism for handling input/output and 
processes commands such as `echo`, `LED control`, and `hexdump`. 
The project adheres to best practices for interrupt-driven USART communication, 
and integrates with standard C library functions like `printf()` and `getchar()`.


## Features

- USART2 Communication: Full-duplex communication using interrupts.
- Circular Buffer FIFO: Efficient transmit/receive data management using a 128-byte buffer.
- Command Interpreter: Supports various commands (`echo`, `led`, `hexdump`).
- LED Control: Toggle on-board LEDs using command-line input.
- Standard I/O Integration: Links standard C functions (`printf()`, `getchar()`) with the USART2 peripheral.

## System Requirements

- Microcontroller: STM32F091 microcontroller
- Baud Rate: 19200 bps
- USART Configuration: 8 data bits, odd parity, 1 stop bit
- System Clock: 24 MHz
- Toolchain: GCC ARM toolchain (or any compatible ARM compiler)

===== Command Interpreter Menu =====
Available commands:
1. echo [string]  - Echoes back the input string
2. led on         - Turns on the LED
3. led off        - Turns off the LED
4. hexdump [addr] [len] - Dumps memory in hex format
5. help           - Displays this menu
====================================

-> It is case insensitive so enter commands and arguments at ease.

## Project Structure

```plaintext
├── src/
│   ├── circular_buffer.c      # Circular Buffer FIFO implementation
│   ├── usart.c                # USART2 initialization and ISR handlers
│   ├── led.c                  # LED control implementation
│   ├── command.c              # Command processor implementation
│   └── main.c                 # Main entry point
├── inc/
│   ├── circular_buffer.h      # Circular buffer function declarations
│   ├── usart.h                # USART function declarations
│   ├── led.h                  # LED control declarations
│   └── command.h              # Command interpreter declarations
├── README.md                  # Project documentation
└── Makefile                   # Build script
