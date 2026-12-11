/*
 * system_ceupdate.h - Online update from the Community Edition releases on GitHub
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 *
 * The check runs in the web server task; the screen and the web page only ask and read the state.
 * The install restarts the hotspot and downloads during the next boot, before the DMR network, the
 * modem and the web server take the internal RAM that HTTPS needs (see ceUpdateBootInstall).
 */
#pragma once
#include <Arduino.h>

enum CeUpdateState : uint8_t {
  CEU_IDLE, CEU_CHECKING, CEU_UP_TO_DATE, CEU_AVAILABLE, CEU_CHECK_FAILED,
  CEU_DOWNLOADING, CEU_INSTALL_FAILED, CEU_RESTARTING
};

// Channels: stable = GitHub releases, beta = pre-releases (tags like v2026.12.09.1-beta). Beta users
// also get stable releases that are newer. Any listed version can be installed: that is rollback.
enum CeChannel : uint8_t { CE_CH_STABLE = 0, CE_CH_BETA = 1 };
#define CE_MAX_RELEASES 12
struct CeRelease {
  char tag[32];
  char date[11];     // YYYY-MM-DD
  bool beta;
};

// Editions: the Community Edition and the BrandMeister Edition (DMR on BrandMeister only). On a board
// that has both (CE_EDITION_SWITCH) the update can install the other one: the choice lives in RAM and
// in the pending install, so a hotspot flashed by cable never keeps a stale choice.
enum CeEdition : uint8_t { CE_ED_COMMUNITY = 0, CE_ED_BM = 1 };
uint8_t       ceBuildEdition();             // the edition of this build
uint8_t       ceUpdateEdition();            // the edition the update installs (this one unless changed)
void          ceUpdateSetEdition(uint8_t ed);   // re-reads the list: each edition has its own file
bool          ceUpdateSwitching();          // the other edition is chosen: any listed version installs

const char   *ceVersion();                 // version of this build, e.g. "v2026.12.07" ("dev" = local build)
CeUpdateState ceUpdateState();
String        ceUpdateLatest();             // newest release of the channel, "" = not checked yet
String        ceUpdateTarget();             // the version being installed ("" = newest of the channel)
uint8_t       ceUpdateChannel();            // CE_CH_STABLE / CE_CH_BETA (NVS "ceupd"/"chan")
void          ceUpdateSetChannel(uint8_t ch);
int           ceReleaseCount();             // versions known after the last check, newest first
bool          ceReleaseGet(int i, CeRelease &out);
void          ceUpdateRequestInstallTag(const String &tag);   // one chosen version (rollback)
String        ceUpdateError();
void          ceUpdateRequestCheck();
void          ceUpdateRequestInstall();     // restart, download right after boot, restart into it
bool          ceUpdateBootInstall();        // setup(), after Wi-Fi starts: runs a pending install
void          processCeUpdate();            // web server task
bool          ceVersionNewer(const String &latest, const String &current);

// Shared by the knob update and the web page: download a firmware file into the other app slot and
// mark it for the next boot. Returns "" on success, else the reason. A file for another board is
// refused before it is activated.
String        otaDownloadToSlot(const String &url, int maxRetries = 3);
