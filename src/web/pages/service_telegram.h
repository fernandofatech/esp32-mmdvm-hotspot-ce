#include "../include/web_assets.h"
#include "../include/html_out.h"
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
 * System Telegram Page
 * Telegram Bot integration configuration
 */

#ifndef WEB_SERVICE_TELEGRAM_H
#define WEB_SERVICE_TELEGRAM_H

#include <Arduino.h>
#include "src/web/include/styles.h"
#include "src/web/include/navigation.h"
#include "src/web/include/utils.h"

extern bool telegramEnabled;
extern String telegramBotToken;
extern String telegramChatId;
extern bool telegramRicForwardEnabled;
extern String telegramRicList;
extern uint16_t telegramRicCooldown;

String getServiceTelegramPageHTML()
{
  HtmlOut html;
  html.reserve(37000);
  html = "<!DOCTYPE html><html lang='en'><head>";
  html += "<meta charset='UTF-8'>"
          "<meta name='viewport' content='width=device-width, initial-scale=1.0'>"
          "<title>Telegram Configuration</title>";
  html += getSharedStyles();
  html += "</head><body>";
  html += getNavigation("service-telegram");

  html += "<div class='container'>"
          "<h1>Telegram Configuration</h1>"
          "<p>Configure Telegram Bot integration for alerts and POCSAG message forwarding</p>"
          "<div class='admin-grid'>";

  // ── Card 1: Enable / Disable ─────────────────────────────────────────────
  html += "<div class='card'>"
          "<h3>Telegram Integration</h3>"
          "<div class='metric'>"
          "<span class='metric-label'>Enable Telegram:</span>";
  html += "<label class='switch'><input type='checkbox' id='tg-enabled'" + String(telegramEnabled ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>";
  html += "<div class='metric'><span class='metric-label'>Current Status:</span><span class='metric-value'>" + String(telegramEnabled ? "Enabled" : "Disabled") + "</span></div>";
  html += "<p style='font-size:0.85em;color:#666;margin-top:10px;'>Enable to allow sending messages via Telegram Bot API. Bot credentials must be configured in the next card.</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveTgService()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetTgService()'>Reset to Default</button>"
          "</div>"
          "</div>";

  // ── Card 2: Bot Credentials ───────────────────────────────────────────────
  html += "<div class='card'>"
          "<h3>Bot Settings</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Get your bot token from @BotFather on Telegram. Find your chat ID by messaging the bot and visiting the getUpdates API endpoint.</p>"
          "<form onsubmit=\"return false;\">"
          "<div class='metric'>"
          "<span class='metric-label'>Bot Token:</span>";
  html += "<input type='password' id='tg-token' value='" + htmlEscape(telegramBotToken) + "' placeholder='1234567890:AAF...' style='width:160px;padding-right:8px;font-family:monospace;' autocomplete='off'>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>Chat ID:</span>";
  html += "<input type='text' id='tg-chatid' value='" + htmlEscape(telegramChatId) + "' placeholder='123456789' style='width:160px;padding-right:8px;'>";
  html += "</div>"
          "</form>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveTgBot()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetTgBot()'>Clear Credentials</button>"
          "</div>"
          "</div>";

  // ── Card 3: Test Send ─────────────────────────────────────────────────────
  html += "<div class='card'>"
          "<h3>Test Message</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>Send a test message to verify your bot token and chat ID are correct. Telegram must be enabled and credentials saved first.</p>"
          "<div id='tg-test-result' style='margin-bottom:10px;min-height:20px;font-size:0.9em;'></div>"
          "<div class='action-buttons-vertical'>"
          "<button class='btn btn-primary' onclick='sendTgTest()'>Send Test Message</button>"
          "</div>"
          "</div>";

  // ── Card 4: RIC Forward Monitor ───────────────────────────────────────────
  html += "<div class='card'>"
          "<h3>POCSAG &rarr; Telegram Forward</h3>"
          "<p style='font-size:0.85em;color:#666;margin-bottom:10px;'>When enabled, incoming POCSAG messages for the listed RICs are automatically forwarded to your Telegram chat. Useful when you are not carrying your pager.</p>"
          "<p style='font-size:0.82em;color:#888;margin-bottom:10px;'><em>Note: This list is independent of the POCSAG whitelist/blacklist.</em></p>"
          "<div class='metric'>"
          "<span class='metric-label'>Enable Forwarding:</span>";
  html += "<label class='switch'><input type='checkbox' id='tg-ric-en'" + String(telegramRicForwardEnabled ? " checked" : "") + "><span class='slider'></span></label>";
  html += "</div>"
          "<div class='metric'>"
          "<span class='metric-label'>RIC List:</span>";
  html += "<input type='text' id='tg-ric-list' value='" + htmlEscape(telegramRicList) + "' placeholder='1234567,1123456' style='width:160px;padding-right:8px;'>";
  html += "</div>"
          "<p style='font-size:0.82em;color:#888;margin-top:4px;margin-bottom:8px;'>Comma-separated list of RICs to monitor</p>"
          "<div class='metric'>"
          "<span class='metric-label'>Cooldown (s):</span>";
  html += "<input type='number' id='tg-cooldown' value='" + String(telegramRicCooldown) + "' min='10' max='3600' style='width:80px;padding-right:8px;'>";
  html += "</div>"
          "<p style='font-size:0.82em;color:#888;margin-top:4px;'>Minimum seconds between forwards per RIC (10&ndash;3600)</p>"
          "<div class='action-buttons-vertical' style='margin-top:15px;'>"
          "<button class='btn btn-success' onclick='saveTgRic()'>Save</button>"
          "<button class='btn btn-danger' onclick='resetTgRic()'>Reset to Default</button>"
          "</div>"
          "</div>";

  html += "</div>"; // close admin-grid

  // Save All button
  html += "<div class='action-buttons-vertical' style='margin-top:20px;'>"
          "<button class='btn btn-success' onclick='saveAllTelegram()'>Save All</button>"
          "</div>"
          "<div class='info' style='margin-top:20px'>"
          "<strong>Note:</strong> Telegram settings are applied live &mdash; no reboot required. Use <b>Save All</b> to save all cards at once, or use the individual Save buttons on each card."
          "</div>";

  // ── JavaScript ────────────────────────────────────────────────────────────
  html += "<script src='/js/service-telegram-1.js?v=" WEB_ASSETS_HASH "'></script>";   // web/js/service-telegram-1.js

  html += "</div>"; // close container
  html += getFooter();
  html += "</body></html>";
  return html;
}

#endif // WEB_SERVICE_TELEGRAM_H
