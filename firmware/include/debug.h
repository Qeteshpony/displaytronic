#pragma once

#include <Arduino.h>

void debugInit();
void debugSetEnabled(bool enabled);
bool debugIsEnabled();

void debugLog(PGM_P format, uint16_t arg1 = 0, uint16_t arg2 = 0);
void debugLoop();

#define DEBUG(message, ...) debugLog(PSTR(message "\r\n"), ##__VA_ARGS__)
