// Host tests for the BrandMeister live talkgroups page (parser, table, sort, filter): make -C test
// The frames have the shape captured from wss://api.brandmeister.network/lh/ on 07-Dec-2026, with
// sample callsigns and IDs.
#include <cstdio>
#include <cstring>
#include <string>
#include "src/system/hose_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

// One feed frame like the real ones (payload = the session object escaped as a string)
static std::string frame(uint32_t tg, uint32_t src, const char *call, const char *tgName, const char *event,
                         bool group = true) {
  char b[1400];
  snprintf(b, sizeof(b),
    "42[\"mqtt\",{\"topic\":\"LH\",\"payload\":\"{\\\"LinkName\\\":\\\"MMDVM Host\\\",\\\"SessionID\\\":"
    "\\\"d951ff40-f453-4a64-9b15-00534dd8c774\\\",\\\"LinkType\\\":1,\\\"ContextID\\\":%u,\\\"SessionType\\\":7,"
    "\\\"Slot\\\":2,\\\"SourceID\\\":%u,\\\"DestinationID\\\":%u,\\\"Route\\\":\\\"M49\\\",\\\"LinkCall\\\":"
    "\\\"%s\\\",\\\"SourceCall\\\":\\\"%s\\\",\\\"SourceName\\\":\\\"John\\\",\\\"DestinationCall\\\":\\\"\\\","
    "\\\"DestinationName\\\":\\\"%s\\\",\\\"State\\\":null,\\\"Start\\\":1796688863,\\\"Stop\\\":0,\\\"RSSI\\\":0,"
    "\\\"BER\\\":0,\\\"ReflectorID\\\":0,\\\"LinkTypeName\\\":\\\"Repeater\\\",\\\"CallTypes\\\":[%s\\\"Voice\\\","
    "\\\"Call\\\"],\\\"LossCount\\\":0,\\\"TotalCount\\\":0,\\\"Master\\\":\\\"7241\\\",\\\"TalkerAlias\\\":"
    "\\\"%s DMR ID: %u\\\",\\\"FlagSet\\\":0,\\\"Event\\\":\\\"%s\\\"}\"}]",
    src, src, tg, call, call, tgName, group ? "\\\"Group\\\"," : "", call, src, event);
  return b;
}

static bool parse(const std::string &f, HoseEvent &e) {
  char buf[1600];
  memcpy(buf, f.data(), f.size());
  buf[f.size()] = 0;
  return hoseParseFrame(buf, f.size(), e);
}

static void testParser() {
  HoseEvent e;
  CHECK(parse(frame(91, 3100001, "K1ABC", "World-wide", "Session-Start"), e));
  CHECK(e.tg == 91 && e.srcId == 3100001 && e.group && e.type == HOSE_EV_START);
  CHECK(strcmp(e.call, "K1ABC") == 0 && strcmp(e.tgName, "World-wide") == 0);

  CHECK(parse(frame(724, 7240001, "N0CALL", "Brasil", "Session-Update"), e) && e.type == HOSE_EV_UPDATE);
  CHECK(parse(frame(72411, 7240002, "", "", "Session-Stop"), e) && e.type == HOSE_EV_STOP && e.call[0] == 0);

  // Private call (no "Group"): parsed, but not a group call
  CHECK(parse(frame(3100002, 3100001, "K1ABC", "", "Session-Start", false), e) && !e.group);

  // Escaped name: é becomes UTF-8, an escaped quote stays a character of the name
  std::string f = frame(2081, 2080001, "F1ABC", "Fran\\\\u00e7ais \\\\\\\"FR\\\\\\\"", "Session-Start");
  CHECK(parse(f, e));
  CHECK(strcmp(e.tgName, "Fran\xC3\xA7" "ais \"FR\"") == 0);

  // Long callsign / name: cut to the field size, never half a UTF-8 character
  CHECK(parse(frame(222, 2220001, "IK0ABCDEFGHIJ", "Italia \\\\u00e8 \\\\u00e8 \\\\u00e8 \\\\u00e8 \\\\u00e8", "Session-Start"), e));
  CHECK(strlen(e.call) == sizeof(e.call) - 1);
  CHECK(strlen(e.tgName) < sizeof(e.tgName));
  CHECK(((unsigned char)e.tgName[strlen(e.tgName) - 1] & 0xC0) != 0xC0);   // does not end on a lead byte

  // Not session events
  char ping[] = "2";
  CHECK(!hoseParseFrame(ping, 1, e));
  char open[] = "0{\"sid\":\"abc\",\"upgrades\":[],\"pingInterval\":25000,\"pingTimeout\":20000}";
  CHECK(!hoseParseFrame(open, strlen(open), e));
  char other[] = "42[\"mqtt\",{\"topic\":\"Other\",\"payload\":\"{}\"}]";
  CHECK(!hoseParseFrame(other, strlen(other), e));
  char cut[] = "42[\"mqtt\",{\"topic\":\"LH\",\"payload\":\"{\\\"DestinationID\\\":91";   // truncated frame
  CHECK(!hoseParseFrame(cut, strlen(cut), e));
  // The payload as a plain object (if the feed ever stops writing it as a string)
  char obj[] = "42[\"mqtt\",{\"topic\":\"LH\",\"payload\":{\"SourceID\":3100001,\"DestinationID\":3100,"
               "\"SourceCall\":\"K1ABC\",\"CallTypes\":[\"Group\",\"Voice\"],\"Event\":\"Session-Start\"}}]";
  CHECK(hoseParseFrame(obj, strlen(obj), e) && e.tg == 3100 && e.group && strcmp(e.call, "K1ABC") == 0);
}

static HoseEvent ev(uint32_t tg, uint32_t src, const char *call, uint8_t type) {
  HoseEvent e;
  memset(&e, 0, sizeof(e));
  e.tg = tg; e.srcId = src; e.type = type; e.group = true;
  strcpy(e.call, call);
  return e;
}

static bool brazil(uint32_t tg, void *) { return hoseTgStartsWith(tg, 724); }

static void testTable() {
  static HoseTable t;
  memset(&t, 0, sizeof(t));
  uint32_t now = 1000000;
  CHECK(hoseApply(t, ev(91, 3100001, "K1ABC", HOSE_EV_START), now));
  CHECK(hoseApply(t, ev(724, 7240001, "N0CALL", HOSE_EV_START), now + 1000));
  CHECK(hoseApply(t, ev(3100, 3100002, "W1AW", HOSE_EV_START), now + 2000));
  CHECK(hoseApply(t, ev(3100, 3100002, "W1AW", HOSE_EV_STOP), now + 5000));
  CHECK(t.count == 3);
  CHECK(!hoseApply(t, ev(3100003, 3100003, "K1ABC", HOSE_EV_START), now));   // own ID
  HoseEvent priv = ev(3100009, 3100001, "K1ABC", HOSE_EV_START);
  priv.group = false;
  CHECK(!hoseApply(t, priv, now));                                            // private call

  int idx[8];
  int n = hoseView(t, idx, 8, now + 6000);
  CHECK(n == 3);
  // live first, newest call on top (724 started after 91), then the ended 3100
  CHECK(t.rows[idx[0]].tg == 724 && t.rows[idx[1]].tg == 91 && t.rows[idx[2]].tg == 3100);
  CHECK(hoseAgeSeconds(t.rows[idx[0]], now + 6000) == 5);   // talking for 5 s
  CHECK(hoseAgeSeconds(t.rows[idx[2]], now + 6000) == 1);   // ended 1 s ago

  // Update of the same talker keeps the start; another talker restarts it
  hoseApply(t, ev(91, 3100001, "K1ABC", HOSE_EV_UPDATE), now + 7000);
  CHECK(hoseAgeSeconds(t.rows[0], now + 7000) == 7);
  hoseApply(t, ev(91, 3100004, "N0CALL", HOSE_EV_START), now + 8000);
  CHECK(hoseAgeSeconds(t.rows[0], now + 9000) == 1 && strcmp(t.rows[0].call, "N0CALL") == 0);
  // The stop of the earlier talker does not end the call on now
  hoseApply(t, ev(91, 3100001, "K1ABC", HOSE_EV_STOP), now + 9000);
  CHECK(t.rows[0].active && strcmp(t.rows[0].call, "N0CALL") == 0);

  // A missed stop: not live any more after the timeout
  CHECK(hoseLive(t.rows[0], now + 9000));
  CHECK(!hoseLive(t.rows[0], now + 9000 + HOSE_ACTIVE_TIMEOUT_MS));

  // A talkgroup only seen ending is listed with its last talker
  hoseApply(t, ev(72411, 7240002, "N0CALL", HOSE_EV_STOP), now + 10000);
  n = hoseView(t, idx, 8, now + 10000, brazil, nullptr);
  CHECK(n == 2 && t.rows[idx[0]].tg == 724 && t.rows[idx[1]].tg == 72411);
  CHECK(strcmp(t.rows[idx[1]].call, "N0CALL") == 0 && !t.rows[idx[1]].active);

  // Only the first rows
  n = hoseView(t, idx, 2, now + 10000);
  CHECK(n == 2 && t.rows[idx[0]].tg == 91 && t.rows[idx[1]].tg == 724);
}

static void testFilterAndEviction() {
  CHECK(hoseTgStartsWith(724, 724) && hoseTgStartsWith(7240, 724) && hoseTgStartsWith(72411, 724));
  CHECK(hoseTgStartsWith(7243456, 724));
  CHECK(!hoseTgStartsWith(72, 724) && !hoseTgStartsWith(91, 724) && !hoseTgStartsWith(7340, 724));
  CHECK(!hoseTgStartsWith(724, 0));

  // A full table: a busy world never pushes out the country being watched
  static HoseTable t;
  memset(&t, 0, sizeof(t));
  uint32_t now = 5000000;
  hoseApply(t, ev(7240, 7240001, "N0CALL", HOSE_EV_STOP), now, brazil, nullptr);
  for (int i = 0; i < HOSE_TABLE_SIZE * 3; i++)
    hoseApply(t, ev(31000 + i, 3100100 + i, "K1ABC", HOSE_EV_START), now + 100 + i, brazil, nullptr);
  CHECK(t.count == HOSE_TABLE_SIZE);
  int idx[8];
  CHECK(hoseView(t, idx, 8, now + 1000, brazil, nullptr) == 1 && t.rows[idx[0]].tg == 7240);
  // Shown talkgroups fill the table: they replace the oldest idle one, hidden ones are dropped
  for (int i = 0; i < HOSE_TABLE_SIZE; i++)
    hoseApply(t, ev(72400 + i, 7240100 + i, "N0CALL", HOSE_EV_STOP), now + 2000 + i, brazil, nullptr);
  CHECK(!hoseApply(t, ev(91, 3100001, "K1ABC", HOSE_EV_START), now + 3000, brazil, nullptr));
  CHECK(hoseApply(t, ev(724, 7240001, "N0CALL", HOSE_EV_START), now + 3000, brazil, nullptr));
  int n = hoseView(t, idx, 8, now + 3000, brazil, nullptr);
  CHECK(n == 8 && t.rows[idx[0]].tg == 724 && t.rows[idx[0]].active);
  bool oldest = false;
  for (int i = 0; i < t.count; i++) if (t.rows[i].tg == 7240) oldest = true;
  CHECK(!oldest);                                     // the oldest idle country row made room
}

int main() {
  testParser();
  testTable();
  testFilterAndEviction();
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
