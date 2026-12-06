/*
 * system_ceupdate.h - Online update from the Community Edition releases on GitHub
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * The check and the download run in the web server task (enough internal RAM for HTTPS, see
 * system_fwcheck.cpp); the screen and the web page only ask for them and read the state.
 */
#pragma once
#include <Arduino.h>

enum CeUpdateState : uint8_t {
  CEU_IDLE, CEU_CHECKING, CEU_UP_TO_DATE, CEU_AVAILABLE, CEU_CHECK_FAILED,
  CEU_DOWNLOADING, CEU_INSTALL_FAILED, CEU_RESTARTING
};

const char   *ceVersion();                 // version of this build, e.g. "v2026.12.07" ("dev" = local build)
CeUpdateState ceUpdateState();
String        ceUpdateLatest();             // latest release tag, "" = not checked yet
String        ceUpdateError();
void          ceUpdateRequestCheck();
void          ceUpdateRequestInstall();     // download to the other slot, then restart into it
void          processCeUpdate();            // web server task
bool          ceVersionNewer(const String &latest, const String &current);

// Shared by the knob update and the web page: download a firmware file into the other app slot and
// mark it for the next boot. Returns "" on success, else the reason. A file for another board is
// refused before it is activated.
String        otaDownloadToSlot(const String &url, int maxRetries = 3);
