#ifndef DHT11_H
#define DHT11_H

#include <stdint.h>

// Define the I2C address for DHT11
#define DHT11_ADDR 0x40 // Replace with actual DHT11 I2C address if specified

// Function prototypes
void dht11_gpio_init(void);
void dht11_i2c_start(void);
void dht11_i2c_stop(void);
void dht11_i2c_write_byte(uint8_t data);
uint8_t dht11_i2c_read_bit(void);
uint8_t dht11_i2c_read_byte(void);
void dht11_read_data(uint8_t *data);
uint8_t dht11_scan_address(void);


#endif // DHT11_H
