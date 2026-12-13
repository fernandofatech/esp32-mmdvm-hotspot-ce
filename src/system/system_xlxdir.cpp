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
 * system_xlxdir.cpp - XLX reflector list for DMR (see system_xlxdir.h)
 */
#include "src/system/system_activity.h"
#include "src/system/system_xlxdir.h"
#include "src/system/system_logger.h"
#include "src/system/system_eth.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <LittleFS.h>
#include <time.h>

extern uint16_t dmrApiTimeout;

// Addresses: Pi-Star's copy of the registry (HTTPS, behind a CDN), then the registry itself. Names and
// countries: the registry's reflector list (XML, about 370 KB, read as it streams in). The registry only
// answers over plain HTTP (its certificate is for another name).
static const char *XLXDIR_HOSTS[] = {"https://www.pistar.uk/downloads/XLXHosts.txt",
                                     "http://xlxapi.rlx.lu/api.php?do=GetXLXDMRMaster"};
static const char *XLXDIR_INFO = "http://xlxapi.rlx.lu/api.php?do=GetReflectorList";
static const char *XLXDIR_CACHE = "/xlx_hosts.bin";
static const uint32_t XLXDIR_MAGIC = 0x52484C58;            // "XLHR"
static const uint32_t XLXDIR_FORMAT = 1;
static const uint32_t XLXDIR_MAX_AGE_S = 7UL * 24 * 3600;

static volatile XlxDirState state = XLD_EMPTY;
static volatile bool wantLoad = false;
static bool cacheTried = false;
static int lastHttp = 0;
static XlxDirData *current = nullptr, *previous = nullptr;

static void *psAlloc(size_t n) {
  void *p = ps_malloc(n);
  return p ? p : malloc(n);                        // boards without PSRAM
}

static int maxEntries() { return psramFound() ? 1500 : 300; }   // 48 bytes each

static bool networkUp() { return WiFi.status() == WL_CONNECTED || ethConnected; }

void xlxDirRequest() {
  if (state == XLD_LOADING) return;
  if (state == XLD_READY && current && current->savedEpoch) {
    time_t now = time(nullptr);
    if (now < 1700000000 || (uint32_t)now - current->savedEpoch < XLXDIR_MAX_AGE_S) return;
  } else if (state == XLD_READY) {
    return;
  }
  state = XLD_LOADING;
  wantLoad = true;
}

XlxDirState xlxDirState() { return state; }
int xlxDirHttpCode() { return lastHttp; }
const XlxDirData *xlxDirData() { return current; }

int xlxDirIndex(const char *num) {
  const XlxDirData *d = current;
  char n[4];
  if (!d || !xlxNormaliseNumber(num, n)) return -1;
  return xlxFindIndex(d->entries, d->count, n);
}

const XlxReflector *xlxDirFind(const char *num) {
  const XlxDirData *d = current;
  int i = xlxDirIndex(num);
  return (d && i >= 0) ? &d->entries[i] : nullptr;
}

// ---- building the list ---------------------------------------------------------------------------
static XlxDirData *finish(XlxReflector *e, int count, uint32_t epoch) {
  XlxDirData *d = (XlxDirData *)psAlloc(sizeof(XlxDirData));
  if (!d) { free(e); return nullptr; }
  d->savedEpoch = epoch;
  d->count = xlxSortUnique(e, count);
  d->entries = e;
  return d;
}

static void install(XlxDirData *d) {
  if (previous) { free(previous->entries); free(previous); }
  previous = current;                              // a screen may still be drawing from it
  current = d;
  state = XLD_READY;
}

static XlxDirData *loadCache() {
  File f = LittleFS.open(XLXDIR_CACHE, "r");
  if (!f) return nullptr;
  uint32_t hdr[4];
  XlxDirData *d = nullptr;
  if (f.read((uint8_t *)hdr, sizeof(hdr)) == sizeof(hdr) && hdr[0] == XLXDIR_MAGIC && hdr[1] == XLXDIR_FORMAT &&
      hdr[3] > 0 && (int)hdr[3] <= maxEntries()) {
    XlxReflector *e = (XlxReflector *)psAlloc(hdr[3] * sizeof(XlxReflector));
    if (e && f.read((uint8_t *)e, hdr[3] * sizeof(XlxReflector)) == hdr[3] * sizeof(XlxReflector))
      d = finish(e, hdr[3], hdr[2]);
    else free(e);
  }
  f.close();
  return d;
}

static void saveCache(const XlxDirData *d) {
  // Only with room to spare (boards with a 192 KB LittleFS keep it for profiles and history)
  size_t need = 16 + (size_t)d->count * sizeof(XlxReflector);
  LittleFS.remove(XLXDIR_CACHE);
  if (LittleFS.totalBytes() - LittleFS.usedBytes() < need + 32768) {
    addLogMessage("[XLX list] Not cached: little LittleFS space (downloaded again when needed)");
    return;
  }
  File f = LittleFS.open(XLXDIR_CACHE, "w");
  if (!f) return;
  uint32_t hdr[4] = {XLXDIR_MAGIC, XLXDIR_FORMAT, d->savedEpoch, (uint32_t)d->count};
  bool ok = f.write((const uint8_t *)hdr, sizeof(hdr)) == sizeof(hdr) &&
            f.write((const uint8_t *)d->entries, d->count * sizeof(XlxReflector)) == d->count * sizeof(XlxReflector);
  f.close();
  if (!ok) { LittleFS.remove(XLXDIR_CACHE); addLogMessage("[XLX list] LittleFS full: list not cached"); }
}

// Streams `url` line by line into onLine(line). Returns false on an HTTP failure.
template <typename F>
static bool streamLines(const char *url, F onLine) {
  bool tls = !strncmp(url, "https:", 6);
  WiFiClientSecure secure;
  WiFiClient plain;
  if (tls) secure.setInsecure();                   // public, read-only lists
  HTTPClient http;
  http.useHTTP10(true);                            // no chunked transfer: the stream is the file itself
  if (tls) http.begin(secure, url); else http.begin(plain, url);
  http.setUserAgent("esp32-mmdvm-hotspot-ce");
  http.setTimeout(max<uint16_t>(dmrApiTimeout, 8000));
  int code = http.GET();
  lastHttp = code;
  if (code != 200) {
    http.end();
    addLogMessage(String("[XLX list] Download failed (HTTP ") + code + ") " + url);
    return false;
  }
  WiFiClient *s = http.getStreamPtr();
  int total = http.getSize();
  char line[160];
  int len = 0, got = 0;
  unsigned long last = millis();
  while ((http.connected() || s->available()) && (total < 0 || got < total) && millis() - last < 8000) {
    int c = s->read();
    if (c < 0) { vTaskDelay(2 / portTICK_PERIOD_MS); continue; }
    got++;
    last = millis();
    if (c == '\n' || c == '\r') {
      line[len] = 0;
      if (len) onLine(line);
      len = 0;
    } else if (len < (int)sizeof(line) - 1) {
      line[len++] = (char)c;
    }
  }
  if (len) { line[len] = 0; onLine(line); }
  http.end();
  return true;
}

static XlxDirData *download() {
  lastHttp = 0;
  if (!networkUp()) return nullptr;
  int cap = maxEntries();
  XlxReflector *e = (XlxReflector *)psAlloc(cap * sizeof(XlxReflector));
  if (!e) { addLogMessage("[XLX list] Not enough memory"); return nullptr; }
  int count = 0;
  for (const char *url : XLXDIR_HOSTS) {           // the first one that answers
    count = 0;
    bool ok = streamLines(url, [&](const char *line) {
      if (count < cap && xlxParseHostLine(line, e[count])) count++;
    });
    if (ok && count) break;
  }
  bool haveHosts = count > 0;
  count = xlxSortUnique(e, count);
  int sorted = count, added = 0;
  XlxXmlState st;
  XlxReflector r;
  bool info = streamLines(XLXDIR_INFO, [&](const char *line) {
    if (xlxXmlFeed(st, line, r)) added += xlxMergeInfo(e, sorted, count, cap, r);
  });
  if (!count) {
    free(e);
    addLogMessage("[XLX list] No reflector list could be downloaded");
    return nullptr;
  }
  time_t now = time(nullptr);
  XlxDirData *d = finish(e, count, now > 1700000000 ? (uint32_t)now : 0);
  if (d) addLogMessage("[XLX list] " + String(d->count) + " XLX reflectors downloaded" +
                       (haveHosts ? String("") : String(" (registry only, no startup modules)")) +
                       (info ? String("") : String(" (no names: the registry did not answer)")));
  (void)added;
  return d;
}

// ---- web server task -----------------------------------------------------------------------------
void processXlxDirectory() {
  if (!wantLoad) return;
  wantLoad = false;
  if (!current && !cacheTried) {
    cacheTried = true;
    XlxDirData *d = loadCache();
    if (d) {
      install(d);
      addLogMessage("[XLX list] " + String(d->count) + " reflectors from the cache");
      time_t now = time(nullptr);
      if (!d->savedEpoch || now < 1700000000 || (uint32_t)now - d->savedEpoch < XLXDIR_MAX_AGE_S) return;
      addLogMessage("[XLX list] Cache is older than 7 days: downloading again");
    }
  }
  if (!netJobAllowed()) { wantLoad = true; return; }   // radio busy / low RAM: try again later
  XlxDirData *d = download();
  if (d) {
    saveCache(d);
    install(d);
  } else if (current) {
    state = XLD_READY;
  } else {
    state = XLD_FAILED;
  }
}
