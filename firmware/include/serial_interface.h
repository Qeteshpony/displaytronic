#pragma once

// text based control interface on the UART, uses the same registers as I2C
//   W <register> <data...>   write, e.g. "W 30 05 03 01" or "W30050301"
//   R <register>             read, e.g. "R 20"
// every byte consists of exactly two hex digits, spaces are optional, case does not matter
// responses start with "> ": "> OK", "> ERR <reason>" or the read bytes as hex
// Serial itself is started by debugInit()

void serialLoop();
