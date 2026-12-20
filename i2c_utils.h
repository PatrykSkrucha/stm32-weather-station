#ifndef I2C_UTILS_H
#define I2C_UTILS_H
#include <stdint.h>

int i2c_master_read(uint8_t dev_addr, uint8_t reg, uint8_t *buf, uint32_t len);
int i2c_master_write(uint8_t dev_addr, uint8_t reg, const uint8_t *buf, uint32_t len);

#endif