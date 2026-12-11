// Host tests for the M17 codec (no hardware, no Arduino): make -C test
// The frame vectors (LSF, LICH + stream frame, interleaver, randomizer) were produced with G4KLX
// MMDVMHost at 9720c7a^ (M17Control / M17Convolution / M17Utils / M17LSF, the last version with M17),
// the CRC and address values are the examples of the M17 specification (2.2).
#include <cstdio>
#include <cstring>
#include <cstdint>
#include "src/mmdvm/m17_codec.h"
#include "src/mmdvm/ysf_codec.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

// ---- MMDVMHost vectors: DST ALL, SRC PU2TQF, TYPE 0x0005, META 10 11 .. 1D ----
static const uint8_t ENC_AB1CD[6] = {
  0x00,0x00,0x00,0x9F,0xDD,0x51};
static const uint8_t ENC_PU2TQF[6] = {
  0x00,0x00,0x27,0x4B,0x50,0x98};
static const uint8_t ENC_M17M17C[6] = {
  0x12,0x02,0xBC,0xCE,0xCA,0xED};
static const uint8_t ENC_HPARROT[6] = {
  0xEE,0x6B,0xA4,0x6D,0xF4,0xB8};
static const uint8_t ENC_PU2TQFH[6] = {
  0x2F,0xAF,0x2F,0x4B,0x50,0x98};
static const uint8_t LSF30[30] = {
  0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x00,0x00,0x27,0x4B,0x50,0x98,0x00,0x05,0x10,0x11,
  0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0x1A,0x1B,0x1C,0x1D,0x5D,0x12};
static const uint8_t LSF_CODED[48] = {
  0x55,0xF7,0xDE,0x49,0x24,0x92,0x49,0x25,0xB6,0xDB,0x6D,0x4C,0x00,0x00,0x0B,0x7B,
  0x58,0x43,0x9D,0xA2,0xC0,0x00,0x0D,0x68,0x78,0x2E,0x38,0xD2,0xED,0x94,0xB5,0x2F,
  0x78,0xCE,0xEC,0x45,0x36,0x31,0x88,0x01,0x70,0xFC,0x71,0xBF,0xCD,0x1D,0x42,0x94};
static const uint8_t LSF_AIR[48] = {
  0x55,0xF7,0x4B,0x2D,0xA8,0x41,0x50,0x5B,0xB8,0xE7,0xF5,0x27,0x59,0x94,0xCC,0xD5,
  0x45,0xC4,0x6A,0xA9,0xF8,0xA7,0x13,0xC6,0xC1,0x0A,0x29,0x57,0x3F,0xF0,0xA4,0x52,
  0x0A,0x02,0x51,0xFB,0xE0,0xB3,0xE9,0x7E,0xCC,0x8F,0xE3,0x58,0x60,0xAC,0x44,0x88};
static const uint8_t STREAM_FN_PAYLOAD[18] = {
  0x00,0x03,0xA0,0xA7,0xAE,0xB5,0xBC,0xC3,0xCA,0xD1,0xD8,0xDF,0xE6,0xED,0xF4,0xFB,
  0x02,0x09};
static const uint8_t STREAM_CODED[48] = {
  0xFF,0x5D,0x50,0x94,0xA2,0x80,0x0C,0x75,0x05,0x16,0x15,0x04,0x0D,0x99,0x00,0x00,
  0x00,0x3B,0xE5,0x6D,0xB8,0xEB,0x90,0xB2,0x60,0x33,0x09,0x25,0xFB,0x25,0x54,0xC3,
  0x17,0x7F,0x48,0x63,0xA9,0x28,0x67,0xF3,0x33,0x95,0xD9,0xFE,0xC3,0x5E,0x6A,0x9B};
static const uint8_t STREAM_AIR[48] = {
  0xFF,0x5D,0x80,0x75,0xF0,0x3E,0x08,0x66,0x24,0xF8,0xAF,0xEA,0x85,0x9D,0x17,0xA9,
  0xDA,0x5D,0x2D,0x19,0x58,0x22,0x60,0x6C,0x9C,0x13,0x41,0xA6,0xD6,0x03,0x8C,0xFE,
  0x29,0x01,0x7D,0x90,0xAA,0x77,0xEB,0x69,0xA1,0x32,0x76,0x7A,0x02,0xBB,0xA5,0x42};

static void testCrc() {
  CHECK(m17Crc(nullptr, 0) == 0xFFFF);                       // spec test vectors
  CHECK(m17Crc((const uint8_t *)"A", 1) == 0x206E);
  CHECK(m17Crc((const uint8_t *)"123456789", 9) == 0x772B);
  uint8_t all[256];
  for (int i = 0; i < 256; i++) all[i] = (uint8_t)i;
  CHECK(m17Crc(all, 256) == 0x1C31);
  CHECK(m17LsfCrcOk(LSF30));
  uint8_t l[30];
  memcpy(l, LSF30, 30);
  l[7] ^= 0x10;
  CHECK(!m17LsfCrcOk(l));
}

static void testAddresses() {
  uint8_t e[6];
  CHECK(m17EncodeCallsign("AB1CD", e) && !memcmp(e, ENC_AB1CD, 6));   // spec example: 0x9FDD51
  CHECK(m17EncodeCallsign("pu2tqf", e) && !memcmp(e, ENC_PU2TQF, 6));
  CHECK(m17EncodeCallsign("M17-M17 C", e) && !memcmp(e, ENC_M17M17C, 6));
  CHECK(m17EncodeCallsign("#PARROT", e) && !memcmp(e, ENC_HPARROT, 6));
  CHECK(m17EncodeCallsign("PU2TQF  H", e) && !memcmp(e, ENC_PU2TQFH, 6));
  CHECK(m17EncodeCallsign("@ALL", e) && e[0] == 0xFF && e[5] == 0xFF);
  CHECK(!m17EncodeCallsign("", e) && !m17EncodeCallsign("   ", e) && !m17EncodeCallsign("TOOLONGCALL", e));
  CHECK(!m17EncodeCallsign("PU2_TQF", e) && !m17EncodeCallsign("#", e) && !m17EncodeCallsign("#TOOLONGXX", e));
  char out[11];
  m17DecodeCallsign(ENC_AB1CD, out);    CHECK(!strcmp(out, "AB1CD"));
  m17DecodeCallsign(ENC_M17M17C, out);  CHECK(!strcmp(out, "M17-M17 C"));
  m17DecodeCallsign(ENC_HPARROT, out);  CHECK(!strcmp(out, "#PARROT"));
  m17DecodeCallsign(ENC_PU2TQFH, out);  CHECK(!strcmp(out, "PU2TQF  H"));
  m17DecodeCallsign(LSF30, out);        CHECK(!strcmp(out, "@ALL"));
  const uint8_t zero[6] = {0}, ext[6] = {0xF4, 0x61, 0x09, 0x00, 0x00, 0x00};
  m17DecodeCallsign(zero, out);         CHECK(out[0] == 0);
  m17DecodeCallsign(ext, out);          CHECK(out[0] == 0);
  // every 9 character text of the alphabet survives the round trip
  const char *samples[] = {"A", "Z9", "PU2TQF/P", ".........", "-/.09AZ ", "M17-XOR B", "W1AW"};
  for (const char *s : samples) {
    char want[11];
    strcpy(want, s);
    int n = strlen(want);
    while (n && want[n - 1] == ' ') want[--n] = 0;     // a decoder never gives trailing spaces
    CHECK(m17EncodeCallsign(s, e));
    m17DecodeCallsign(e, out);
    CHECK(!strcmp(out, want));
  }
  char c[10];
  CHECK(m17ClientCallsign("pu2tqf", 'h', c) && !strcmp(c, "PU2TQF  H"));
  CHECK(m17ClientCallsign("PU2TQF-1", 'H', c) && !strcmp(c, "PU2TQF  H"));
  CHECK(m17ClientCallsign("W1AW", 0, c) && !strcmp(c, "W1AW     "));
  CHECK(!m17ClientCallsign("", 'H', c) && !m17ClientCallsign("N0CALL", 'H', c) && !m17ClientCallsign("PU2#Q", 'H', c));
}

static void testFec() {
  CHECK(ysfGolay24Encode(0x123) == 0x1230AC);                // same Golay(24,12) as MMDVMHost's M17 LICH
  CHECK(ysfGolay24Encode(0xABC) == 0xABC23C);
  // interleaver: the quadratic permutation is its own inverse and a permutation
  static bool seen[368];
  memset(seen, 0, sizeof(seen));
  bool inv = true;
  for (int i = 0; i < 368; i++) { uint16_t p = m17Interleave(i); seen[p] = true; inv = inv && m17Interleave(p) == i; }
  bool perm = true;
  for (int i = 0; i < 368; i++) perm = perm && seen[i];
  CHECK(inv && perm);
  CHECK(m17Interleave(1) == 137 && m17Interleave(2) == 90 && m17Interleave(367) == 47);   // MMDVMHost table
  // conv code: encoder output of MMDVMHost (sync + punctured LSF, before interleaving)
  uint8_t f[48];
  m17EncodeLsfFrame(LSF30, f);
  CHECK(!memcmp(f, LSF_AIR, 48));
  uint8_t coded[46], t[46];
  memcpy(t, LSF_AIR + 2, 46);
  m17Randomize(t);
  m17InterleaveBits(t, coded);
  CHECK(!memcmp(coded, LSF_CODED + 2, 46));                  // the decorrelator + interleaver undo each other
  m17Randomize(t);
  CHECK(!memcmp(t, LSF_AIR + 2, 46));
}

static void flipBits(uint8_t *frame, const int *bits, int n) {
  for (int i = 0; i < n; i++) frame[2 + bits[i] / 8] ^= (uint8_t)(0x80 >> (bits[i] % 8));
}

static void testLsfFrame() {
  uint8_t lsf[30];
  CHECK(m17DecodeLsfFrame(LSF_AIR, lsf) == 0);
  CHECK(!memcmp(lsf, LSF30, 30));
  // errors spread over the frame are corrected and counted
  uint8_t f[48];
  memcpy(f, LSF_AIR, 48);
  const int errs[] = {3, 50, 101, 160, 222, 290, 350};
  flipBits(f, errs, 7);
  int e = m17DecodeLsfFrame(f, lsf);
  CHECK(e == 7);
  CHECK(!memcmp(lsf, LSF30, 30));
  // too many errors: the CRC catches it
  for (int i = 0; i < 368; i += 3) f[2 + i / 8] ^= (uint8_t)(0x80 >> (i % 8));
  CHECK(m17DecodeLsfFrame(f, lsf) == -1);
  // build: TYPE, META, CRC
  uint8_t dst[6], src[6], meta[14], l2[30];
  m17EncodeCallsign("@ALL", dst);
  m17EncodeCallsign("PU2TQF", src);
  for (int i = 0; i < 14; i++) meta[i] = (uint8_t)(0x10 + i);
  m17LsfBuild(l2, dst, src, M17_TYPE_VOICE, meta);
  CHECK(!memcmp(l2, LSF30, 30));
  CHECK(m17LsfType(l2) == 0x0005 && m17TypeIsStream(0x0005) && !m17TypeIsStream(0x0004) && !m17TypeIsEncrypted(0x0005));
  CHECK(m17TypeIsEncrypted(0x000D) && m17TypeIsStream(0x2000) && !m17TypeIsStream(0xF000) && !m17TypeIsEncrypted(0x2200));
}

static void testStreamFrame() {
  uint8_t f[48];
  m17EncodeStreamFrame(LSF30, 2, 0x0003, STREAM_FN_PAYLOAD + 2, f);
  CHECK(!memcmp(f, STREAM_AIR, 48));
  uint8_t coded[46], t[46];
  memcpy(t, STREAM_AIR + 2, 46);
  m17Randomize(t);
  m17InterleaveBits(t, coded);
  CHECK(!memcmp(coded, STREAM_CODED + 2, 46));               // LICH Golay words + punctured FN/payload
  M17StreamFrame s;
  m17DecodeStreamFrame(STREAM_AIR, s);
  CHECK(s.lichOk && s.lichCount == 2 && s.fn == 3 && s.errors == 0);
  CHECK(!memcmp(s.lich, LSF30 + 10, 5));
  CHECK(!memcmp(s.payload, STREAM_FN_PAYLOAD + 2, 16));
  // errors in the LICH (Golay, up to 3 per word) and in the payload (Viterbi)
  memcpy(f, STREAM_AIR, 48);
  int errs[8];
  for (int i = 0; i < 8; i++) errs[i] = 0;
  // positions on air of bits 0, 1 (word 0), 30 (word 1), 100, 170, 240, 300, 360 (payload)
  const int at[8] = {0, 1, 30, 100, 170, 240, 300, 360};
  for (int i = 0; i < 8; i++) errs[i] = m17Interleave(at[i]);
  flipBits(f, errs, 8);
  m17DecodeStreamFrame(f, s);
  CHECK(s.lichOk && s.lichCount == 2 && s.fn == 3 && s.errors == 5);
  CHECK(!memcmp(s.payload, STREAM_FN_PAYLOAD + 2, 16));
  // the last-frame bit goes through
  uint8_t p[16];
  memset(p, 0x5A, 16);
  m17EncodeStreamFrame(LSF30, 5, 0x8123, p, f);
  m17DecodeStreamFrame(f, s);
  CHECK(s.lichOk && s.lichCount == 5 && s.fn == 0x8123 && !memcmp(s.payload, p, 16));
  // late entry: six LICH fragments give the whole LSF back
  M17LichCollector c;
  c.reset();
  bool done = false;
  for (int n = 3; n < 9; n++) {
    m17EncodeStreamFrame(LSF30, n % 6, (uint16_t)n, p, f);
    m17DecodeStreamFrame(f, s);
    CHECK(!done);
    done = c.add(s.lich);
  }
  CHECK(done && !memcmp(c.lsf, LSF30, 30));
  uint8_t eot[48];
  m17EotFrame(eot);
  CHECK(eot[0] == 0x55 && eot[1] == 0x5D && eot[46] == 0x55 && eot[47] == 0x5D);
}

static void testNetwork() {
  uint8_t me[6];
  m17EncodeCallsign("PU2TQF  H", me);
  uint8_t b[64];
  m17BuildConn(b, me, 'C');
  CHECK(!memcmp(b, "CONN", 4) && !memcmp(b + 4, ENC_PU2TQFH, 6) && b[10] == 'C');
  m17BuildPong(b, me);
  CHECK(!memcmp(b, "PONG", 4) && !memcmp(b + 4, ENC_PU2TQFH, 6));
  m17BuildDisc(b, me);
  CHECK(!memcmp(b, "DISC", 4) && m17PacketType(b, 10) == M17K_DISC && m17PacketType(b, 4) == M17K_DISC_ACK);
  CHECK(m17PacketType((const uint8_t *)"ACKN", 4) == M17K_ACKN && m17PacketType((const uint8_t *)"NACK", 4) == M17K_NACK);
  CHECK(m17PacketType((const uint8_t *)"PINGabcdef", 10) == M17K_PING && m17PacketType((const uint8_t *)"PING", 4) == M17K_NONE);
  CHECK(m17PacketType((const uint8_t *)"XYZW", 4) == M17K_NONE && m17PacketType((const uint8_t *)"AC", 2) == M17K_NONE);
  m17BuildStream(b, 0xBEEF, LSF30, 0x8007, STREAM_FN_PAYLOAD + 2);
  CHECK(!memcmp(b, "M17 ", 4) && b[4] == 0xBE && b[5] == 0xEF && !memcmp(b + 6, LSF30, 28));
  CHECK(b[34] == 0x80 && b[35] == 0x07 && !memcmp(b + 36, STREAM_FN_PAYLOAD + 2, 16));
  CHECK(m17Crc(b, 54) == 0);                                 // CRC over 52 bytes, high byte first (mrefd)
  M17NetStream s;
  CHECK(m17ParseStream(b, 54, s) && s.crcOk && s.streamId == 0xBEEF && s.fn == 0x8007 && s.lsd == b + 6 && s.payload == b + 36);
  b[40] ^= 1;
  CHECK(m17ParseStream(b, 54, s) && !s.crcOk);
  CHECK(!m17ParseStream(b, 53, s));
}

static void testHostList() {
  M17Reflector r;
  CHECK(m17ParseHostLine("M17-070\txlx.dstar.com.br\t\t17000", r));
  CHECK(!strcmp(r.name, "M17-070") && !strcmp(r.host, "xlx.dstar.com.br") && r.port == 17000);
  CHECK(m17ParseHostLine("M17-010\tm17.goip.de\t17002", r) && r.port == 17002);
  CHECK(m17ParseHostLine("M17-XOR 1.2.3.4", r) && r.port == 17000);
  CHECK(!m17ParseHostLine("# M17_Hosts.txt", r) && !m17ParseHostLine("", r) && !m17ParseHostLine("M17-ABCD host 1", r));
  CHECK(!m17ParseHostLine("XLX123\thost\t1", r) || !strcmp(r.name, "M17-XLX"));   // name check only
  char n[8];
  CHECK(m17NormaliseReflector("xor", n) && !strcmp(n, "M17-XOR"));
  CHECK(m17NormaliseReflector("M17XOR", n) && !strcmp(n, "M17-XOR"));
  CHECK(m17NormaliseReflector("m17-070", n) && !strcmp(n, "M17-070"));
  CHECK(m17NormaliseReflector("M17-M17", n) && !strcmp(n, "M17-M17"));
  CHECK(!m17NormaliseReflector("M17-AB", n) && !m17NormaliseReflector("M17-ABCD", n) && !m17NormaliseReflector("M1#", n));
}

int main() {
  testCrc();
  testAddresses();
  testFec();
  testLsfFrame();
  testStreamFrame();
  testNetwork();
  testHostList();
  printf("test_m17: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
