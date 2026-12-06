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
  CHECK(ceTagNewer("v2026.12.07", "v2026.12.06.2-3-gabc123"));
  CHECK(!ceTagNewer("2026.12.07", "v2026.12.06"));            // not a release tag
}

static void testBattery() {
  CHECK(batteryEstimateMin(95, 100, 5) == -1);                // too early
  CHECK(batteryEstimateMin(99, 100, 30) == -1);               // too little used
  CHECK(batteryEstimateMin(90, 100, 30) == 270);              // 10 % in 30 min: 90 % lasts 270 min
  CHECK(batteryEstimateMin(50, 60, 60) == 300);
  CHECK(batteryEstimateMin(0, 40, 60) == 0);                  // empty
}

int main() {
  testVersions();
  testBattery();
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
