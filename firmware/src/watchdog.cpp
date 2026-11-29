#include <avr/wdt.h>
#include "watchdog.h"
#include "debug.h"

// Watchdog is kept running on reboot so if the init process takes too long, it might trigger the watchdog and cause
// an infinite loop. To prevent that, the watchdog needs to be disabled on boot. Since that also clears the boot reason,
// it is stored in a variable for later use.

static uint8_t boot_reason __attribute__((section(".noinit")));

static void wdtInitEarly() __attribute__((naked, used, section(".init3")));
static void wdtInitEarly()
{
    boot_reason = MCUSR;
    MCUSR = 0;
    wdt_disable();
}

void wdtInit()
{
    wdt_enable(WDTO_1S);
    DEBUG("Watchdog is enabled.");
    DEBUG("Reboot Reason: 0x%x", wdtGetBootReason());
}

void wdtDisable()
{
    wdt_disable();
}

void wdtFeed()
{
    wdt_reset();
}

uint8_t wdtGetBootReason()
{
    return boot_reason;
}
