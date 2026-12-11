#include <cstring>
// Host tests for the Community Edition helpers (version compare, battery estimate): make -C test
#include <cstdio>
#include "src/system/ce_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static void testVersions() {
  CHECK(ceTagNewer("v2026.12.07", "v2026.12.06.2"));
  CHECK(ceTagNewer("v2026.12.06.2", "v2026.12.06"));
  CHECK(!ceTagNewer("v2026.12.06", "v2026.12.06.2"));
  CHECK(!ceTagNewer("v2026.12.06.2", "v2026.12.06.2"));      // same: up to date
  CHECK(ceTagNewer("v2027.01.03", "v2026.12.31"));
  CHECK(ceTagNewer("v2026.12.10", "v2026.12.09"));
  CHECK(ceTagNewer("v2026.12.06.2", "dev"));                  // local build: any release
  CHECK(!ceTagNewer("", "dev"));                              // nothing known
  CHECK(!ceTagNewer(nullptr, "v2026.12.06"));
  CHECK(!ceTagNewer("v2026.12.06.2", "v2026.12.06.2-3-gabc123"));  // main after its tag
  // channels: beta tags
  CHECK(ceTagNewer("v2026.12.09.1-beta", "v2026.12.08.2"));           // newer beta than the stable
  CHECK(ceTagNewer("v2026.12.09.1", "v2026.12.09.1-beta"));           // same number: stable is newer
  CHECK(!ceTagNewer("v2026.12.09.1-beta", "v2026.12.09.1"));
  CHECK(ceTagNewer("v2026.12.09.1-beta.2", "v2026.12.09.1-beta"));
  CHECK(!ceTagNewer("v2026.12.09.1-beta", "v2026.12.09.1-beta-2-gabc"));   // main after a beta tag
  CHECK(ceTagNewer("v2026.12.10", "v2026.12.09.1-beta.3"));
  CHECK(ceTagIsBeta("v2026.12.09.1-beta"));
  CHECK(!ceTagIsBeta("v2026.12.09.1"));
  CHECK(!ceTagIsBeta("v2026.12.09.1-3-gabc"));
  CHECK(ceTagCompare("v2026.12.08.1", "v2026.12.08.2") < 0);
  CHECK(ceTagCompare("v2026.12.08", "v2026.12.08.1") < 0);
  CHECK(ceTagCompare("dev", "v2026.12.08") < 0);
  CHECK(!ceTagNewer("dev", "v2026.12.08"));
  CHECK(ceTagNewer("v2026.12.07", "v2026.12.06.2-3-gabc123"));
  CHECK(!ceTagNewer("2026.12.07", "v2026.12.06"));            // not a release tag
}

static void testBattery() {
  CHECK(batteryEstimateMin(95, 100, 5) == -1);                // too early
  CHECK(batteryEstimateMin(99, 100, 30) == -1);               // too little used
  CHECK(batteryEstimateMin(90, 100, 30) == 270);              // 10 % in 30 min: 90 % lasts 270 min
  CHECK(batteryEstimateMin(50, 60, 60) == 300);
  CHECK(batteryEstimateMin(0, 40, 60) == 0);                  // empty
  CHECK(batteryPercentCurve(4.15f) == 100);
  CHECK(batteryPercentCurve(4.02f) == 86);                    // the reported "full but 86 %"
  CHECK(batteryPercentCurve(3.30f) == 0);
  float f = batCalFromFull(4.02f);                            // full cell read as 4.02 V
  CHECK(f > 1.03f && f < 1.033f);
  CHECK(batteryPercentCurve(4.02f * f) == 100);               // calibrated: full is 100 %
  CHECK(batCalFromFull(3.80f) == 0);                          // not full: refused
  CHECK(batCalFromFull(4.40f) == 0);                          // USB still in: refused
  CHECK(batCalFromMeter(4.10f, 4.00f) > 1.02f);
  CHECK(batCalFromMeter(4.10f, 3.00f) == 0);                  // 37 % apart: refused
  float out = 0;
  CHECK(batCalMerge(1.0f, BATCAL_SRC_NONE, 1.03f, BATCAL_SRC_AUTO, out) && out == 1.03f);
  CHECK(batCalMerge(1.02f, BATCAL_SRC_AUTO, 1.04f, BATCAL_SRC_AUTO, out) && out > 1.029f && out < 1.031f);
  CHECK(!batCalMerge(1.01f, BATCAL_SRC_METER, 1.04f, BATCAL_SRC_AUTO, out));   // meter is kept
  CHECK(batCalMerge(1.01f, BATCAL_SRC_METER, 1.04f, BATCAL_SRC_FULL, out) && out == 1.04f);  // the user asked
  CHECK(!batCalMerge(1.0f, BATCAL_SRC_NONE, 0, BATCAL_SRC_FULL, out));
  unsigned n = 0;
  for (int i = 0; i < 9; i++) CHECK(!batteryLowCount(n, true, false, 3.20f));
  CHECK(batteryLowCount(n, true, false, 3.20f));               // 10th low reading in a row
  n = 0;
  for (int i = 0; i < 9; i++) batteryLowCount(n, true, false, 3.20f);
  CHECK(!batteryLowCount(n, true, false, 3.35f) && n == 0);    // one good reading resets
  for (int i = 0; i < 20; i++) CHECK(!batteryLowCount(n, true, true, 3.0f));    // on USB: never
  for (int i = 0; i < 20; i++) CHECK(!batteryLowCount(n, false, false, 0.1f));  // no cell: never
  CHECK(strcmp(resetReasonName(9), "brownout") == 0);
  CHECK(strcmp(resetReasonName(1), "power-on") == 0);
  CHECK(strcmp(resetReasonName(99), "unknown") == 0);
}

static void testFirmwareId() {
  char b[41];
  ceFirmwareId("v2026.12.11.13", false, "Dec 11 2026", b, sizeof(b)); CHECK(strcmp(b, "20261211_ESP32_CE_13") == 0);
  ceFirmwareId("v2026.12.11.13", true, "Dec 11 2026", b, sizeof(b));  CHECK(strcmp(b, "20261211_ESP32_CE_BM_13") == 0);
  ceFirmwareId("v2026.12.07", false, "Dec 11 2026", b, sizeof(b));    CHECK(strcmp(b, "20261207_ESP32_CE") == 0);
  ceFirmwareId("v2026.12.12.1-beta.2", false, "Dec 11 2026", b, sizeof(b)); CHECK(strcmp(b, "20261212_ESP32_CE_1_BETA") == 0);
  ceFirmwareId("dev", false, "Dec  3 2026", b, sizeof(b)); CHECK(strcmp(b, "20261203_ESP32_CE_DEV") == 0);
  char s[10]; ceFirmwareId("v2026.12.11.13", true, "Dec 11 2026", s, sizeof(s)); CHECK(strlen(s) == 9);
}

int main() {
  testFirmwareId();
  testVersions();
  testBattery();
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
