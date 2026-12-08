#include <Arduino.h>
#include <util/atomic.h>

#include "registers.h"
#include "debug.h"
#include "version.h"
#include "light.h"
#include "voltage.h"
#include "watchdog.h"

constexpr uint8_t REG_STATUS = 0x00;
constexpr uint8_t REG_VERSION = 0x01;
constexpr uint8_t REG_COMMAND = 0x02;
constexpr uint8_t REG_LAST_ERROR = 0x03;
constexpr uint8_t REG_BOOT_REASON = 0x04;
constexpr uint8_t REG_NUM_BOARDS = 0x10;
constexpr uint8_t REG_PULSE_LENGTH = 0x11;
constexpr uint8_t REG_SLOW_UPDATE_LENGTH = 0x12;
constexpr uint8_t REG_DEBUG = 0x13;
constexpr uint8_t REG_VOLTAGE_LOGIC = 0x20;
constexpr uint8_t REG_VOLTAGE_FLIPDOT = 0x21;
constexpr uint8_t REG_PIXEL = 0x30;
constexpr uint8_t REG_ROW_BITS = 0x31;
constexpr uint8_t REG_ROW_00 = 0x40;
constexpr uint8_t REG_ROW_11 = 0x4B;
constexpr uint8_t REG_LIGHT_BRIGHTNESS = 0xA0;

constexpr uint8_t STATUS_BUSY = 0;
constexpr uint8_t STATUS_DISPLAY_INITIALIZED = 1;
constexpr uint8_t STATUS_DEBUG_ENABLED = 2;
constexpr uint8_t STATUS_ERROR = 3;

constexpr uint8_t CMD_REINIT = 0x01;
constexpr uint8_t CMD_CLEAR_BUFFER = 0x10;
constexpr uint8_t CMD_FILL_BUFFER = 0x11;
constexpr uint8_t CMD_UPDATE = 0x20;
constexpr uint8_t CMD_UPDATE_SLOW = 0x21;
constexpr uint8_t CMD_CLEAR_DISPLAY = 0x22;
constexpr uint8_t CMD_FILL_DISPLAY = 0x23;

// zero padded buffer for row data: writeRowBits reads a full row even if fewer bytes were received
// worst case: 8 boards (28 bytes per row), second row starts at byte 28 -> 56 bytes
constexpr uint8_t ROW_BUFFER_SIZE = 56;

static Display* display_ = nullptr;
static volatile uint8_t pending_command_ = 0;
static volatile uint8_t pending_data_ = 0;
static volatile bool busy_ = false;  // set when a command that flips dots is accepted, cleared when it has finished
static volatile uint8_t last_error_ = REG_ERR_NONE;  // sticky until LAST_ERROR is read

void regInit(Display& display)
{
    display_ = &display;
}

static uint8_t writeRegister(uint8_t reg, const uint8_t* data, uint8_t length)
{
    if (display_ == nullptr) return REG_ERR_NOT_INITIALIZED;
    if (length > REG_MAX_WRITE_LENGTH) return REG_ERR_INVALID_LENGTH;
    // a pending command would otherwise be overwritten or see data written after it was sent
    if (busy_) return REG_ERR_BUSY;

    switch (reg)
    {
    case REG_COMMAND:
        {
            if (length < 1) return REG_ERR_INVALID_LENGTH;
            uint8_t command = data[0];
            switch (command)
            {
            case CMD_CLEAR_BUFFER:
                {
                    // only touches the frame buffer, safe to run right away
                    display_->clear(false);
                    break;
                }
            case CMD_FILL_BUFFER:
                {
                    display_->fill(Display::WHITE);
                    break;
                }
            case CMD_UPDATE:
            case CMD_UPDATE_SLOW:
            case CMD_CLEAR_DISPLAY:
            case CMD_FILL_DISPLAY:
            case CMD_REINIT:
                {
                    // these flip dots and have to run in the main loop
                    if (!display_->isInitialized()) return REG_ERR_NOT_INITIALIZED;
                    pending_command_ = command;
                    pending_data_ = 0;
                    busy_ = true;
                    break;
                }
            default:
                return REG_ERR_INVALID_VALUE;
            }
            return REG_ERR_NONE;
        }
    case REG_NUM_BOARDS:
        {
            if (length < 1) return REG_ERR_INVALID_LENGTH;
            uint8_t num_boards = data[0];
            if (num_boards < 1 || num_boards > Display::MAX_BOARDS) return REG_ERR_INVALID_VALUE;
            // the number of boards can only be set once, a different value would be silently ignored
            if (display_->isInitialized() && num_boards != display_->getNumBoards()) return REG_ERR_INVALID_VALUE;
            pending_command_ = CMD_REINIT;
            pending_data_ = num_boards;
            busy_ = true;
            return REG_ERR_NONE;
        }
    case REG_PULSE_LENGTH:
        {
            if (length < 2) return REG_ERR_INVALID_LENGTH;
            display_->setPulseLength((data[0] << 8) | data[1]);
            return REG_ERR_NONE;
        }
    case REG_SLOW_UPDATE_LENGTH:
        {
            if (length < 2) return REG_ERR_INVALID_LENGTH;
            display_->setSlowUpdateLength((data[0] << 8) | data[1]);
            return REG_ERR_NONE;
        }
    case REG_DEBUG:
        {
            if (length < 1) return REG_ERR_INVALID_LENGTH;
            if (data[0] > 1) return REG_ERR_INVALID_VALUE;
            debugSetEnabled(data[0]);
            return REG_ERR_NONE;
        }
    case REG_PIXEL:
        {
            if (length < 3) return REG_ERR_INVALID_LENGTH;
            if (!display_->isInitialized()) return REG_ERR_NOT_INITIALIZED;
            display_->setPixel(data[0], data[1], data[2]);
            return REG_ERR_NONE;
        }
    case REG_ROW_BITS:
        {
            // metadata (y, x, length) followed by at least one byte of image data
            if (length < 4) return REG_ERR_INVALID_LENGTH;
            if (!display_->isInitialized()) return REG_ERR_NOT_INITIALIZED;
            uint8_t y = data[0];
            uint8_t x = data[1];
            uint8_t bit_length = data[2];
            display_->writeRowBits(x, y, bit_length, data + 3, length - 3);
            return REG_ERR_NONE;
        }
    case REG_ROW_00 ... REG_ROW_11:
        {
            if (length < 1) return REG_ERR_INVALID_LENGTH;
            if (!display_->isInitialized()) return REG_ERR_NOT_INITIALIZED;
            // copy into a zero padded buffer so incomplete rows are filled with black dots
            uint8_t buffer[ROW_BUFFER_SIZE] = {};
            memcpy(buffer, data, length);
            uint8_t y = reg - REG_ROW_00;
            uint8_t bytes_per_row = display_->getBytesPerRow();
            uint8_t rows = (length + bytes_per_row - 1) / bytes_per_row;
            for (uint8_t row = 0; row < rows; row++)
            {
                if (y + row >= Display::DISPLAY_HEIGHT) break;
                display_->writeRowBits(0, y + row, bytes_per_row * 8, buffer + row * bytes_per_row, bytes_per_row);
            }
            return REG_ERR_NONE;
        }
    case REG_LIGHT_BRIGHTNESS:
        {
            if (length < 1) return REG_ERR_INVALID_LENGTH;
            lightSetBrightness256(data[0]);
            return REG_ERR_NONE;
        }
    default:
        return REG_ERR_UNKNOWN_REGISTER;
    }
}

static uint8_t readRegister(uint8_t reg, uint8_t* buffer, uint8_t buffer_size)
{
    if (display_ == nullptr) return 0;

    switch (reg)
    {
    case REG_STATUS:
        {
            if (buffer_size < 1) return 0;
            uint8_t status = 0;
            status |= display_->isInitialized() << STATUS_DISPLAY_INITIALIZED;
            status |= debugIsEnabled() << STATUS_DEBUG_ENABLED;
            status |= busy_ << STATUS_BUSY;
            status |= (last_error_ != REG_ERR_NONE) << STATUS_ERROR;
            buffer[0] = status;
            return 1;
        }
    case REG_VERSION:
        {
            if (buffer_size < 2) return 0;
            buffer[0] = INTERFACE_VERSION_MAJOR;
            buffer[1] = INTERFACE_VERSION_MINOR;
            return 2;
        }
    case REG_LAST_ERROR:
        {
            if (buffer_size < 1) return 0;
            buffer[0] = regTakeLastError();
            return 1;
        }
    case REG_BOOT_REASON:
        {
            if (buffer_size < 1) return 0;
            buffer[0] = wdtGetBootReason();
            return 1;
        }
    case REG_NUM_BOARDS:
        {
            if (buffer_size < 1) return 0;
            buffer[0] = display_->getNumBoards();
            return 1;
        }
    case REG_PULSE_LENGTH:
        {
            if (buffer_size < 2) return 0;
            uint16_t length = display_->getPulseLength();
            buffer[0] = length >> 8;
            buffer[1] = length & 0xFF;
            return 2;
        }
    case REG_SLOW_UPDATE_LENGTH:
        {
            if (buffer_size < 2) return 0;
            uint16_t length = display_->getSlowUpdateLength();
            buffer[0] = length >> 8;
            buffer[1] = length & 0xFF;
            return 2;
        }
    case REG_DEBUG:
        {
            if (buffer_size < 1) return 0;
            buffer[0] = debugIsEnabled();
            return 1;
        }
    case REG_VOLTAGE_LOGIC:
        {
            if (buffer_size < 2) return 0;
            uint16_t voltage = getVoltageLogic();
            buffer[0] = voltage >> 8;
            buffer[1] = voltage & 0xFF;
            return 2;
        }
    case REG_VOLTAGE_FLIPDOT:
        {
            if (buffer_size < 2) return 0;
            uint16_t voltage = getVoltageFlipdot();
            buffer[0] = voltage >> 8;
            buffer[1] = voltage & 0xFF;
            return 2;
        }
    case REG_ROW_00 ... REG_ROW_11:
        {
            if (!display_->isInitialized())
            {
                last_error_ = REG_ERR_NOT_INITIALIZED;
                return 0;
            }
            uint8_t bytes_per_row = display_->getBytesPerRow();
            if (buffer_size < bytes_per_row) return 0;
            uint8_t row = reg - REG_ROW_00;
            for (uint8_t i = 0; i < bytes_per_row; i++) buffer[i] = display_->getRowByte(row, i);
            return bytes_per_row;
        }
    case REG_LIGHT_BRIGHTNESS:
        {
            if (buffer_size < 1) return 0;
            buffer[0] = lightGetBrightness256();
            return 1;
        }
    default:
        last_error_ = REG_ERR_UNKNOWN_REGISTER;
        return 0;
    }
}

bool regWrite(uint8_t reg, const uint8_t* data, uint8_t length)
{
    uint8_t error = writeRegister(reg, data, length);
    if (error == REG_ERR_NONE)
    {
        DEBUG("Write 0x%02X: %u bytes", reg, length);
        return true;
    }
    last_error_ = error;
    DEBUG("Write 0x%02X failed: error %u", reg, error);
    return false;
}

uint8_t regTakeLastError()
{
    uint8_t error = REG_ERR_NONE;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        error = last_error_;
        last_error_ = REG_ERR_NONE;
    }
    return error;
}

uint8_t regRead(uint8_t reg, uint8_t* buffer, uint8_t buffer_size)
{
    uint8_t length = readRegister(reg, buffer, buffer_size);
    if (length == 1) DEBUG("Read 0x%02X: %u", reg, buffer[0]);
    else if (length == 2) DEBUG("Read 0x%02X: %u", reg, (buffer[0] << 8) | buffer[1]);
    else if (length > 0) DEBUG("Read 0x%02X: %u bytes", reg, length);
    else DEBUG("Read 0x%02X failed", reg);
    return length;
}

void regLoop()
{
    if (display_ == nullptr) return;

    uint8_t command = 0;
    uint8_t data = 0;
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        command = pending_command_;
        data = pending_data_;
        pending_command_ = 0;
        pending_data_ = 0;
    }

    if (command != 0) DEBUG("Command 0x%02X, data %u", command, data);

    switch (command)
    {
    case CMD_UPDATE:
        {
            display_->update();
            break;
        }
    case CMD_UPDATE_SLOW:
        {
            display_->update(true);
            break;
        }
    case CMD_CLEAR_DISPLAY:
        {
            display_->clear();
            break;
        }
    case CMD_FILL_DISPLAY:
        {
            display_->fill(Display::WHITE);
            display_->update();
            break;
        }
    case CMD_REINIT:
        {
            if (data != 0 && !display_->isInitialized()) display_->init(data);
            else display_->init();
            break;
        }
    default:
        break;
    }

    // accept new commands only after the running one has finished
    if (command != 0) busy_ = false;
}
