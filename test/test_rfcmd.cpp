// Host tests for remote commands from the radio and the calibration helpers: make -C test
#include <cstdio>
#include <cstring>
#include "src/system/rfcmd_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static void testMapping() {
  const uint32_t me = 7240001;
  CHECK(rfCmdFor(true, me, me, 999001, false) == RFCMD_RESTART);
  CHECK(rfCmdFor(true, me, me, 999002, false) == RFCMD_PROFILE);
  CHECK(rfCmdFor(true, me, me, 999003, false) == RFCMD_RECONNECT);
  CHECK(rfCmdFor(true, me, me, 999004, false) == RFCMD_CW_IP);
  CHECK(rfCmdFor(true, me, me, 999005, false) == RFCMD_SINGLE_TG);
  CHECK(rfCmdFor(true, me, me, 999000, false) == RFCMD_NONE);   // not in the table
  CHECK(rfCmdFor(true, me, me, 999006, false) == RFCMD_NONE);
  CHECK(rfCmdFor(true, me, me, 9990, false) == RFCMD_NONE);     // parrot stays a normal call
  CHECK(rfCmdFor(true, me, me, 4000, false) == RFCMD_NONE);     // unlink stays a normal call
  CHECK(rfCmdFor(true, me, me, 91, true) == RFCMD_NONE);
}

static void testOnlyMyId() {
  const uint32_t me = 7240001;
  CHECK(rfCmdFor(false, me, me, 999001, false) == RFCMD_NONE);      // option off (default)
  CHECK(rfCmdFor(true, 7240002, me, 999001, false) == RFCMD_NONE);  // another radio in range
  CHECK(rfCmdFor(true, 724000101, me, 999001, false) == RFCMD_NONE);// hotspot ID with ESSID is not the radio
  CHECK(rfCmdFor(true, me, me, 999001, true) == RFCMD_NONE);        // group call to the same number
  CHECK(rfCmdFor(true, 0, 0, 999001, false) == RFCMD_NONE);         // no ID configured
}

static void testCwIp() {
  char b[20];
  CHECK(rfCmdCwIpText("192.168.1.50", b, sizeof(b)) == 12 && strcmp(b, "192.168.1.50") == 0);
  CHECK(rfCmdCwIpText("10.0.0.1 ", b, sizeof(b)) == 8 && strcmp(b, "10.0.0.1") == 0);
  CHECK(rfCmdCwIpText("", b, sizeof(b)) == 0);
  char small[5];
  CHECK(rfCmdCwIpText("192.168.1.1", small, sizeof(small)) == 0 && small[0] == 0);
}

static void testCalib() {
  CHECK(calibStep(1) == 25);
  CHECK(calibStep(2) == 25);
  CHECK(calibStep(3) == 100);
  CHECK(calibClamp(150000) == 100000);
  CHECK(calibClamp(-150000) == -100000);
  CHECK(calibClamp(-175) == -175);
  CHECK(calibTxFollow(true, 0, 0, -150) == -150);       // same offset on TX
  CHECK(calibTxFollow(true, 50, 100, 25) == -25);       // moves by the same amount
  CHECK(calibTxFollow(false, 50, 100, 25) == 50);       // TX left alone
  CHECK(berLevel(-1) == -1);
  CHECK(berLevel(0.4f) == 0);
  CHECK(berLevel(1.0f) == 1);
  CHECK(berLevel(2.9f) == 1);
  CHECK(berLevel(3.0f) == 2);
}

int main() {
  testMapping();
  testOnlyMyId();
  testCwIp();
  testCalib();
  printf("%d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
