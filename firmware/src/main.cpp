#include <Arduino.h>
#include "watchdog.h"
#include "pin_init.h"
#include "flipdot.h"
#include "debug.h"
#include "registers.h"
#include "i2c_interface.h"
#include "serial_interface.h"
#include "voltage.h"

static Display display;

void setup() {
    debugInit(500000);  // also starts Serial for the serial control interface
    DEBUG("Debugging is enabled");
    DEBUG("Reboot Reason: 0x%x", wdtGetBootReason());
    pinInit();
    regInit(display);
    i2cInit();  // the display is initialized via I2C or serial
    wdtEnable();
    DEBUG("Watchdog is enabled.");
}

static uint32_t lastVoltageMeasurement_ = 0;

void loop() {
    wdtFeed();
    serialLoop();
    regLoop();

    if (millis() - lastVoltageMeasurement_ > 1000)
    {
        lastVoltageMeasurement_ = millis();
        measureVoltages();

        // slow blink the status LED until the display is initialized
        if (!display.isInitialized()) digitalWrite(PIN_STATUS_LED, !digitalRead(PIN_STATUS_LED));
    }
}
