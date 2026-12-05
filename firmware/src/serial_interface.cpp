#include <Arduino.h>

#include "serial_interface.h"
#include "registers.h"

// command letter + register + max data bytes, each byte with a space, plus some margin
constexpr uint8_t LINE_BUFFER_SIZE = 3 + (REG_MAX_WRITE_LENGTH + 1) * 3 + 8;

static char line_[LINE_BUFFER_SIZE];
static uint8_t line_length_ = 0;
static bool line_overflow_ = false;
static bool serial_initialised_ = false;

void serialInit(uint32_t baudrate)
{
    if (!serial_initialised_)
    {
        Serial.begin(baudrate);
        serial_initialised_ = true;
    }
}

static int8_t hexValue(char c)
{
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static char hexDigit(uint8_t value)
{
    return value < 10 ? '0' + value : 'A' + value - 10;
}

static void respondOk()
{
    Serial.print(F("> OK\r\n"));
}

static void respondError(const __FlashStringHelper* reason)
{
    Serial.print(F("> ERR "));
    Serial.print(reason);
    Serial.print(F("\r\n"));
}

static void respondRegisterError()
{
    // the error is reported directly, so it must not stay pending for LAST_ERROR
    switch (regTakeLastError())
    {
    case REG_ERR_UNKNOWN_REGISTER: respondError(F("unknown register")); break;
    case REG_ERR_INVALID_LENGTH: respondError(F("invalid length")); break;
    case REG_ERR_INVALID_VALUE: respondError(F("invalid value")); break;
    case REG_ERR_NOT_INITIALIZED: respondError(F("not initialized")); break;
    case REG_ERR_BUSY: respondError(F("busy")); break;
    default: respondError(F("failed")); break;
    }
}

static void respondBytes(const uint8_t* bytes, uint8_t length)
{
    Serial.print(F(">"));
    for (uint8_t i = 0; i < length; i++)
    {
        Serial.print(' ');
        Serial.print(hexDigit(bytes[i] >> 4));
        Serial.print(hexDigit(bytes[i] & 0x0F));
    }
    Serial.print(F("\r\n"));
}

static void processLine(const char* line, uint8_t length)
{
    uint8_t pos = 0;

    // skip leading spaces, ignore empty lines
    while (pos < length && (line[pos] == ' ' || line[pos] == '\t')) pos++;
    if (pos >= length) return;

    char command = line[pos++];
    if (command >= 'a' && command <= 'z') command -= 'a' - 'A';

    // parse the rest as hex bytes, two digits each, spaces are ignored
    uint8_t bytes[REG_MAX_WRITE_LENGTH + 1];  // register + data
    uint8_t count = 0;
    int8_t high_nibble = -1;

    for (; pos < length; pos++)
    {
        char c = line[pos];
        if (c == ' ' || c == '\t') continue;

        int8_t value = hexValue(c);
        if (value < 0)
        {
            respondError(F("invalid character"));
            return;
        }

        if (high_nibble < 0)
        {
            high_nibble = value;
        }
        else
        {
            if (count >= sizeof(bytes))
            {
                respondError(F("too many bytes"));
                return;
            }
            bytes[count++] = (high_nibble << 4) | value;
            high_nibble = -1;
        }
    }

    if (high_nibble >= 0)
    {
        respondError(F("incomplete byte"));
        return;
    }
    if (count == 0)
    {
        respondError(F("missing register"));
        return;
    }

    switch (command)
    {
    case 'W':
        {
            if (count < 2)
            {
                respondError(F("missing data"));
                return;
            }
            if (!regWrite(bytes[0], bytes + 1, count - 1))
            {
                respondRegisterError();
                return;
            }
            // run pending commands right away so "OK" is only sent when the command is finished
            regLoop();
            respondOk();
            break;
        }
    case 'R':
        {
            if (count != 1)
            {
                respondError(F("read takes only a register"));
                return;
            }
            uint8_t buffer[REG_MAX_READ_LENGTH];
            uint8_t read = regRead(bytes[0], buffer, sizeof(buffer));
            if (read == 0)
            {
                respondRegisterError();
                return;
            }
            respondBytes(buffer, read);
            break;
        }
    default:
        respondError(F("unknown command"));
        break;
    }
}

void serialLoop()
{
    while (Serial.available() > 0)
    {
        char c = Serial.read();

        if (c == '\r' || c == '\n')
        {
            // "\r\n" ends up as an empty second line, which is ignored
            if (line_overflow_) respondError(F("line too long"));
            else processLine(line_, line_length_);
            line_length_ = 0;
            line_overflow_ = false;
        }
        else if (line_length_ < LINE_BUFFER_SIZE)
        {
            line_[line_length_++] = c;
        }
        else
        {
            line_overflow_ = true;
        }
    }
}
