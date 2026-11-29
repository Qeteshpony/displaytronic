#pragma once

#include <stdint.h>

constexpr uint8_t I2C_ADDRESS = 0x30;

void i2cInit();
void i2cEnable();
void i2cDisable();
