/*
 * system_improv.h - Improv Wi-Fi over the USB serial port (https://www.improv-wifi.com/serial/)
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * The online installer (ESP Web Tools) uses it right after flashing to ask for the Wi-Fi network,
 * so a new hotspot joins the home network without the setup access point. It shares the serial
 * port with the text console: Improv packets start with "IMPROV", console commands never do.
 */
#pragma once
#include <Arduino.h>

bool improvFeed(uint8_t c);   // true when the byte belongs to an Improv packet (not to the console)
void improvTick();            // finishes a Wi-Fi provisioning in progress (call from the loop)
