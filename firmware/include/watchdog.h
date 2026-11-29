#pragma once

#include <Arduino.h>

void wdtInit();
void wdtDisable();
void wdtFeed();
uint8_t wdtGetBootReason();
