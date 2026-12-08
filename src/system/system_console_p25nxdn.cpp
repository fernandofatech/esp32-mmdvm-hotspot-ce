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
 * system_console_p25nxdn.cpp - the "p25" and "nxdn" console commands (dispatched from
 * system_console.cpp):
 *
 *   p25|nxdn                     talkgroup, link state, counters, last callers
 *   p25|nxdn link <tg> [host[:port]]   link a talkgroup (from the list, or a host typed by hand)
 *   p25|nxdn unlink              unlink and forget it
 *   p25|nxdn find <text>         search the list (number or host)
 *   p25|nxdn fav [<tg>]          list favourites or toggle one
 *   p25 nac <hex> / nxdn ran <n> access code of the radio
 *   p25|nxdn follow on|off       follow the talkgroup of the radio
 */
#include <Arduino.h>
#include <time.h>
#include "src/system/system_p25nxdndir.h"
#include "src/system/system_logger.h"
#include "src/mmdvm/mmdvm_mode.h"
#include "src/mmdvm/mmdvm_p25.h"
#include "src/mmdvm/mmdvm_nxdn.h"

static void printRefl(TgReflLink &l, const TgReflector &r) {
  Serial.printf("  TG %-6lu %s:%u%s\n", (unsigned long)r.id, r.host, r.port, l.isFavorite(r.id) ? "  *" : "");
}

void cmdP25Nxdn(bool p25, int argc, char *argv[]) {
  TgReflLink &l = p25 ? p25Link : nxdnLink;
  RefDirKind k = p25 ? RFD_P25 : RFD_NXDN;
  const char *name = p25 ? "p25" : "nxdn";
  uint8_t mode = p25 ? MMDVM_MODE_P25 : MMDVM_MODE_NXDN;
  String sub = argc > 1 ? String(argv[1]) : String("");
  sub.toLowerCase();

  if (sub == "link" && argc > 2) {
    long tg = atol(argv[2]);
    if (tg < 1 || tg > 65535) { Serial.printf("%s link <talkgroup 1-65535> [host[:port]]\n", name); return; }
    if (argc > 3) {
      String h = argv[3];
      long port = p25 ? 41000 : 41400;
      int colon = h.lastIndexOf(':');
      if (colon > 0) { port = h.substring(colon + 1).toInt(); h = h.substring(0, colon); }
      if (h.length() < 3 || h.length() > 47 || port < 1 || port > 65535) { Serial.println(F("host or port not valid")); return; }
      l.requestLink(tg, h.c_str(), (uint16_t)port);
      Serial.printf("linking to TG %ld (%s:%ld)\n", tg, h.c_str(), port);
      return;
    }
    const TgReflector *r = refDirFind(k, tg);
    if (r) { l.requestLink(r->id, r->host, r->port); Serial.printf("linking to TG %ld\n", tg); return; }
    refDirRequest(k);
    if (refDirState(k) == RFD_READY) Serial.printf("TG %ld is not in the list (%s link %ld <host[:port]>)\n", tg, name, tg);
    else Serial.println(F("reflector list not loaded yet, try again in a moment"));
    return;
  }
  if (sub == "unlink") { l.requestUnlink(); Serial.println(F("unlink requested")); return; }
  if (sub == "find") {
    refDirRequest(k);
    if (refDirState(k) != RFD_READY) { Serial.println(F("reflector list not loaded yet, try again in a moment")); return; }
    String t = argc > 2 ? String(argv[2]) : String("");
    const TgReflector *res[30];
    int n = refDirSearch(k, t.c_str(), res, 30);
    for (int i = 0; i < n; i++) printRefl(l, *res[i]);
    Serial.printf("%d found%s\n", n, n == 30 ? " (first 30)" : "");
    return;
  }
  if (sub == "fav") {
    if (argc > 2) {
      long tg = atol(argv[2]);
      if (tg < 1 || tg > 65535) { Serial.printf("%s fav <talkgroup>\n", name); return; }
      Serial.println(l.toggleFavorite(tg) ? F("added") : F("removed"));
    }
    for (int i = 0; i < l.favCount; i++) {
      const TgReflector *r = refDirFind(k, l.favs[i]);
      if (r) printRefl(l, *r);
      else Serial.printf("  TG %lu\n", (unsigned long)l.favs[i]);
    }
    return;
  }
  if ((p25 && sub == "nac") || (!p25 && sub == "ran")) {
    if (argc > 2) {
      char *end = nullptr;
      long v = strtol(argv[2], &end, p25 ? 16 : 10);
      if (*end || v < 0 || v > (p25 ? 0xFFF : 63)) { Serial.println(p25 ? F("p25 nac <000-FFF>") : F("nxdn ran <0-63>")); return; }
      l.s.code = (uint16_t)v;
      l.save();
      if (mmdvmActiveMode == mode) mmdvmReapplyConfig();
    }
    if (p25) Serial.printf("NAC %03X\n", l.s.code & 0xFFF);
    else Serial.printf("RAN %u\n", l.s.code);
    return;
  }
  if (sub == "follow" && argc > 2) {
    String v = argv[2];
    v.toLowerCase();
    l.s.followRf = v == "on" || v == "1";
    l.save();
    Serial.printf("follow the radio talkgroup: %s\n", l.s.followRf ? "on" : "off");
    return;
  }
  if (sub.length() && sub != "status") {
    Serial.printf("%s [status|link <tg> [host[:port]]|unlink|find <text>|fav [<tg>]|%s|follow on|off]\n", name,
                  p25 ? "nac <hex>" : "ran <n>");
    return;
  }
  char code[16];
  if (p25) snprintf(code, sizeof(code), "NAC %03X", l.s.code & 0xFFF);
  else snprintf(code, sizeof(code), "RAN %u", l.s.code);
  Serial.printf("active mode %s; talkgroup %s (%s:%u), %s, gateway %s; %s\n", mmdvmModeName(mmdvmActiveMode),
                l.s.reflId ? String(l.s.reflId).c_str() : "none", l.s.reflHost, l.s.reflPort, tgLinkStateName(l.state()),
                l.gatewayCall()[0] ? l.gatewayCall() : "-", code);
  const TgStats &s = l.stats;
  Serial.printf("packets in %lu out %lu, voice in %lu out %lu, polls %lu/%lu answered, reconnects %lu, other %s %lu, FEC %lu, lost %lu\n",
                (unsigned long)s.pktIn, (unsigned long)s.pktOut, (unsigned long)s.dataIn, (unsigned long)s.dataOut,
                (unsigned long)s.pollReplies, (unsigned long)s.polls, (unsigned long)s.reconnects, p25 ? "NAC" : "RAN",
                (unsigned long)s.badCode, (unsigned long)s.fecErrors, (unsigned long)s.lost);
  Serial.printf("longest pause: loop %lu ms, between data packets %lu ms (under 10 s)\n", (unsigned long)s.loopGapMax, (unsigned long)s.pktGapMax);
  Serial.printf("calls: %lu from the radio, %lu from the reflector; hang %u s, TX level %s, auto link %s, follow radio %s\n",
                (unsigned long)s.rfCalls, (unsigned long)s.netCalls, l.s.hang,
                l.s.txLevel ? String(l.s.txLevel).c_str() : "global", l.s.autoLink ? "on" : "off", l.s.followRf ? "on" : "off");
  TgCaller c[TG_CALLER_SLOTS];
  int n = l.lastCallers(c, TG_CALLER_SLOTS);
  time_t now = time(nullptr);
  for (int i = 0; i < n; i++) {
    String call = p25 ? p25CallName(c[i].id) : nxdnCallName(c[i].id);
    Serial.printf("  %-8lu %-10s %s TG %-5lu %lu s ago, %u s\n", (unsigned long)c[i].id, call.c_str(), c[i].rf ? "RF " : "NET",
                  (unsigned long)c[i].dst, (unsigned long)(now > (time_t)c[i].epoch ? now - c[i].epoch : 0), c[i].secs);
  }
}
