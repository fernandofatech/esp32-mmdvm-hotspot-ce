/*
 * system_console.h - Serial console (USB) for setup, status and diagnostics
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Line based, 115200 baud. Type "help". Lines that start with '@' are machine readable JSON
 * (used by the test scripts in tools/). Physical access to the USB port is the authorization:
 * no web password is needed here, and secrets are never printed.
 */
#ifndef SYSTEM_CONSOLE_H
#define SYSTEM_CONSOLE_H

#include <Arduino.h>

void initConsole();
// Call often (main loop): reads the serial port and runs complete command lines
void pollConsole();
// Shared with the support file (src/system/system_extras.cpp)
#include <ArduinoJson.h>
void consoleFillStatus(JsonDocument &doc);   // same as "status"
void consoleFillStats(JsonDocument &doc);    // same as "stats"
void consoleWriteDiag(Print &out);           // same as "diag"

#endif // SYSTEM_CONSOLE_H
