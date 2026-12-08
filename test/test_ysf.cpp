// Host tests for the YSF codec and the multi-mode logic (no hardware, no Arduino): make -C test
// The golden frames below were produced with G4KLX MMDVMHost (YSFFICH / YSFPayload) so that this
// implementation is checked against the reference bit for bit.
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <initializer_list>
#include "src/mmdvm/ysf_codec.h"
#include "src/mmdvm/mmdvm_mode_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static const uint8_t FICH_0[25] = {
  0x00,0x35,0x78,0xA4,0xD6,0x00,0x2D,0xBC,0x31,0xBA,0x00,0x31,0x60,0xE3,0x17,0x00,
  0x21,0xE0,0x74,0x0C,0x00,0x0F,0xD3,0x04,0x00};
static const uint8_t FICH_1[25] = {
  0x31,0x25,0x00,0xAD,0xF1,0xCF,0xBE,0xB3,0x93,0xA4,0x4B,0x93,0xF1,0xEF,0x51,0x4F,
  0xD1,0x11,0x6D,0x43,0x84,0xCC,0x71,0xCE,0x04};
static const uint8_t FICH_2[25] = {
  0xC3,0x97,0x38,0x02,0xC5,0x41,0xC0,0x6C,0x03,0x01,0x4C,0x07,0x10,0x0C,0xD6,0x8A,
  0x68,0x60,0x0A,0x6F,0xC3,0xC2,0x90,0x0E,0xAC};
static const uint8_t FICH_3[25] = {
  0x12,0xFA,0xD6,0xDE,0x99,0xCC,0x07,0x48,0x0F,0x3D,0x41,0xE7,0x24,0x58,0xD2,0x42,
  0xC9,0x26,0x6B,0x33,0x58,0x26,0x5B,0x05,0x2C};
static const uint8_t FICH_4[25] = {
  0x30,0xE8,0xE0,0xAD,0x5F,0xC3,0x82,0x63,0x93,0xB9,0x41,0xE4,0x91,0xE2,0x39,0x4C,
  0xEA,0x61,0x66,0xDE,0x8A,0x11,0x31,0xCC,0xE3};
static const uint8_t HEADER_FRAME[120] = {
  0xD4,0x71,0xC9,0x63,0x4D,0x00,0x35,0x78,0xA4,0xD6,0x00,0x2D,0xBC,0x31,0xBA,0x00,
  0x31,0x60,0xE3,0x17,0x00,0x21,0xE0,0x74,0x0C,0x00,0x0F,0xD3,0x04,0x00,0xF3,0xF8,
  0xFB,0x44,0x17,0x53,0x11,0x81,0x58,0xDF,0x23,0x63,0xC0,0x17,0x60,0x7F,0x1C,0x88,
  0xB8,0xA5,0xE0,0x43,0x4A,0x93,0x26,0xFF,0x93,0xB9,0xA8,0x5A,0xBA,0x46,0x92,0x10,
  0x14,0xBE,0xE1,0xAF,0x2C,0xD3,0x7A,0xBD,0x1C,0x9C,0x75,0x75,0xA8,0xF7,0x7F,0xB8,
  0x11,0x10,0xF2,0xC6,0x68,0xEF,0x08,0x3E,0xE8,0xA3,0xF9,0x9A,0x8F,0x3D,0xEF,0x0E,
  0x84,0x25,0x1E,0x49,0x94,0x64,0x25,0xBA,0x06,0x3A,0x57,0x0E,0x32,0xA1,0xB3,0x13,
  0x73,0xF6,0x0D,0xFB,0xD5,0x89,0x01,0x93};
static const uint8_t VD2_FN1_FRAME[120] = {
  0xD4,0x71,0xC9,0x63,0x4D,0x30,0xD5,0x00,0xDC,0x0A,0xC3,0xAE,0xB3,0x33,0xCC,0x41,
  0xE3,0xF2,0x77,0x73,0x4C,0xD1,0x10,0x8E,0xD1,0x8A,0x0C,0x70,0xA5,0x1F,0xF2,0xCC,
  0x37,0x6E,0x44,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0xB4,0x73,0xB6,0x06,0xDA,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x22,0x3C,0x75,0x74,0x24,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0xF9,0xB9,0x17,0xE0,0x8D,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x6C,0x11,0x01,0xD9,0x8F,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};

// Field bytes of the five FICH vectors (as MMDVMHost stored them before the CRC)
static const uint8_t FICH_RAW[5][4] = {
  {0x00, 0x07, 0x02, 0x00}, {0x40, 0x1F, 0x02, 0x00}, {0x80, 0x07, 0x16, 0x00},
  {0x4D, 0x6E, 0x48, 0x25}, {0x40, 0x09, 0x17, 0x00}};
static const uint8_t *const FICH_GOLDEN[5] = {FICH_0, FICH_1, FICH_2, FICH_3, FICH_4};

static void testFichGolden() {
  for (int k = 0; k < 5; k++) {
    uint8_t frame[120] = {0};
    ysfAddSync(frame);
    YsfFich f;
    memcpy(f.b, FICH_RAW[k], 4);
    ysfFichEncode(f, frame);
    CHECK(memcmp(frame + 5, FICH_GOLDEN[k], 25) == 0);
    uint8_t in[120] = {0};
    memcpy(in + 5, FICH_GOLDEN[k], 25);
    YsfFich d;
    CHECK(ysfFichDecode(in, d));
    CHECK(memcmp(d.b, FICH_RAW[k], 4) == 0);
  }
  // Field accessors on vector 3: comms, individual call, FN 5, FT 6, VD mode 1, MR 1, DG-ID 37, dev
  YsfFich d;
  memcpy(d.b, FICH_RAW[3], 4);
  CHECK(d.fi() == YSF_FI_COMMS && d.cm() == YSF_CM_INDIVIDUAL && d.fn() == 5 && d.ft() == 6);
  CHECK(d.dt() == YSF_DT_VD1 && d.mr() == YSF_MR_NOT_BUSY && d.dgid() == 37 && d.dev() && !d.voip());
  memcpy(d.b, FICH_RAW[2], 4);
  CHECK(d.fi() == YSF_FI_TERMINATOR && d.voip() && d.mr() == YSF_MR_BUSY && d.dt() == YSF_DT_VD2);
}

static void testFichErrors() {
  // A few flipped bits are corrected (Viterbi + Golay); garbage fails the CRC
  for (int bit : {0, 17, 63, 120, 199}) {
    uint8_t in[120] = {0};
    memcpy(in + 5, FICH_1, 25);
    in[5 + bit / 8] ^= (uint8_t)(0x80 >> (bit % 8));
    YsfFich d;
    CHECK(ysfFichDecode(in, d));
    CHECK(d.fi() == YSF_FI_COMMS && d.fn() == 3);
  }
  uint8_t junk[120];
  for (int i = 0; i < 120; i++) junk[i] = (uint8_t)(i * 37 + 11);
  YsfFich d;
  CHECK(!ysfFichDecode(junk, d));
}

static void testGolayCrc() {
  for (uint16_t v : {(uint16_t)0x000, (uint16_t)0x001, (uint16_t)0x5A5, (uint16_t)0xFFF, (uint16_t)0x123}) {
    uint32_t cw = ysfGolay24Encode(v);
    uint16_t out = 0;
    CHECK(ysfGolay24Decode(cw, out) && out == v);
    CHECK(ysfGolay24Decode(cw ^ 0x800002, out) && out == v);      // 2 errors
    CHECK(ysfGolay24Decode(cw ^ 0x010204, out) && out == v);      // 3 errors
  }
  uint8_t buf[8] = {1, 2, 3, 4, 5, 6, 0, 0};
  ysfCrcAdd(buf, 8);
  CHECK(ysfCrcCheck(buf, 8));
  buf[2] ^= 1;
  CHECK(!ysfCrcCheck(buf, 8));
}

static void testHeaderGolden() {
  char src[11], dst[11];
  CHECK(ysfHeaderCallsigns(HEADER_FRAME, src, dst));
  CHECK(strcmp(src, "PU2TQF") == 0);
  CHECK(strcmp(dst, "**********") == 0);
  // Encoding the same CSD1/CSD2 reproduces MMDVMHost's payload
  uint8_t frame[120];
  memcpy(frame, HEADER_FRAME, 30);
  memset(frame + 30, 0, 90);
  uint8_t csd1[20], csd2[20];
  memcpy(csd1, "**********PU2TQF    ", 20);
  memset(csd2, ' ', 20);
  ysfCsdEncode(frame, 0, csd1);
  ysfCsdEncode(frame, 1, csd2);
  CHECK(memcmp(frame, HEADER_FRAME, 120) == 0);
  uint8_t back[20];
  CHECK(ysfCsdDecode(HEADER_FRAME, 1, back) && memcmp(back, csd2, 20) == 0);
}

static void testVd2Golden() {
  uint8_t cs[10];
  CHECK(ysfVd2Decode(VD2_FN1_FRAME, cs));
  CHECK(memcmp(cs, "PY2ABC    ", 10) == 0);
  uint8_t frame[120] = {0};
  memcpy(frame, VD2_FN1_FRAME, 30);
  ysfVd2Encode(frame, (const uint8_t *)"PY2ABC    ");
  CHECK(memcmp(frame, VD2_FN1_FRAME, 120) == 0);
  YsfFich f;
  CHECK(ysfFichDecode(VD2_FN1_FRAME, f) && f.fn() == 1 && f.dt() == YSF_DT_VD2);
}

static void testCallsigns() {
  char pad[10];
  ysfPadCallsign("pu2tqf", pad);
  CHECK(memcmp(pad, "PU2TQF    ", 10) == 0);
  ysfPadCallsign("ABCDEFGHIJKLM", pad);
  CHECK(memcmp(pad, "ABCDEFGHIJ", 10) == 0);
  char s[11];
  CHECK(ysfFieldToString((const uint8_t *)"  PY2XX   ", s) == 5 && strcmp(s, "PY2XX") == 0);
  const uint8_t bad[10] = {'A', 0x01, 'B', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
  ysfFieldToString(bad, s);
  CHECK(strcmp(s, "A?B") == 0);
  char b[12];
  CHECK(ysfBaseCallsign("PU2TQF/MOB", b, sizeof(b)) == 6 && strcmp(b, "PU2TQF") == 0);
  CHECK(ysfBaseCallsign("pu2tqf-nd", b, sizeof(b)) == 6 && strcmp(b, "PU2TQF") == 0);
  CHECK(ysfBaseCallsign("**********", b, sizeof(b)) == 0);
  CHECK(ysfBaseCallsign("ALL", b, sizeof(b)) == 0);
  CHECK(ysfBaseCallsign("", b, sizeof(b)) == 0);
}

static void testPackets() {
  uint8_t poll[14];
  ysfBuildPoll(poll, "pu2tqf");
  CHECK(memcmp(poll, "YSFPPU2TQF    ", 14) == 0);
  CHECK(ysfPacketType(poll, 14) == YSF_PKT_POLL);
  ysfBuildUnlink(poll, "PU2TQF");
  CHECK(memcmp(poll, "YSFUPU2TQF    ", 14) == 0);
  CHECK(ysfPacketType(poll, 14) == YSF_PKT_UNLINK);

  uint8_t pkt[155];
  ysfBuildData(pkt, "PU2TQF", "PY2ABC", "ALL", HEADER_FRAME, 77, true);
  CHECK(memcmp(pkt, "YSFDPU2TQF    PY2ABC    ALL       ", 34) == 0);
  CHECK(pkt[34] == ((77 << 1) | 1));
  CHECK(memcmp(pkt + 35, HEADER_FRAME, 120) == 0);
  YsfDataPacket p;
  CHECK(ysfParseData(pkt, 155, p));
  CHECK(strcmp(p.gateway, "PU2TQF") == 0 && strcmp(p.source, "PY2ABC") == 0 && strcmp(p.dest, "ALL") == 0);
  CHECK(p.counter == 77 && p.end && p.frame == pkt + 35);
  ysfBuildData(pkt, "PU2TQF", "PY2ABC", "ALL", HEADER_FRAME, 200, false);   // counter wraps at 128
  CHECK(ysfParseData(pkt, 155, p) && p.counter == (200 & 0x7F) && !p.end);
  CHECK(!ysfParseData(pkt, 154, p));                                       // short packet
  CHECK(ysfPacketType((const uint8_t *)"YSFS", 4) == YSF_PKT_STATUS);
  CHECK(ysfPacketType((const uint8_t *)"DMRD", 4) == YSF_PKT_UNKNOWN);

  // Network frame for the modem: FICH gets VoIP + busy, voice untouched
  uint8_t frame[120];
  memcpy(frame, VD2_FN1_FRAME, 120);
  memset(frame, 0, 5);                                                     // sync lost on the way
  CHECK(ysfPrepareNetFrame(frame, false));
  CHECK(memcmp(frame, YSF_SYNC, 5) == 0);
  YsfFich f;
  CHECK(ysfFichDecode(frame, f) && f.voip() && f.mr() == YSF_MR_BUSY && !f.dev() && f.fn() == 1);
  uint8_t cs[10];
  CHECK(ysfVd2Decode(frame, cs) && memcmp(cs, "PY2ABC    ", 10) == 0);
}

static void testHostList() {
  YsfReflector r;
  CHECK(ysfParseHostLine("72350;BR-Brasil-Link;Brasil;ysf.example.org;42000;001;", r));
  CHECK(r.id == 72350 && strcmp(r.name, "BR-Brasil-Link") == 0 && strcmp(r.desc, "Brasil") == 0);
  CHECK(strcmp(r.host, "ysf.example.org") == 0 && r.port == 42000);
  CHECK(ysfParseHostLine("00001;Parrot;Parrot;1.2.3.4;42020;000;http://x\r", r) && r.id == 1);
  CHECK(!ysfParseHostLine("# comment", r));
  CHECK(!ysfParseHostLine("", r));
  CHECK(!ysfParseHostLine("abc;Name;Desc;host;42000;", r));
  CHECK(!ysfParseHostLine("12345;Name;Desc;host;0;", r));
  CHECK(!ysfParseHostLine("12345;Name;Desc", r));
  char cc[4];
  CHECK(ysfCountryPrefix("BR-Brasil-Link", cc) == 2 && strcmp(cc, "BR") == 0);
  CHECK(ysfCountryPrefix("Parrot", cc) == 0 && cc[0] == 0);
}

static void testModeLogic() {
  // Names
  CHECK(mmdvmModeFromName("ysf") == MMDVM_MODE_YSF);
  CHECK(mmdvmModeFromName("DMR") == MMDVM_MODE_DMR);
  CHECK(mmdvmModeFromName("fusion") == MMDVM_MODE_YSF);
  CHECK(mmdvmModeFromName("dstar") == MMDVM_MODE_DSTAR);
  CHECK(mmdvmModeFromName("xyz") == MMDVM_MODE_NONE);
  CHECK(strcmp(mmdvmModeName(MMDVM_MODE_YSF), "YSF") == 0);
  CHECK(strcmp(mmdvmModeKey(MMDVM_MODE_P25), "p25") == 0);
  // Boot choice: saved mode if it is implemented, else DMR, else nothing
  uint8_t impl = mmdvmModeBit(MMDVM_MODE_DMR) | mmdvmModeBit(MMDVM_MODE_YSF);
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_YSF, true, impl) == MMDVM_MODE_YSF);
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_P25, true, impl) == MMDVM_MODE_DMR);      // not implemented
  CHECK(mmdvmChooseBootMode(0xFF, true, impl) == MMDVM_MODE_DMR);                // never saved
  CHECK(mmdvmChooseBootMode(0xFF, false, impl) == MMDVM_MODE_NONE);              // DMR was off
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_NONE, true, impl) == MMDVM_MODE_NONE);    // switched off on purpose
  // SET_CONFIG: only the active mode (+ POCSAG), state = active mode, levels and hang in place
  MmdvmConfigInput in;
  in.mode = MMDVM_MODE_YSF; in.pocsag = true; in.txDelay = 10; in.colorCode = 1; in.globalLevel = 128;
  in.ysfLevel = 0; in.ysfHang = 4; in.ysfLowDev = true; in.p25Hang = 5; in.nxdnHang = 5;
  uint8_t c[23];
  CHECK(mmdvmBuildConfig(in, c) == 23);
  CHECK(c[0] == (0x80 | 0x08));                       // simplex + YSF low deviation
  CHECK(c[1] == (0x04 | 0x20));                       // YSF + POCSAG
  CHECK(c[2] == 10 && c[3] == MMDVM_MODE_YSF && c[6] == 1);
  CHECK(c[11] == 128 && c[16] == 4 && c[19] == 5 && c[20] == 5);
  in.ysfLevel = 90;
  mmdvmBuildConfig(in, c);
  CHECK(c[11] == 90 && c[10] == 128);
  in.mode = MMDVM_MODE_DMR; in.pocsag = false; in.ysfLowDev = false;
  mmdvmBuildConfig(in, c);
  CHECK(c[0] == 0x80 && c[1] == 0x02 && c[3] == MMDVM_MODE_DMR);
  in.mode = MMDVM_MODE_NONE;
  mmdvmBuildConfig(in, c);
  CHECK(c[1] == 0x00 && c[3] == 0);
  // Pacing: modem space minus what we sent since the last status
  CHECK(mmdvmPaceAllowed(5, 0, 2) == true);
  CHECK(mmdvmPaceAllowed(5, 4, 2) == false);
  CHECK(mmdvmPaceAllowed(2, 0, 2) == true);
  CHECK(mmdvmPaceAllowed(1, 0, 2) == false);
}

int main() {
  testFichGolden();
  testFichErrors();
  testGolayCrc();
  testHeaderGolden();
  testVd2Golden();
  testCallsigns();
  testPackets();
  testHostList();
  testModeLogic();
  printf("test_ysf: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
