/*
 * system_ceupdate.cpp - Online update from the Community Edition releases on GitHub
 *
 * ESP32 MMDVM Hotspot - Copyright (c) 2025-2026 PD2EMC & PD8JO
 * Amateur Radio Non-Commercial License - see LICENSE
 */
#include "src/system/system_ceupdate.h"
#include "src/system/system_logger.h"
#include "src/system/fw_board_check.h"
#include "src/system/ce_logic.h"
#include "include/config.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <Update.h>
#include <Preferences.h>
#include <esp_heap_caps.h>
#include <LittleFS.h>

extern volatile bool espFirmwareUpdateActive;
extern volatile int espFirmwareUpdateProgress;
extern volatile unsigned long espFirmwareBytesTotal;
extern volatile unsigned long espFirmwareBytesWritten;
extern volatile bool rebootPending;

static volatile CeUpdateState state = CEU_IDLE;
static volatile bool wantCheck = false, wantInstall = false;
static String latestTag, lastError, installTag;

// Releases seen on GitHub, newest first (stable and beta). Filled by the web server task, read by the
// screen and the web page: count is set after the rows are written.
static CeRelease releases[CE_MAX_RELEASES];
static volatile int releaseCount = 0;
static uint8_t channel = 0xFF;            // 0xFF = not read from NVS yet
#ifdef CE_EDITION_BM
static const uint8_t BUILD_EDITION = CE_ED_BM;
#else
static const uint8_t BUILD_EDITION = CE_ED_COMMUNITY;
#endif
static uint8_t edition = BUILD_EDITION;   // what the update installs; RAM only (see the header)

uint8_t ceBuildEdition() { return BUILD_EDITION; }
uint8_t ceUpdateEdition() { return edition; }
bool ceUpdateSwitching() { return edition != BUILD_EDITION; }

// This board's firmware file of the chosen edition
static String assetName() {
#if CE_EDITION_SWITCH
  return String(CE_BOARD_ASSET_BASE) + (edition == CE_ED_BM ? "-bm" : "") + "-app.bin";
#else
  return CE_BOARD_ASSET;
#endif
}

// The pending install and the channel live in LittleFS, not NVS: on hotspots with many settings the
// NVS has no room left for strings, and a version written there silently kept the old one (the boot
// then installed the wrong release). Files: /ceupdate_pending (the tag, "" = newest), /ceupdate_chan.
static const char *F_PENDING = "/ceupdate_pending";
static const char *F_CHAN = "/ceupdate_chan";

static bool fsWrite(const char *path, const String &v) {
  File f = LittleFS.open(path, "w");
  if (!f) return false;
  size_t n = f.print(v);
  f.close();
  return n == v.length();
}

static bool fsRead(const char *path, String &out) {
  if (!LittleFS.exists(path)) return false;
  File f = LittleFS.open(path, "r");
  if (!f) return false;
  out = f.readString();
  f.close();
  out.trim();
  return true;
}

const char *ceVersion() { return CE_VERSION; }
CeUpdateState ceUpdateState() { return state; }
String ceUpdateLatest() { return latestTag; }
String ceUpdateError() { return lastError; }
String ceUpdateTarget() { return installTag; }
int ceReleaseCount() { return releaseCount; }
bool ceReleaseGet(int i, CeRelease &out) {
  if (i < 0 || i >= releaseCount) return false;
  out = releases[i];
  return true;
}
void ceUpdateRequestCheck() { if (state != CEU_DOWNLOADING && state != CEU_CHECKING) { state = CEU_CHECKING; wantCheck = true; } }
static bool canInstall() {
  return state == CEU_AVAILABLE || state == CEU_UP_TO_DATE || state == CEU_INSTALL_FAILED || state == CEU_CHECK_FAILED;
}
void ceUpdateRequestInstall() {
  if (!canInstall()) return;
  installTag = state == CEU_AVAILABLE ? latestTag : String("");   // "" = the newest of the channel, checked at boot
  state = CEU_DOWNLOADING; wantInstall = true;
}
void ceUpdateRequestInstallTag(const String &tag) {
  if (!canInstall() || !ceTagParse(tag.c_str()).ok) return;
  installTag = tag;
  state = CEU_DOWNLOADING; wantInstall = true;
}

uint8_t ceUpdateChannel() {
  if (channel == 0xFF) {
    String v;
    // a beta build starts on the beta channel, a stable one on stable
    if (fsRead(F_CHAN, v)) channel = v == "beta" ? CE_CH_BETA : CE_CH_STABLE;
    else channel = ceTagIsBeta(CE_VERSION) ? CE_CH_BETA : CE_CH_STABLE;
  }
  return channel;
}

// Newest release of the channel: stable = newest non-beta, beta = newest of all.
static String channelLatest() {
  uint8_t ch = ceUpdateChannel();
  for (int i = 0; i < releaseCount; i++)
    if (ch == CE_CH_BETA || !releases[i].beta) return String(releases[i].tag);
  return "";
}

static void refreshState() {
  latestTag = channelLatest();
  // the other edition is always "available": the same version of it is a different firmware
  if (latestTag.length()) state = ceUpdateSwitching() || ceVersionNewer(latestTag, ceVersion()) ? CEU_AVAILABLE : CEU_UP_TO_DATE;
}

void ceUpdateSetEdition(uint8_t ed) {
#if CE_EDITION_SWITCH
  if (ed > CE_ED_BM || ed == edition) return;
  if (state == CEU_DOWNLOADING || state == CEU_RESTARTING) return;
  edition = ed;
  addLogMessage(String("[Update] Edition to install: ") + (ed == CE_ED_BM ? "BrandMeister Edition" : "Community Edition"));
  releaseCount = 0;                    // the list holds only versions that carry the edition's file
  latestTag = "";
  state = CEU_IDLE;
  ceUpdateRequestCheck();
#else
  (void)ed;
#endif
}

void ceUpdateSetChannel(uint8_t ch) {
  if (ch > CE_CH_BETA) return;
  channel = ch;
  if (!fsWrite(F_CHAN, ch == CE_CH_BETA ? "beta" : "stable")) addLogMessage("[Update] Could not save the channel");
  addLogMessage(String("[Update] Channel: ") + (ch == CE_CH_BETA ? "beta" : "stable"));
  if (state != CEU_DOWNLOADING && state != CEU_RESTARTING && state != CEU_CHECKING && releaseCount) refreshState();
}

bool ceVersionNewer(const String &latest, const String &current) {
  return ceTagNewer(latest.c_str(), current.c_str());   // see ce_logic.h (tested on the host)
}

// Value of "key" in the JSON text between from and to: a string (without quotes) or a bare word.
static String jsonValue(const String &b, const char *key, int from, int to) {
  int k = b.indexOf(key, from);
  if (k < 0 || k >= to) return "";
  int c = b.indexOf(':', k + strlen(key));
  if (c < 0 || c >= to) return "";
  int a = c + 1;
  while (a < to && (b[a] == ' ' || b[a] == '\n' || b[a] == '\r' || b[a] == '\t')) a++;
  if (a >= to) return "";
  if (b[a] == '"') {
    int e = b.indexOf('"', a + 1);
    return e > a && e < to ? b.substring(a + 1, e) : String("");
  }
  int e = a;
  while (e < to && b[e] != ',' && b[e] != '}' && b[e] != ' ' && b[e] != '\n') e++;
  return b.substring(a, e);
}

// The newest releases from the GitHub API, newest first, only those that carry this board's file.
// The answer (tens of KB) lands in PSRAM; HTTPS itself needs internal RAM, so after hours on the air
// this can fail like the old check did: the install path then checks again right after a restart.
static bool getReleaseList(const char *url, bool github, String &b, int &code) {
  HTTPClient http;
  http.setConnectTimeout(6000);
  http.setTimeout(15000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.begin(url);
  http.setUserAgent("esp32-mmdvm-hotspot-ce");
  if (github) http.addHeader("Accept", "application/vnd.github+json");
  code = http.GET();
  if (code == 200) b = http.getString();
  http.end();
  return code == 200 && b.indexOf("\"tag_name\"") >= 0;
}

// A negative code is no HTTP answer at all: the TLS handshake or the TCP connect failed. That is
// mostly a moment without internal RAM (a DMR burst, a web page being built, Wi-Fi buffers), so it
// is tried twice more after a pause instead of reporting "unavailable" at once.
static bool getReleaseListRetry(const char *url, bool github, String &b, int &code) {
  for (int attempt = 0; attempt < 3; attempt++) {
    if (attempt) {
      addLogMessage("[Update] No answer from " + String(github ? "GitHub" : "the site") + " (" + String(code) +
                    "), internal RAM free " + String(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)) +
                    ", largest block " + String(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)) +
                    ": trying again");
      delay(1500);
    }
    b = "";
    if (getReleaseList(url, github, b, code)) return true;
    if (code >= 0) return false;            // a real HTTP answer (404, 403...): no use repeating it
  }
  return false;
}

static bool fetchReleases() {
  // The project site first (no rate limit), the GitHub API if the site is down or stale
  String b;
  int siteCode = 0, ghCode = 0;
  if (!getReleaseListRetry(CE_RELEASES_SITE_URL, false, b, siteCode)) {
    b = "";
    if (!getReleaseListRetry(CE_RELEASES_API_URL, true, b, ghCode)) {
      lastError = "Release list unavailable (site " + String(siteCode) + ", GitHub " + String(ghCode) +
                  (ghCode == 403 ? ": hourly limit of this IP, try later" : "") + ")";
      return false;
    }
  }
  CeRelease found[CE_MAX_RELEASES];
  int n = 0, k = 0;
  while (n < CE_MAX_RELEASES) {
    int t = b.indexOf("\"tag_name\"", k);
    if (t < 0) break;
    int next = b.indexOf("\"tag_name\"", t + 10);
    int end = next < 0 ? (int)b.length() : next;
    k = end;
    String tag = jsonValue(b, "\"tag_name\"", t, end);
    if (!ceTagParse(tag.c_str()).ok || tag.length() >= sizeof(found[0].tag)) continue;
    if (jsonValue(b, "\"draft\"", t, end) == "true") continue;
    int asset = b.indexOf(assetName() + "\"", t);
    if (asset < 0 || asset >= end) continue;        // a release without this board's file
    CeRelease r;
    memset(&r, 0, sizeof(r));
    strncpy(r.tag, tag.c_str(), sizeof(r.tag) - 1);
    String date = jsonValue(b, "\"published_at\"", t, end);
    strncpy(r.date, date.c_str(), 10);
    r.beta = jsonValue(b, "\"prerelease\"", t, end) == "true" || ceTagIsBeta(r.tag);
    int i = n++;                                    // insertion sort, newest first
    while (i > 0 && ceTagCompare(found[i - 1].tag, r.tag) < 0) { found[i] = found[i - 1]; i--; }
    found[i] = r;
  }
  if (!n) {
    lastError = ceUpdateSwitching() ? "No release of this edition for this board" : "No release for this board";
    return false;
  }
  releaseCount = 0;
  for (int i = 0; i < n; i++) releases[i] = found[i];
  releaseCount = n;
  return true;
}

static String tagUrl(const String &tag) { return String(CE_RELEASE_TAG_DOWNLOAD) + tag + "/" + assetName(); }

String otaDownloadToSlot(const String &url, int maxRetries) {
  espFirmwareUpdateActive = true;
  espFirmwareUpdateProgress = 0;
  espFirmwareBytesTotal = 0;
  espFirmwareBytesWritten = 0;
  String err;
  for (int attempt = 1; attempt <= maxRetries; attempt++) {
    if (attempt > 1) { addLogMessage("[OTA] Retry " + String(attempt) + "/" + String(maxRetries)); delay(1000); }
    HTTPClient http;
    http.begin(url);
    http.setTimeout(OTA_TIMEOUT);
    http.setFollowRedirects(HTTPC_FORCE_FOLLOW_REDIRECTS);
    int code = http.GET();
    addLogMessage("[OTA] " + url + " -> HTTP " + String(code));
    if (code != HTTP_CODE_OK) { err = "Download failed (HTTP " + String(code) + ")"; http.end(); continue; }
    int len = http.getSize();
    if (len <= 0) { err = "Invalid content length"; http.end(); continue; }
    espFirmwareBytesTotal = len;
    if (!Update.begin(len)) { err = "Not enough space for the update"; http.end(); break; }
    WiFiClient *client = http.getStreamPtr();
    FwBoardScanner scan; scan.reset();
    uint8_t buf[1024];
    size_t written = 0;
    unsigned long lastData = millis();
    bool fail = false;
    while (written < (size_t)len && millis() - lastData < 20000) {
      size_t avail = client->available();
      if (!avail) { if (!http.connected()) break; delay(2); continue; }
      size_t n = client->read(buf, min(avail, sizeof(buf)));
      if (!n) continue;
      lastData = millis();
      scan.feed(buf, n);
      if (Update.write(buf, n) != n) { fail = true; break; }
      written += n;
      espFirmwareBytesWritten = written;
      espFirmwareUpdateProgress = written * 100 / len;
    }
    http.end();
    if (fail || written != (size_t)len) {
      Update.abort();
      err = fail ? "Flash write failed" : "Download incomplete (" + String(written) + "/" + String(len) + ")";
      continue;
    }
    String board = fwBoardCheckResult(scan);
    if (board.length()) { Update.abort(); err = "Wrong firmware: " + board; break; }
    if (!Update.end(true)) { err = "Update failed (code " + String(Update.getError()) + ")"; Update.abort(); continue; }
    espFirmwareUpdateProgress = 100;
    espFirmwareUpdateActive = false;
    addLogMessage("[OTA] Firmware written to the other slot (" + String(len) + " bytes), active on next boot");
    return "";
  }
  espFirmwareUpdateActive = false;
  addLogMessage("[OTA] Failed: " + err);
  return err.length() ? err : String("Download failed");
}

void processCeUpdate() {
  if (wantCheck) {
    wantCheck = false;
    lastError = "";
    if (!fetchReleases()) {
      if (!lastError.length()) lastError = "No answer from GitHub";
      state = CEU_CHECK_FAILED;
    } else {
      refreshState();
    }
    addLogMessage("[Update] This build " + String(ceVersion()) + ", channel " +
                  (ceUpdateChannel() == CE_CH_BETA ? "beta" : "stable") + ", newest " +
                  (latestTag.length() ? latestTag : String("?")) + ", " + String(releaseCount) + " versions" +
                  (state == CEU_AVAILABLE ? " (update available)" : ""));
  }
  if (wantInstall) {
    wantInstall = false;
    // HTTPS needs internal (DMA-capable) RAM for the AES engine. With DMR, Wi-Fi and every task
    // running, an hours-old hotspot has ~10 KB left in small pieces and the download fails with
    // HTTP -5 ("esp-aes: Failed to allocate memory"). So the install never runs here: it is
    // marked in NVS and done right after the next boot, before DMR, modem and web start
    // (ceUpdateBootInstall in setup()), when that memory is still free.
    // "|bm" / "|ce" after the tag: the edition to download, when it is not this build's
    String pending = installTag;
    if (ceUpdateSwitching()) pending += edition == CE_ED_BM ? "|bm" : "|ce";
    if (!fsWrite(F_PENDING, pending)) {
      lastError = "Could not save the request (internal storage)";
      state = CEU_INSTALL_FAILED;
      addLogMessage("[Update] " + lastError);
      return;
    }
    addLogMessage("[Update] Installing " + (installTag.length() ? installTag : String("the newest release")) +
                  (ceUpdateSwitching() ? (edition == CE_ED_BM ? " (BrandMeister Edition)" : " (Community Edition)") : "") +
                  ": restarting to download it with free memory");
    state = CEU_RESTARTING;
    rebootPending = true;
    delay(1500);
    ESP.restart();
  }
}

bool ceUpdateBootInstall() {
  String tag;
  if (!fsRead(F_PENDING, tag)) return false;
  LittleFS.remove(F_PENDING);            // cleared first: a failure never loops through restarts
  int bar = tag.indexOf('|');
  if (bar >= 0) {
#if CE_EDITION_SWITCH
    edition = tag.substring(bar + 1) == "bm" ? CE_ED_BM : CE_ED_COMMUNITY;
#endif
    tag = tag.substring(0, bar);
  }
  {                                      // the NVS keys of the first version of this, if left over
    Preferences p;
    p.begin("ceupd", false);
    p.clear();
    p.end();
  }
  state = CEU_DOWNLOADING;
  addLogMessage("[Update] Boot install of " + (tag.length() ? tag : String("the latest release")) +
                ", internal RAM free " + String(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)) +
                ", largest block " + String(heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL)));
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 45000) delay(200);
  if (WiFi.status() != WL_CONNECTED) {
    lastError = "No Wi-Fi to download the update";
    state = CEU_INSTALL_FAILED;
    addLogMessage("[Update] " + lastError + ", starting normally");
    return false;
  }
  delay(500);                            // DHCP and DNS settle
  if (!tag.length()) {
    // Asked from "could not check" (the check itself ran out of memory): check now, with free RAM,
    // and only download when the channel really has something newer
    if (!fetchReleases()) {
      state = CEU_INSTALL_FAILED;
      addLogMessage("[Update] Boot check failed: " + lastError + ", starting normally");
      return false;
    }
    refreshState();
    if (state != CEU_AVAILABLE) {
      addLogMessage("[Update] " + String(ceVersion()) + " is already the newest of the channel, nothing to install");
      return false;
    }
    tag = latestTag;
    state = CEU_DOWNLOADING;
  }
  // An explicit version (newer, older or the other channel) is installed as asked: that is rollback
  installTag = tag;
  addLogMessage("[Update] Downloading " + tag + " " + assetName() +
                (!ceUpdateSwitching() && ceTagCompare(tag.c_str(), ceVersion()) < 0 ? " (older: rollback)" : ""));
  String err = otaDownloadToSlot(tagUrl(tag));
  if (err.length()) {
    lastError = err;
    state = CEU_INSTALL_FAILED;
    addLogMessage("[Update] Boot install failed: " + err + ", starting normally");
    return false;
  }
  state = CEU_RESTARTING;
  rebootPending = true;
  delay(1500);
  ESP.restart();
  return true;
}
