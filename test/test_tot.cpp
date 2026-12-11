// Host tests for the transmit time limit (src/mmdvm/rf_tot.h): make -C test
#include <cstdio>
#include "src/mmdvm/rf_tot.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static void testLimit() {
  RfTot t = {};
  rfTotStart(t, 1000);
  CHECK(rfTotCheck(t, 1000, 180) == RF_TOT_OK);
  CHECK(rfTotCheck(t, 180999, 180) == RF_TOT_OK);          // 179.999 s
  CHECK(rfTotCheck(t, 181000, 180) == RF_TOT_EXPIRED);     // exactly 180 s: once
  CHECK(rfTotCheck(t, 181060, 180) == RF_TOT_BLOCKED);     // the rest of the transmission
  CHECK(rfTotCheck(t, 900000, 180) == RF_TOT_BLOCKED);
  rfTotStop(t);                                            // the radio unkeyed
  CHECK(rfTotCheck(t, 900100, 180) == RF_TOT_OK);          // next call: starts again
  CHECK(rfTotCheck(t, 900100 + 179999, 180) == RF_TOT_OK);
  CHECK(rfTotCheck(t, 900100 + 180000, 180) == RF_TOT_EXPIRED);
}

static void testOff() {
  RfTot t = {};
  rfTotStart(t, 0);
  CHECK(rfTotCheck(t, 3600000, 0) == RF_TOT_OK);            // 0 = no limit
  CHECK(rfTotCheck(t, 0xFFFFFFF0u, 0) == RF_TOT_OK);
}

static void testAutoStartAndWrap() {
  RfTot t = {};
  CHECK(rfTotCheck(t, 5000, 3) == RF_TOT_OK);              // first check starts the timer
  CHECK(rfTotCheck(t, 7999, 3) == RF_TOT_OK);
  CHECK(rfTotCheck(t, 8000, 3) == RF_TOT_EXPIRED);
  RfTot w = {};
  rfTotStart(w, 0xFFFFF000u);                              // millis() wraps during the call
  CHECK(rfTotCheck(w, 0x00000100u, 10) == RF_TOT_OK);
  CHECK(rfTotCheck(w, 0xFFFFF000u + 10000u, 10) == RF_TOT_EXPIRED);
  rfTotStart(w, 50);                                       // a new header restarts it
  CHECK(rfTotCheck(w, 60, 10) == RF_TOT_OK);
}

int main() {
  testLimit();
  testOff();
  testAutoStartAndWrap();
  printf("%d checks, %d failed\n", checks, failures);
  return failures ? 1 : 0;
}
