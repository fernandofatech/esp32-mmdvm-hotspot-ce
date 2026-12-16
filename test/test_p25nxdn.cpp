// Host tests for the P25 and NXDN codecs (no hardware, no Arduino): make -C test
// The golden frames below were produced with G4KLX MMDVMHost (P25NID / P25Data / P25Audio /
// P25LowSpeedData, NXDNLICH / NXDNSACCH / NXDNFACCH1 / NXDNAudio) so that this implementation is
// checked against the reference bit for bit.
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <initializer_list>
#include "src/mmdvm/p25_codec.h"
#include "src/mmdvm/nxdn_codec.h"
#include "src/mmdvm/ysf_codec.h"
#include "src/mmdvm/tgrefl_logic.h"
#include "src/mmdvm/mmdvm_mode_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

// P25: NAC 293. LDU1 = group call 3100123 -> TG 10200, IMBE frame n byte i = n*29 + i*7 + 1,
// LSD 0x12 0x34. LDU2 = MI 01..09, clear, IMBE n*31 + i*5 + 3. Header to TG 10200. Inbound busy bits.
// NXDN: RAN 1. Header = VCALL 1001 -> TG 65000 (group), voice = SACCH 1/4 of that VCALL + AMBE
// (network bytes i*17 + 5). Both scrambled, as the modem gives and takes them.
static const uint8_t P25_LDU1_GOLDEN[216] = {
  0x55,0x75,0xF5,0xFF,0x77,0xFF,0x29,0x35,0x55,0x7B,0xCB,0x19,0x4D,0x0D,0xD0,0xBC,
  0x2B,0x1D,0xA9,0x3F,0xE1,0x45,0x70,0x01,0x0C,0x95,0x81,0x67,0xA4,0xA4,0xCF,0xEF,
  0xB8,0xE1,0x00,0xC1,0xB5,0x58,0xE3,0x42,0x2E,0xE3,0x51,0x4A,0x4D,0x8E,0x8C,0x59,
  0x1A,0x7C,0x26,0x00,0x00,0x01,0x00,0x00,0x06,0xC9,0x89,0x4C,0xCB,0x9B,0x91,0x2E,
  0x59,0x38,0xFF,0x8C,0x8D,0xCA,0x2A,0x61,0xE2,0xDB,0x82,0x00,0x02,0x37,0xF9,0x86,
  0x41,0xE0,0xBD,0xE8,0x80,0xD9,0x83,0x44,0xCF,0x8D,0x2C,0x36,0x84,0x68,0x90,0xAC,
  0x42,0x6C,0x51,0xB4,0xD1,0x37,0xB6,0xE5,0x17,0x2C,0x6C,0x2D,0xD1,0x14,0x15,0x19,
  0xB5,0xD2,0xBA,0xF9,0x3D,0x60,0x7D,0xB9,0xA2,0x91,0xD9,0xAE,0x50,0xB5,0x26,0xAB,
  0xE5,0x11,0x34,0x41,0xA8,0xA9,0x69,0x88,0xD2,0x71,0x53,0x2C,0xB3,0xB0,0x8D,0xD1,
  0xC5,0x30,0x70,0x6A,0x6B,0x85,0x0D,0xE6,0x89,0x30,0xFA,0x76,0xFC,0xA0,0xA6,0x2E,
  0x8D,0x71,0x44,0xEB,0x77,0xFC,0xB7,0x3E,0xC3,0xBF,0x4D,0x43,0x4D,0x0F,0x3E,0x06,
  0x00,0xA7,0xDF,0x89,0xAC,0x8D,0xE0,0x7A,0xA0,0xDA,0x35,0x9E,0x89,0xEF,0x80,0xD7,
  0x77,0x44,0xAA,0x4D,0x2C,0x2D,0x9A,0xEE,0x19,0x82,0x2F,0xF9,0xDF,0xFD,0x15,0xA8,
  0xEA,0xD5,0xF3,0x41,0x47,0xD4,0xF1,0x89};
static const uint8_t P25_LDU2_GOLDEN[216] = {
  0x55,0x75,0xF5,0xFF,0x77,0xFF,0x29,0x3A,0xB9,0xA4,0xEF,0xB0,0x9A,0x8A,0xC7,0x80,
  0xBA,0x15,0x84,0xF9,0xA2,0x6D,0x1E,0xC6,0xB5,0x01,0x7D,0x13,0x6D,0xAA,0x20,0xE6,
  0xC9,0x89,0x6F,0xB5,0x28,0x8D,0x89,0x62,0xAE,0xA4,0x6C,0xD6,0x2D,0xAE,0x19,0x27,
  0xB2,0x0F,0xEA,0x40,0x04,0x35,0x22,0xC3,0xF7,0xFA,0x36,0xD1,0x46,0x53,0x45,0xFF,
  0x18,0x97,0xB4,0x29,0x6B,0xD5,0x89,0x89,0xDA,0x59,0x6B,0x07,0x00,0x05,0x28,0x64,
  0x15,0xEF,0x51,0x5C,0x35,0x18,0xCB,0xF2,0x18,0x61,0xA7,0xEA,0xFE,0x19,0x8B,0xAB,
  0x84,0x94,0x91,0x1C,0xC0,0xE0,0xE2,0x5C,0x24,0x7F,0xC2,0x3D,0xA9,0xDE,0xE4,0x85,
  0x41,0xBE,0x63,0x43,0x85,0x75,0xD8,0xB6,0x34,0x08,0xA0,0xE0,0x00,0x01,0x00,0x0F,
  0x6F,0x6F,0xCF,0x3F,0x8C,0xE9,0xA5,0xB8,0x25,0x75,0x2B,0x62,0xF9,0xAA,0x79,0x65,
  0x9C,0x89,0x07,0x08,0xBA,0x66,0x6A,0xB8,0x9D,0xDE,0x30,0xD4,0xC5,0x62,0x70,0xAA,
  0x23,0x65,0xC0,0xCB,0x77,0x17,0x88,0xD2,0x7C,0x3A,0x65,0xED,0xF9,0x4B,0x7A,0x24,
  0xD9,0xC2,0xEE,0x0D,0xAD,0x89,0x0C,0xED,0x95,0xF2,0xFD,0x97,0x81,0x2E,0x17,0xEA,
  0xF0,0x44,0xAA,0x4D,0x2C,0x29,0x5A,0xF3,0x1F,0x08,0xB9,0x67,0x4A,0x4C,0x95,0x5C,
  0xD8,0x0A,0x85,0x23,0x01,0x71,0xE2,0xF9};
static const uint8_t P25_HDR_GOLDEN[99] = {
  0x55,0x75,0xF5,0xFF,0x77,0xFF,0x29,0x30,0x0D,0xCE,0xD7,0x7E,0x00,0x70,0x80,0x00,
  0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x09,0x37,0x18,0x00,
  0x00,0x00,0x00,0x00,0x00,0x01,0x29,0x3E,0x7D,0x78,0xD8,0xEA,0x1A,0x2C,0x2D,0x00,
  0x00,0x06,0x3A,0x98,0x1B,0x35,0x1B,0x8D,0x2D,0x97,0x74,0xCA,0xCA,0x7D,0x8F,0x81,
  0xB1,0xDD,0x98,0x0E,0xA2,0x35,0x00,0x00,0x09,0x51,0xB6,0xD9,0x77,0x99,0x59,0x02,
  0x93,0xE0,0x01};
static const uint8_t P25_TDU_GOLDEN[18] = {
  0x55,0x75,0xF5,0xFF,0x77,0xFF,0x29,0x33,0x39,0x5D,0xDC,0xA3,0x3B,0x5B,0x80,0x00,
  0x00,0x01};
static const uint8_t NXDN_HDR_GOLDEN[48] = {
  0xCD,0xF5,0x9D,0xD7,0xD6,0x3C,0x2B,0x42,0xE2,0xA8,0xA2,0xA1,0xDA,0x30,0x27,0x2B,
  0x8A,0x60,0x2A,0xC0,0x92,0x01,0x2A,0x2A,0x90,0x08,0x23,0x4E,0xC9,0xAA,0x58,0x38,
  0x05,0xA1,0x20,0x68,0x02,0x48,0xBA,0x29,0x2A,0x20,0x92,0x8A,0x03,0x66,0x4B,0x80};
static const uint8_t NXDN_VOICE_GOLDEN[48] = {
  0xCD,0xF5,0x9D,0x5D,0xFC,0xFA,0x0A,0x6E,0x8A,0x23,0x56,0xE8,0xA6,0x34,0x0D,0x42,
  0xB8,0x1C,0xF1,0x01,0x82,0xD2,0x7A,0xF1,0x59,0xF1,0xE4,0x8E,0x0E,0x59,0x24,0x3C,
  0x2F,0xC8,0x12,0x14,0xD9,0x89,0xAA,0xFA,0x7A,0xFB,0x5B,0x73,0xC4,0xA6,0x8C,0x73};

static void imbePattern(uint8_t *im, int n, int a, int b) { for (int i = 0; i < 11; i++) im[i] = (uint8_t)(n * a + i * b + (a == 29 ? 1 : 3)); }

static void testP25Nid() {
  uint16_t nac; uint8_t duid;
  CHECK(p25NidDecode(P25_LDU1_GOLDEN, 0x293, nac, duid, false) == 0 && duid == P25_DUID_LDU1 && nac == 0x293);
  CHECK(p25NidDecode(P25_LDU2_GOLDEN, 0x293, nac, duid, false) == 0 && duid == P25_DUID_LDU2);
  CHECK(p25NidDecode(P25_HDR_GOLDEN, 0x293, nac, duid, false) == 0 && duid == P25_DUID_HDU);
  CHECK(p25NidDecode(P25_TDU_GOLDEN, 0x293, nac, duid, false) == 0 && duid == P25_DUID_TDU);
  // Another NAC: rejected by the fast path, found by the full search
  CHECK(p25NidDecode(P25_LDU1_GOLDEN, 0x111, nac, duid, false) < 0);
  CHECK(p25NidDecode(P25_LDU1_GOLDEN, 0x111, nac, duid, true) == 0 && nac == 0x293 && duid == P25_DUID_LDU1);
  CHECK(p25NidDecode(P25_LDU1_GOLDEN, P25_NAC_ANY, nac, duid, false) == 0 && nac == 0x293);
  // Bit errors (outside the status bits)
  uint8_t f[P25_LDU_BYTES];
  memcpy(f, P25_LDU1_GOLDEN, sizeof(f));
  f[6] ^= 0x81; f[10] ^= 0x10; f[13] ^= 0x02;
  CHECK(p25NidDecode(f, 0x293, nac, duid, false) == 4 && duid == P25_DUID_LDU1);
  for (int i = 6; i < 14; i++) f[i] ^= 0x5A;               // far too many
  CHECK(p25NidDecode(f, 0x293, nac, duid, false) < 0);
  // Encoding the NID alone reproduces the golden bits
  uint8_t g[P25_TERM_BYTES];
  memset(g, 0, sizeof(g));
  p25AddSync(g);
  p25NidEncode(g, 0x293, P25_DUID_TDU);
  p25AddStatusBits(g, P25_TERM_BYTES * 8);
  CHECK(memcmp(g, P25_TDU_GOLDEN, sizeof(g)) == 0);
}

static void testP25Ldu() {
  P25Lc lc;
  CHECK(p25Ldu1Decode(P25_LDU1_GOLDEN, lc));
  CHECK(lc.lcf == P25_LCF_GROUP && lc.src == 3100123 && lc.dst == 10200 && !lc.emergency);
  uint8_t l1, l2;
  p25LsdDecode(P25_LDU1_GOLDEN, l1, l2);
  CHECK(l1 == 0x12 && l2 == 0x34);
  for (int n = 0; n < 9; n++) {
    uint8_t im[11], want[11];
    imbePattern(want, n, 29, 7);
    CHECK(p25ImbeDecode(P25_LDU1_GOLDEN, n, im) == 0 && memcmp(im, want, 11) == 0);
  }
  // Build the same frame from its fields
  uint8_t f[P25_LDU_BYTES];
  memset(f, 0, sizeof(f));
  p25AddSync(f);
  p25NidEncode(f, 0x293, P25_DUID_LDU1);
  p25Ldu1Encode(f, lc);
  for (int n = 0; n < 9; n++) { uint8_t im[11]; imbePattern(im, n, 29, 7); p25ImbeEncode(f, n, im); }
  p25LsdEncode(f, 0x12, 0x34);
  p25AddStatusBits(f, P25_LDU_BYTES * 8);
  CHECK(memcmp(f, P25_LDU1_GOLDEN, sizeof(f)) == 0);
  // Errors: Hamming and RS repair the link control, Golay / Hamming the voice
  f[52] ^= 0x40; f[75] ^= 0x08; f[100] ^= 0x01; f[20] ^= 0x10; f[150] ^= 0x22;
  P25Lc lc2;
  CHECK(p25Ldu1Decode(f, lc2) && lc2.src == 3100123 && lc2.dst == 10200);
  uint8_t im[11], want[11];
  imbePattern(want, 0, 29, 7);
  CHECK(p25ImbeDecode(f, 0, im) >= 1 && memcmp(im, want, 11) == 0);

  P25Es es;
  CHECK(p25Ldu2Decode(P25_LDU2_GOLDEN, es));
  CHECK(es.algId == P25_ALGO_CLEAR && es.kId == 0 && es.mi[0] == 1 && es.mi[8] == 9);
  memset(f, 0, sizeof(f));
  p25AddSync(f);
  p25NidEncode(f, 0x293, P25_DUID_LDU2);
  p25Ldu2Encode(f, es);
  for (int n = 0; n < 9; n++) { imbePattern(im, n, 31, 5); p25ImbeEncode(f, n, im); }
  p25LsdEncode(f, 0x12, 0x34);
  p25AddStatusBits(f, P25_LDU_BYTES * 8);
  CHECK(memcmp(f, P25_LDU2_GOLDEN, sizeof(f)) == 0);

  P25Es hes;
  uint8_t mf;
  uint16_t tg;
  CHECK(p25HdrDecode(P25_HDR_GOLDEN, hes, mf, tg) && tg == 10200 && mf == 0 && hes.algId == P25_ALGO_CLEAR);
  uint8_t h[P25_HDR_BYTES];
  memset(h, 0, sizeof(h));
  p25AddSync(h);
  p25NidEncode(h, 0x293, P25_DUID_HDU);
  P25Es clear;
  p25HdrEncode(h, clear, 0, 10200);
  p25AddStatusBits(h, P25_HDR_BYTES * 8);
  CHECK(memcmp(h, P25_HDR_GOLDEN, sizeof(h)) == 0);
}

static void testP25Rs() {
  // RS(24,12,13) corrects up to 6 hex digits
  uint8_t hex[24], orig[24];
  for (int i = 0; i < 12; i++) hex[i] = (uint8_t)((i * 11 + 7) & 0x3F);
  p25RsEncode(hex, 24, 12);
  memcpy(orig, hex, sizeof(hex));
  for (int k = 0; k < 6; k++) hex[k * 4] ^= (uint8_t)(k + 1);
  CHECK(p25RsDecode(hex, 24, 12) == 6 && memcmp(hex, orig, 24) == 0);
  for (int k = 0; k < 8; k++) hex[k * 3] ^= 0x15;
  CHECK(p25RsDecode(hex, 24, 12) < 0 || memcmp(hex, orig, 24) != 0);
}

static void testP25Network() {
  // RF frames -> nine records each -> the assembler -> the same frames for the modem
  P25Lc lc;
  P25Es es;
  p25Ldu1Decode(P25_LDU1_GOLDEN, lc);
  p25Ldu2Decode(P25_LDU2_GOLDEN, es);
  uint8_t recs[18][22];
  int lens[18];
  for (int i = 0; i < 9; i++) lens[i] = p25NetBuildRecord(recs[i], i, false, P25_LDU1_GOLDEN, lc, es, 0x12, 0x34);
  for (int i = 0; i < 9; i++) lens[9 + i] = p25NetBuildRecord(recs[9 + i], i, true, P25_LDU2_GOLDEN, lc, es, 0x12, 0x34);
  static const uint8_t REC62_HEAD[10] = {0x62, 0x02, 0x02, 0x0C, 0x0B, 0x12, 0x64, 0x00, 0x00, 0x80};
  CHECK(lens[0] == 22 && memcmp(recs[0], REC62_HEAD, 10) == 0);
  CHECK(lens[1] == 14 && recs[1][0] == 0x63 && recs[1][13] == 0x02);
  CHECK(lens[2] == 17 && recs[2][0] == 0x64 && recs[2][1] == P25_LCF_GROUP && recs[2][16] == 0x02);
  CHECK(recs[3][0] == 0x65 && recs[3][1] == 0x00 && recs[3][2] == 0x27 && recs[3][3] == 0xD8);   // TG 10200
  CHECK(recs[4][0] == 0x66 && recs[4][1] == 0x2F && recs[4][2] == 0x4D && recs[4][3] == 0xDB);   // 3100123
  CHECK(lens[8] == 16 && recs[8][0] == 0x6A && recs[8][1] == 0x12 && recs[8][2] == 0x34 && recs[8][3] == 0x02);
  CHECK(recs[11][0] == 0x6D && recs[11][1] == 1 && recs[11][3] == 3 && recs[14][0] == 0x70 && recs[14][1] == 0x80);
  CHECK(lens[17] == 16 && recs[17][0] == 0x73);
  uint8_t im[11];
  imbePattern(im, 0, 29, 7);
  CHECK(memcmp(recs[0] + 10, im, 11) == 0);
  for (int i = 0; i < 18; i++) CHECK(p25NetRecordLen(recs[i][0]) == lens[i]);

  P25NetAssembler a;
  a.reset();
  int out = 0;
  for (int i = 0; i < 9; i++) out += a.add(recs[i], lens[i], 0x293);
  CHECK(out == 0 && !a.active());                 // nothing goes out before the first LDU2 is complete
  for (int i = 9; i < 17; i++) out += a.add(recs[i], lens[i], 0x293);
  CHECK(out == 0);
  int n = a.add(recs[17], lens[17], 0x293);
  CHECK(n == 3 && a.active() && a.lc.src == 3100123 && a.lc.dst == 10200);
  CHECK(a.frameLen(0) == P25_HDR_BYTES && memcmp(a.frame(0), P25_HDR_GOLDEN, P25_HDR_BYTES) == 0);
  CHECK(a.frameLen(1) == P25_LDU_BYTES && memcmp(a.frame(1), P25_LDU1_GOLDEN, P25_LDU_BYTES) == 0);
  CHECK(a.frameLen(2) == P25_LDU_BYTES && memcmp(a.frame(2), P25_LDU2_GOLDEN, P25_LDU_BYTES) == 0);
  // next LDU1 with a lost record: the frame still goes out, the gap is filled
  out = 0;
  for (int i = 0; i < 9; i++) if (i != 4) out += a.add(recs[i], lens[i], 0x293);
  CHECK(out == 1 && a.frameLen(0) == P25_LDU_BYTES && a.lostImbe == 1);
  uint8_t end[17];
  CHECK(p25NetBuildEnd(end) == 17 && end[0] == 0x80);
  CHECK(a.add(end, 17, 0x293) == 1 && a.frameLen(0) == P25_TERM_BYTES && memcmp(a.frame(0), P25_TDU_GOLDEN, 18) == 0);
  CHECK(!a.active());

  uint8_t poll[P25_POLL_LEN];
  p25BuildPoll(poll, "pu2tqf");
  CHECK(poll[0] == 0xF0 && memcmp(poll + 1, "PU2TQF    ", 10) == 0);
  p25BuildUnlink(poll, "PU2TQF");
  CHECK(poll[0] == 0xF1 && memcmp(poll + 1, "PU2TQF    ", 10) == 0);
}

static void testNxdnFrames() {
  uint8_t f[NXDN_FRAME_BYTES];
  memcpy(f, NXDN_HDR_GOLDEN, sizeof(f));
  nxdnScramble(f);
  CHECK(nxdnHasSync(f, 0));
  uint8_t lich;
  CHECK(nxdnLichDecode(f, lich) && lich == 0x81);
  CHECK(nxdnLichRfct(lich) == NXDN_RFCT_RDCH && nxdnLichUsc(lich) == NXDN_USC_SACCH_NS && nxdnLichOption(lich) == NXDN_STEAL_FACCH);
  uint8_t sacch[4];
  CHECK(nxdnSacchDecode(f, sacch) && nxdnSacchRan(sacch) == 1 && nxdnSacchStructure(sacch) == NXDN_SR_SINGLE);
  uint8_t raw[12];
  CHECK(nxdnFacch1Decode(f, NXDN_FACCH1_AT1, raw) && nxdnFacch1Decode(f, NXDN_FACCH1_AT2, raw));
  NxdnLayer3 l3;
  memcpy(l3.d, raw, 10);
  CHECK(l3.type() == NXDN_MSG_VCALL && l3.src() == 1001 && l3.dst() == 65000 && l3.group());
  // Errors in the FACCH1: the Viterbi decoder repairs them
  f[14] ^= 0x41; f[20] ^= 0x08;
  CHECK(nxdnFacch1Decode(f, NXDN_FACCH1_AT1, raw) && raw[3] == 0x03 && raw[4] == 0xE9);

  // Radio -> network -> radio
  NxdnRfCall rf;
  rf.reset();
  uint8_t net[NXDN_NET_DATA], net2[NXDN_NET_DATA];
  memcpy(f, NXDN_HDR_GOLDEN, sizeof(f));
  nxdnScramble(f);
  CHECK(rf.process(f, 1, net, net2) == NxdnRfCall::HEADER && rf.src() == 1001 && rf.dst() == 65000);
  CHECK(net[0] == 0x81 && net[5] == NXDN_MSG_VCALL && net[8] == 0x03 && net[9] == 0xE9 && net[10] == 0xFD && net[11] == 0xE8);
  CHECK(rf.process(f, 2, net, net2) == NxdnRfCall::WRONG_RAN);
  NxdnNetCall nc;
  nc.reset();
  uint8_t out[NXDN_FRAME_BYTES], hdr[NXDN_FRAME_BYTES];
  bool made, end;
  CHECK(nc.process(net, 1, out, hdr, made, end) && !made && !end && nc.active());
  CHECK(memcmp(out, NXDN_HDR_GOLDEN, NXDN_FRAME_BYTES) == 0);

  memcpy(f, NXDN_VOICE_GOLDEN, sizeof(f));
  nxdnScramble(f);
  CHECK(rf.process(f, 1, net, net2) == NxdnRfCall::VOICE);
  CHECK(net[0] == nxdnLichMake(NXDN_RFCT_RDCH, NXDN_USC_SACCH_SS, NXDN_STEAL_NONE, false));
  for (int i = 0; i < 12; i++) CHECK(net[5 + i] == (uint8_t)(i * 17 + 5));
  CHECK((net[17] & 0xC0) == ((12 * 17 + 5) & 0xC0));   // 2 x 49 bits end inside byte 12
  CHECK(nc.process(net, 1, out, hdr, made, end) && !made);
  CHECK(memcmp(out, NXDN_VOICE_GOLDEN, NXDN_FRAME_BYTES) == 0);

  // Late entry from the network: a voice frame without a header waits for the SACCH superframe
  NxdnNetCall late;
  late.reset();
  CHECK(!late.process(net, 1, out, hdr, made, end) && !late.active());   // only 1/4 of the VCALL so far

  // Radio late entry: the SACCH superframe of four frames gives the caller
  NxdnRfCall rl;
  rl.reset();
  NxdnLayer3 v;
  static const uint8_t VC[10] = {0x01, 0x00, 0x20, 0x03, 0xE9, 0xFD, 0xE8, 0x00, 0x00, 0x00};
  memcpy(v.d, VC, 10);
  NxdnRfCall::Result r = NxdnRfCall::NONE;
  for (int k = 0; k < 4; k++) {
    uint8_t vf[NXDN_FRAME_BYTES];
    memcpy(vf, NXDN_VOICE_GOLDEN, sizeof(vf));
    nxdnScramble(vf);
    uint8_t part[3] = {0, 0, 0};
    for (int i = 0; i < 18; i++) {
      int bit = k * 18 + i;
      if ((v.d[bit >> 3] >> (7 - (bit & 7))) & 1) part[i >> 3] |= (uint8_t)(0x80 >> (i & 7));
    }
    uint8_t s[4];
    nxdnSacchMake(s, (uint8_t)(3 - k), 1, part);
    nxdnSacchEncode(vf, s);
    r = rl.process(vf, 1, net, net2);
    if (k < 3) CHECK(r == NxdnRfCall::NONE);
  }
  CHECK(r == NxdnRfCall::LATE_HEADER && rl.src() == 1001 && rl.dst() == 65000 && net[0] == 0x81 && net[5] == NXDN_MSG_VCALL);

  // The radio stopped without a trailer: the made-up TX_REL ends the call on the far side
  uint8_t tr[NXDN_NET_DATA];
  rf.trailerNet(tr, 1, 65000);
  CHECK(tr[0] == 0x81 && (tr[5] & 0x3F) == NXDN_MSG_TX_REL && tr[8] == 0x03 && tr[9] == 0xE9 && tr[10] == 0xFD && tr[11] == 0xE8);
  CHECK(memcmp(tr + 5, tr + 19, 12) == 0);
  uint8_t pk[NXDN_PACKET_LEN];
  nxdnBuildData(pk, 1001, 65000, true, tr);
  CHECK(pk[9] == 0x09);                                // group + TX_REL trailer
  CHECK(nc.process(tr, 1, out, hdr, made, end) && end && !nc.active());
  uint8_t back[NXDN_FRAME_BYTES];
  memcpy(back, out, sizeof(back));
  nxdnScramble(back);
  CHECK(rf.process(back, 1, net, net2) == NxdnRfCall::TRAILER);   // the radio would decode it as a trailer
}

static void testNxdnPackets() {
  uint8_t data[NXDN_NET_DATA];
  memset(data, 0, sizeof(data));
  data[0] = 0x81;
  data[5] = NXDN_MSG_VCALL;
  uint8_t pkt[NXDN_PACKET_LEN];
  nxdnBuildData(pkt, 1001, 65000, true, data);
  CHECK(memcmp(pkt, "NXDND", 5) == 0 && pkt[5] == 0x03 && pkt[6] == 0xE9 && pkt[7] == 0xFD && pkt[8] == 0xE8);
  CHECK(pkt[9] == 0x05);                           // group + voice header
  data[5] = NXDN_MSG_TX_REL;
  nxdnBuildData(pkt, 1001, 65000, true, data);
  CHECK(pkt[9] == 0x09);                           // group + trailer
  NxdnPacket p;
  CHECK(nxdnParseData(pkt, NXDN_PACKET_LEN, p) && p.src == 1001 && p.dst == 65000 && p.group && p.data == pkt + 10);
  CHECK(!nxdnParseData(pkt, 42, p));
  uint8_t poll[NXDN_POLL_LEN];
  nxdnBuildPoll(poll, "pu2tqf", 65000);
  CHECK(memcmp(poll, "NXDNPPU2TQF    ", 15) == 0 && poll[15] == 0xFD && poll[16] == 0xE8 && nxdnIsPoll(poll, 17));
  nxdnBuildUnlink(poll, "PU2TQF", 65000);
  CHECK(memcmp(poll, "NXDNU", 5) == 0 && !nxdnIsPoll(poll, 17));
}

// The 144 bits of one IMBE frame on their own (YSF wide mode carries them like this; the web player takes them out):
// the raw coder must give the same bits as the LDU coder, and the YSF voice FR slots sit where MMDVMHost reads them
static void testImbeRawAndYsfVw() {
  for (int n = 0; n < 9; n++) {
    uint8_t im[11], raw[P25_IMBE_RAW_BYTES], back[11], viaLdu[11];
    CHECK(p25ImbeDecode(P25_LDU1_GOLDEN, n, viaLdu) == 0);
    p25ImbeRawEncode(viaLdu, raw);
    CHECK(p25ImbeRawDecode(raw, back) == 0 && memcmp(back, viaLdu, 11) == 0);
    imbePattern(im, n, 29, 7);
    uint8_t f[P25_LDU_BYTES];
    memcpy(f, P25_LDU1_GOLDEN, sizeof(f));
    p25ImbeEncode(f, n, im);                          // the LDU coder still writes what the raw one makes
    CHECK(p25ImbeDecode(f, n, back) == 0 && memcmp(back, im, 11) == 0);
  }
  YsfFich fi;
  memset(&fi, 0, sizeof(fi));
  int at[5];
  CHECK(ysfVoiceFrSlots(fi, at) == 5 && at[0] == YSF_PAYLOAD_OFFSET && at[4] == YSF_PAYLOAD_OFFSET + 72);
  fi.b[1] = 1;                                        // FN 0, FT 1: the data channel first, two voice frames
  CHECK(ysfVoiceFrSlots(fi, at) == 2 && at[0] == YSF_PAYLOAD_OFFSET + 54 && at[1] == YSF_PAYLOAD_OFFSET + 72);
}

static void testHostsAndLogic() {
  TgReflector r;
  CHECK(tgParseHostLine("10200\t3.208.70.26\t41000", r) && r.id == 10200 && strcmp(r.host, "3.208.70.26") == 0 && r.port == 41000);
  CHECK(tgParseHostLine("65000  nxdn.example.org   41400\r", r) && r.id == 65000 && strcmp(r.host, "nxdn.example.org") == 0);
  CHECK(!tgParseHostLine("# comment", r));
  CHECK(!tgParseHostLine("", r));
  CHECK(!tgParseHostLine("70000\thost\t41000", r));
  CHECK(!tgParseHostLine("10\thost", r));
  uint32_t fav[12];
  CHECK(tgFavoritesParse("10200,31672,10200,0,70000, 91", fav, 12) == 3 && fav[0] == 10200 && fav[2] == 91);
  CHECK(mmdvmModeFromName("p25") == MMDVM_MODE_P25 && mmdvmModeFromName("NXDN") == MMDVM_MODE_NXDN);
}

int main() {
  testP25Nid();
  testP25Ldu();
  testP25Rs();
  testP25Network();
  testNxdnFrames();
  testNxdnPackets();
  testImbeRawAndYsfVw();
  testHostsAndLogic();
  printf("p25/nxdn: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
