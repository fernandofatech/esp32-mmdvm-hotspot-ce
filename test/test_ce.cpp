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
  CHECK(batteryPercentCurve(4.15f, 0) == 100);                // default curve
  CHECK(batteryPercentCurve(4.02f, 0) == 86);                 // the reported "full but 86 %"
  CHECK(batteryPercentCurve(4.02f, 4.02f) == 100);            // learned: that unit's full is 100 %
  CHECK(batteryPercentCurve(3.30f, 4.02f) == 0);              // empty stays empty
  CHECK(batteryPercentCurve(3.80f, 4.02f) > batteryPercentCurve(3.80f, 0));
  CHECK(batteryPercentCurve(4.02f, 3.50f) == 86);             // implausible learned value is ignored
}

int main() {
  testVersions();
  testBattery();
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
