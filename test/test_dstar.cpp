// Host tests for the D-Star codec (no hardware, no Arduino): make -C test
// The header CRC golden vector was produced with G4KLX MMDVMHost (CCRC::addCCITT161), the packet
// layouts are checked field by field against ircDDBGateway / xlxd (see dstar_codec.h).
#include <cstdio>
#include <cstring>
#include <cstdint>
#include "src/mmdvm/dstar_codec.h"
#include "src/mmdvm/mmdvm_mode_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

// flag1 0x40, RPT2 "PU2TQF G", RPT1 "PU2TQF B", UR "CQCQCQ", MY "PU2TQF" / "ID51", CRC by MMDVMHost
static const uint8_t GOLDEN_HEADER[41] = {
  0x40,0x00,0x00,0x50,0x55,0x32,0x54,0x51,0x46,0x20,0x47,0x50,0x55,0x32,0x54,0x51,
  0x46,0x20,0x42,0x43,0x51,0x43,0x51,0x43,0x51,0x20,0x20,0x50,0x55,0x32,0x54,0x51,
  0x46,0x20,0x20,0x49,0x44,0x35,0x31,0xEF,0x47};

static void testCrc() {
  const uint8_t s[] = "123456789";
  CHECK(dstarCrc(s, 9) == 0x906E);                  // CRC-16/X-25 check value
  CHECK(dstarHeaderCrcOk(GOLDEN_HEADER));
  uint8_t h[41];
  memcpy(h, GOLDEN_HEADER, 41);
  h[30] ^= 0x01;
  CHECK(!dstarHeaderCrcOk(h));
}

static void testHeader() {
  uint8_t h[41];
  dstarHeaderBuild(h, "PU2TQF G", "pu2tqf b", "CQCQCQ", "PU2TQF", "ID51", DSTAR_FLAG_REPEATER);
  CHECK(memcmp(h, GOLDEN_HEADER, 41) == 0);
  DStarHeaderInfo i;
  dstarHeaderInfo(GOLDEN_HEADER, i);
  CHECK(i.crcOk);
  CHECK(i.flag1 == 0x40);
  CHECK(!strcmp(i.rpt2, "PU2TQF G"));
  CHECK(!strcmp(i.rpt1, "PU2TQF B"));
  CHECK(!strcmp(i.ur, "CQCQCQ"));
  CHECK(!strcmp(i.my, "PU2TQF"));
  CHECK(!strcmp(i.suffix, "ID51"));
  char r[9];
  dstarRepeaterCall("pu2tqf", 'c', r);
  CHECK(!strcmp(r, "PU2TQF C"));
  dstarRepeaterCall("VERYLONGCALL", 'B', r);
  CHECK(!strcmp(r, "VERYLONB"));
  dstarRepeaterCall("K1A", 'G', r);
  CHECK(!strcmp(r, "K1A    G"));
}

static void testSlowText() {
  // hand-checked: block 0 = 40 'H' 'E' 'L' 'L' 'O', halves XOR 70 4F 93
  uint8_t sd[3];
  dstarSlowTextEncode("HELLO WORLD 12345678", 1, sd);
  CHECK(sd[0] == 0x30 && sd[1] == 0x07 && sd[2] == 0xD6);
  dstarSlowTextEncode("HELLO WORLD 12345678", 2, sd);
  CHECK(sd[0] == 0x3C && sd[1] == 0x03 && sd[2] == 0xDC);
  dstarSlowTextEncode("HELLO", 0, sd);
  CHECK(memcmp(sd, DSTAR_SYNC, 3) == 0);
  dstarSlowTextEncode("HELLO", 15, sd);
  CHECK(memcmp(sd, DSTAR_NULL_SLOW, 3) == 0);       // filler

  DStarSlowText t;
  t.reset();
  bool done = false;
  for (int round = 0; round < 2 && !done; round++)
    for (uint8_t seq = 0; seq <= 20; seq++) {
      dstarSlowTextEncode("Hotspot ESP32 PU2TQF", seq, sd);
      if (t.add(seq, sd)) done = true;
    }
  CHECK(done);
  CHECK(t.complete());
  CHECK(!strcmp(t.text, "Hotspot ESP32 PU2TQF"));
  // a lost frame in the middle of a block must not produce garbage
  DStarSlowText u;
  u.reset();
  for (uint8_t seq = 0; seq <= 20; seq++) {
    if (seq == 3) continue;                         // first half of block 1 lost
    dstarSlowTextEncode("ABCDEFGHIJKLMNOPQRST", seq, sd);
    u.add(seq, sd);
  }
  CHECK(u.mask == 0x0D);
  CHECK(!strncmp(u.text, "ABCDE     KLMNOPQRST", 20));
}

static void testUr() {
  DStarUrParsed p = dstarParseUr("       U");
  CHECK(p.cmd == DSU_UNLINK);
  CHECK(dstarParseUr("       I").cmd == DSU_INFO);
  CHECK(dstarParseUr("       E").cmd == DSU_ECHO);
  CHECK(dstarParseUr("CQCQCQ  ").cmd == DSU_NONE);
  CHECK(dstarParseUr("PU2TQF  ").cmd == DSU_NONE);
  p = dstarParseUr("XLX123BL");
  CHECK(p.cmd == DSU_LINK && !strcmp(p.reflector, "XLX123") && p.module == 'B');
  p = dstarParseUr("dcs001cl");
  CHECK(p.cmd == DSU_LINK && !strcmp(p.reflector, "DCS001") && p.module == 'C');
  p = dstarParseUr("REF001CL");
  CHECK(p.cmd == DSU_LINK && dstarReflectorProto(p.reflector) == DSP_DPLUS);
  p = dstarParseUr("XRF00AAL");
  CHECK(p.cmd == DSU_LINK && !strcmp(p.reflector, "XRF00A") && p.module == 'A');
  CHECK(dstarParseUr("XLX123 L").cmd == DSU_NONE);   // no module
  CHECK(dstarParseUr("ABC123BL").cmd == DSU_NONE);   // unknown prefix
  CHECK(dstarParseUr("XLX12-BL").cmd == DSU_NONE);
  CHECK(dstarParseUr("      UU").cmd == DSU_NONE);

  char n[7];
  CHECK(dstarNormaliseReflector("xlx123", n) && !strcmp(n, "XLX123"));
  CHECK(dstarNormaliseReflector("DCS 1", n) && !strcmp(n, "DCS001"));
  CHECK(dstarNormaliseReflector("XRF00A", n) && !strcmp(n, "XRF00A"));
  CHECK(!dstarNormaliseReflector("XRF0A", n));
  CHECK(!dstarNormaliseReflector("YSF123", n));
  CHECK(!dstarNormaliseReflector("XLX1234", n));
  CHECK(dstarReflectorProto("XRF012") == DSP_DEXTRA);
  CHECK(dstarReflectorProto("XLX012") == DSP_DCS);
  CHECK(dstarReflectorProto("DCS012") == DSP_DCS);
  CHECK(dstarProtoPort(DSP_DCS) == 30051 && dstarProtoPort(DSP_DEXTRA) == 30001);
}

static void testDExtra() {
  uint8_t c[11];
  dextraBuildConnect(c, "PU2TQF", 'B', 'C');
  CHECK(!memcmp(c, "PU2TQF  BC\0", 11));
  dextraBuildConnect(c, "PU2TQF", 'B', ' ');        // unlink
  CHECK(!memcmp(c, "PU2TQF  B \0", 11));
  CHECK(dextraPacketType(c, 11) == DPK_DISCONNECT);
  uint8_t p[9];
  dextraBuildPoll(p, "PU2TQF", 'B');
  CHECK(!memcmp(p, "PU2TQF B\0", 9));
  CHECK(dextraPacketType(p, 9) == DPK_POLL);

  // xlxd answer: the 10 bytes of the request + "ACK" 0
  uint8_t ack[14];
  memcpy(ack, "PU2TQF  BCACK\0", 14);
  CHECK(dextraPacketType(ack, 14) == DPK_ACK);
  memcpy(ack + 10, "NAK", 3);
  CHECK(dextraPacketType(ack, 14) == DPK_NAK);

  uint8_t hp[56];
  dextraBuildHeader(hp, 0x1234, GOLDEN_HEADER);
  CHECK(!memcmp(hp, "DSVT\x10\0\0\0\x20\0\x01\x02", 12));
  CHECK(hp[12] == 0x34 && hp[13] == 0x12 && hp[14] == 0x80);
  CHECK(!memcmp(hp + 15, GOLDEN_HEADER, 41));
  DStarNetFrame f;
  CHECK(dextraParse(hp, 56, f));
  CHECK(f.streamId == 0x1234 && f.header == hp + 15 && !f.frame);

  uint8_t fr[12], vp[27];
  dstarNullFrame(fr, 5);
  dextraBuildFrame(vp, 0x1234, 26, fr, false);     // 26 % 21 = 5
  CHECK(!memcmp(vp, "DSVT\x20\0\0\0\x20\0\x01\x02", 12));
  CHECK(vp[14] == 5);
  CHECK(!memcmp(vp + 15, fr, 12));
  CHECK(dextraParse(vp, 27, f) && f.seq == 5 && !f.last && f.frame == vp + 15 && !f.header);
  dextraBuildFrame(vp, 0x1234, 7, fr, true);
  CHECK(vp[14] == 0x47);
  CHECK(!memcmp(vp + 15, DSTAR_END_FRAME, 12));
  CHECK(dextraParse(vp, 27, f) && f.seq == 7 && f.last);
  CHECK(!dextraParse(vp, 26, f));
}

static void testDcs() {
  static uint8_t c[519];
  dcsBuildConnect(c, "PU2TQF", 'B', "DCS001", 'C', "<b>HOTSPOT</b>");
  CHECK(!memcmp(c, "PU2TQF  BC\0DCS001  <b>HOTSPOT</b>", 33));
  CHECK(c[518] == 0 && c[19 + 14] == 0);
  uint8_t u[19];
  dcsBuildUnlink(u, "PU2TQF", 'B', "DCS001");
  CHECK(!memcmp(u, "PU2TQF  B \0DCS001  ", 19));
  CHECK(dcsPacketType(u, 19) == DPK_DISCONNECT);
  uint8_t p[17];
  dcsBuildPoll(p, "PU2TQF", 'B', "DCS001", 'C');
  CHECK(!memcmp(p, "PU2TQF B\0DCS001 C", 17));
  // reflector keepalive as xlxd sends it (22 bytes)
  uint8_t ka[22];
  memcpy(ka, "DCS001 C PU2TQF BB\x0A\0  ", 22);
  CHECK(dcsPacketType(ka, 22) == DPK_POLL);
  uint8_t ack[14];
  memcpy(ack, "PU2TQF  BCACK\0", 14);
  CHECK(dcsPacketType(ack, 14) == DPK_ACK);

  uint8_t fr[12], v[100];
  dstarNullFrame(fr, 0);
  CHECK(dstarIsSyncFrame(fr));
  dcsBuildVoice(v, GOLDEN_HEADER, 0xBEEF, 0, fr, 0x030201, "Hello from ESP32", false);
  CHECK(!memcmp(v, "0001", 4));
  CHECK(!memcmp(v + 4, GOLDEN_HEADER, 39));
  CHECK(v[43] == 0xEF && v[44] == 0xBE && v[45] == 0);
  CHECK(!memcmp(v + 46, fr, 12));
  CHECK(v[58] == 1 && v[59] == 2 && v[60] == 3 && v[61] == 1 && v[63] == 0x21);
  CHECK(!memcmp(v + 64, "Hello from ESP32    ", 20));
  CHECK(dcsPacketType(v, 100) == DPK_DCS_VOICE);
  DStarNetFrame f;
  CHECK(dcsParseVoice(v, 100, f) && f.streamId == 0xBEEF && f.seq == 0 && !f.last && f.header == v + 4);
  uint8_t h[41];
  dcsHeaderToRadio(f.header, h);
  CHECK(!memcmp(h, GOLDEN_HEADER, 41));              // CRC recomputed = the MMDVMHost one
  dcsBuildVoice(v, GOLDEN_HEADER, 0xBEEF, 20, fr, 7, nullptr, true);
  CHECK(v[45] == (20 | 0x40) && !memcmp(v + 46, DSTAR_END_FRAME, 12));
  CHECK(dcsParseVoice(v, 100, f) && f.last && f.seq == 20);
}

static void testHosts() {
  DStarReflector r;
  CHECK(dstarParseHostLine("XRF012\t1.2.3.4", r) && !strcmp(r.name, "XRF012") && !strcmp(r.host, "1.2.3.4") && r.proto == DSP_DEXTRA);
  CHECK(dstarParseHostLine("DCS005\t44.31.166.9\tL", r) && !strcmp(r.host, "44.31.166.9") && r.proto == DSP_DCS);
  CHECK(dstarParseHostLine("XRF00A  dstar.example.org", r) && !strcmp(r.host, "dstar.example.org"));
  CHECK(!dstarParseHostLine("# comment", r));
  CHECK(!dstarParseHostLine("", r));
  CHECK(!dstarParseHostLine("XRF012", r));
  CHECK(!dstarParseHostLine("YSF001\t1.2.3.4", r));
}

static void testModeLogic() {
  CHECK(mmdvmModeFromName("D-Star") == MMDVM_MODE_DSTAR);
  CHECK(mmdvmModeFromName("dstar") == MMDVM_MODE_DSTAR);
  CHECK(mmdvmModeBit(MMDVM_MODE_DSTAR) == 0x01);
  MmdvmConfigInput in;
  in.mode = MMDVM_MODE_DSTAR;
  in.globalLevel = 100;
  in.dstarLevel = 77;
  uint8_t cfg[23];
  mmdvmBuildConfig(in, cfg);
  CHECK(cfg[1] == 0x01 && cfg[3] == MMDVM_MODE_DSTAR && cfg[9] == 77 && cfg[10] == 100);
}

int main() {
  testCrc();
  testHeader();
  testSlowText();
  testUr();
  testDExtra();
  testDcs();
  testHosts();
  testModeLogic();
  printf("test_dstar: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
