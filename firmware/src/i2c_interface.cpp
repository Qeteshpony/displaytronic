#include <Wire.h>

#include "i2c_interface.h"
#include "registers.h"

static volatile uint8_t register_ = 0;  // register selected by the last write, used by the following read
static uint8_t disable_counter_ = 0;

static void onReceive(int count)
{
    // first byte is the register, the rest is data
    if (count == 0) return;
    register_ = Wire.read();

    uint8_t data[REG_MAX_WRITE_LENGTH];
    uint8_t length = 0;
    while (Wire.available() > 0 && length < sizeof(data)) data[length++] = Wire.read();

    // register only, without data: prepares a read
    if (length == 0) return;

    regWrite(register_, data, length);
}

static void onRequest()
{
    uint8_t buffer[REG_MAX_READ_LENGTH];
    uint8_t length = regRead(register_, buffer, sizeof(buffer));
    if (length > 0) Wire.write(buffer, length);
}

void i2cInit()
{
    i2cEnable();
}

void i2cEnable()
{
    // only enable again when every i2cDisable() call has been matched
    if (disable_counter_ > 1)
    {
        disable_counter_--;
    }
    else
    {
        disable_counter_ = 0;
        Wire.begin(I2C_ADDRESS);
        Wire.onReceive(onReceive);
        Wire.onRequest(onRequest);
    }
}

void i2cDisable()
{
    if (disable_counter_ == 0) Wire.end();
    disable_counter_++;
}
