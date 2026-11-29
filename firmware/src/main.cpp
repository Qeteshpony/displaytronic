#include <Arduino.h>
#include "watchdog.h"
#include "pin_init.h"
#include "flipdot.h"
#include "debug.h"
#include "registers.h"
#include "i2c_interface.h"
#include "serial_interface.h"
#include "status_led.h"
#include "voltage.h"

static Display display;

void setup() {
    serialInit(500000);
    debugSetEnabled(true);
    DEBUG("Reboot Reason: 0x%x", wdtGetBootReason());
    pinInit();
    regInit(display);
    i2cInit();  // the display is initialized via I2C or serial
    wdtEnable();
    DEBUG("Watchdog is enabled.");
}

void loop() {
    wdtFeed();
    serialLoop();
    regLoop();
    ledLoop();
    voltageLoop();
    debugLoop();
}
