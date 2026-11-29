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
    debugInit();
    pinInit();
    voltageInit();
    regInit(display);
    i2cInit();  // the display is initialized via I2C or serial
    wdtInit();
}

void loop() {
    wdtFeed();
    serialLoop();
    regLoop();
    ledLoop();
    voltageLoop();
    debugLoop();
}
