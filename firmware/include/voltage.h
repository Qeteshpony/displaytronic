#pragma once

#include "pins.h"

void measureVoltages();
uint16_t getVoltageLogic();
uint16_t getVoltageFlipdot();
void voltageInit();
void voltageLoop();
