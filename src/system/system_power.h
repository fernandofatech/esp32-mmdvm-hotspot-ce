/*
 * system_power.h - CPU clock and Wi-Fi power save by activity
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * Profiles (NVS "pwr_mode", web and console):
 *   0 performance  240 MHz always, Wi-Fi modem sleep off (lowest latency, highest drain)
 *   1 balanced     240 MHz while busy, 80 MHz when idle; Wi-Fi minimum modem sleep (default)
 *   2 saver        like balanced, plus maximum Wi-Fi modem sleep while idle (longer battery life,
 *                  the first packets of a call may arrive a little later)
 * Busy = a call on the radio or from the network, web or console use, OTA. Idle after 20 s.
 */
#ifndef SYSTEM_POWER_H
#define SYSTEM_POWER_H

#include <Arduino.h>

extern uint8_t powerMode;            // 0 performance, 1 balanced, 2 saver

void initPower();
void powerTick();                    // call from the main loop
void powerActivity();                // something happened that needs full speed for a while
const char *powerModeName(uint8_t mode);
bool powerIsIdle();

#endif // SYSTEM_POWER_H
