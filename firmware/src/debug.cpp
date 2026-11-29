#include "debug.h"
#include <util/atomic.h>

namespace
{
    struct DebugEntry
    {
        PGM_P format;
        uint16_t arg1;
        uint16_t arg2;
    };
}

constexpr uint8_t DEBUG_BUFFER_SIZE = 16;

static DebugEntry buffer_[DEBUG_BUFFER_SIZE];
static volatile uint8_t head_ = 0;  // next slot to write
static volatile uint8_t tail_ = 0;  // next slot to read
static volatile uint8_t lost_ = 0;  // entries dropped because the buffer was full
static volatile bool debug_enabled = true;  // set to false to disable debugging on startup

void debugInit()
{
    if (debug_enabled) DEBUG("Debugging is enabled");
}

void debugSetEnabled(bool enabled)
{
    debug_enabled = enabled;
}

bool debugIsEnabled()
{
    return debug_enabled;
}

void debugLog(PGM_P format, uint16_t arg1, uint16_t arg2)
{
    if (!debug_enabled) return;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        uint8_t next = (head_ + 1) % DEBUG_BUFFER_SIZE;
        if (next == tail_)
        {
            if (lost_ < 255) lost_++;
        }
        else
        {
            buffer_[head_] = {format, arg1, arg2};
            head_ = next;
        }
    }
}

void debugLoop()
{
    DebugEntry entry = {nullptr, 0, 0};
    uint8_t lost = 0;

    // only copy inside the atomic block, printing takes too long to block interrupts
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        lost = lost_;
        lost_ = 0;
        if (tail_ != head_)
        {
            entry = buffer_[tail_];
            tail_ = (tail_ + 1) % DEBUG_BUFFER_SIZE;
        }
    }

    if (lost > 0) Serial.printf(F("Debug: %u messages lost\r\n"), lost);
    if (entry.format != nullptr) Serial.printf(reinterpret_cast<const __FlashStringHelper*>(entry.format), entry.arg1, entry.arg2);
}
