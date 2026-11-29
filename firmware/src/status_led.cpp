#include "status_led.h"
#include "pins.h"

constexpr uint16_t LED_FLASH_TIME = 500;
constexpr uint16_t LED_BLINK_TIME = 1000;
static uint32_t led_start_ = 0;
static bool slow_blink_ = true;
static uint32_t led_blink_timer_ = 0;

void ledFlash()
{
    digitalWrite(PIN_STATUS_LED, HIGH);
    led_start_ = millis();
}

void ledSlowBlink(bool blink)
{
    slow_blink_ = blink;
}

void ledLoop()
{
    if (slow_blink_)
    {
        if (millis() - led_blink_timer_ > LED_BLINK_TIME)
        {
            led_blink_timer_ = millis();
            digitalWrite(PIN_STATUS_LED, !digitalRead(PIN_STATUS_LED));
        }
    }
    else if (millis() - LED_FLASH_TIME > led_start_) digitalWrite(PIN_STATUS_LED, LOW);
}
