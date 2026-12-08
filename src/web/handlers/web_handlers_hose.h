/*
 * ESP32 MMDVM Hotspot
 * Copyright (c) 2025-2026 PD2EMC and PD8JO
 *
 * Amateur Radio Non-Commercial License: free for licensed radio amateurs,
 * no commercial use without the written consent of the authors.
 * See LICENSE in the project root:
 * https://github.com/javastraat/esp32_mmdvm_hotspot
 */

/*
 * web_handlers_hose.h - "Active talkgroups" card of the dashboard (BrandMeister live activity)
 *
 *   GET  /api/hose                 table as JSON; keeps the feed open 15 s more (the card polls it
 *                                  only while "Watch" is on and the tab is visible)
 *   POST /api/hose-filter?all=0|1  filter: my country / all of BrandMeister (saved)
 * Both behind the same login as every other page (global middleware in system_webserver.cpp).
 */
#pragma once

void registerHoseRoutes();
