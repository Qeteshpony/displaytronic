#pragma once

#include <stdint.h>
#include "flipdot.h"

// register logic shared by all interfaces (I2C, serial)
// the functions know nothing about the transport, they only work on byte buffers

constexpr uint8_t REG_MAX_WRITE_LENGTH = 31;  // max data bytes per write (I2C buffer of 32 bytes minus the register byte)
constexpr uint8_t REG_MAX_READ_LENGTH = 32;   // buffer size that fits the longest read

void regInit(Display& display);

// write data to a register, returns false if the register is unknown or the data is invalid
bool regWrite(uint8_t reg, const uint8_t* data, uint8_t length);

// read a register into buffer, returns the number of bytes written to buffer (0 = unknown register)
uint8_t regRead(uint8_t reg, uint8_t* buffer, uint8_t buffer_size);

// execute pending commands that must not run in interrupt context (call from loop)
void regLoop();
