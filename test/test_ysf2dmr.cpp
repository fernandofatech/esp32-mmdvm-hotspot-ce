// Host tests for the C4FM > DMR cross mode (no hardware, no Arduino): make -C test
// The golden values were produced with G4KLX / CA6JAU YSF2DMR (MMDVM_CM, ModeConv.cpp): its PRNG table,
// its YSF silence frame and one speech frame converted by it. During development the converter was also
// compared with ModeConv on 2000 random frames in both directions, bit for bit.
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include "src/mmdvm/ysf2dmr_codec.h"
#include "src/mmdvm/ysf_codec.h"
#include "src/mmdvm/dmr_lc.h"
#include "src/mmdvm/dmr_encode.h"
#include "src/mmdvm/mmdvm_mode_logic.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static uint32_t rnd() { static uint32_t s = 12345; s = s * 1103515245u + 12345u; return s >> 8; }
static Ambe49 randomAmbe() { Ambe49 f; f.a = rnd() & 0xFFF; f.b = rnd() & 0xFFF; f.c = rnd() & 0x1FFFFFF; return f; }
static void flip(uint8_t *p, int bit) { p[bit >> 3] ^= (uint8_t)(0x80 >> (bit & 7)); }

static void testPrng() {
  // First, second and last entries of the PRNG_TABLE of ModeConv.cpp (>> 1, the 23 bits used)
  CHECK(ambePrng23(0) == 0x216623);
  CHECK(ambePrng23(1) == 0x0CEB7F);
  CHECK(ambePrng23(4095) == 0x059F84);
}

static void testGolden() {
  // DMR AMBE+2 silence converted to YSF: the YSF_SILENCE frame of ModeConv.cpp
  static const uint8_t YSF_SILENCE[13] = {0x7B, 0xB2, 0x8E, 0x43, 0x36, 0xE4, 0xA2, 0x39, 0x78, 0x49, 0x33, 0x68, 0x33};
  uint8_t v[13];
  ysfVchSilence(v);
  CHECK(memcmp(v, YSF_SILENCE, 13) == 0);
  Ambe49 s;
  CHECK(ysfVchDecode(YSF_SILENCE, s) == 0);
  uint8_t d[9];
  dmrAmbeEncode(s, d);
  CHECK(memcmp(d, DMR_AMBE_SILENCE, 9) == 0);
  // One speech frame: our YSF VCH, and the DMR frame ModeConv made from it
  Ambe49 f; f.a = 0xA5C; f.b = 0x3F1; f.c = 0x1234567;
  static const uint8_t VCH[13] = {0x1D, 0xFE, 0x15, 0x71, 0x1C, 0x5C, 0x3B, 0xA1, 0xB5, 0x08, 0x3B, 0xF1, 0xBF};
  static const uint8_t DMR[9] = {0xF5, 0xA1, 0x68, 0x0F, 0x8D, 0x03, 0xD4, 0xA5, 0xD5};
  ysfVchEncode(f, v);
  CHECK(memcmp(v, VCH, 13) == 0);
  dmrAmbeEncode(f, d);
  CHECK(memcmp(d, DMR, 9) == 0);
}

static void testFrameRoundTrip() {
  int okYsf = 0, okDmr = 0;
  for (int t = 0; t < 500; t++) {
    Ambe49 f = randomAmbe(), g;
    uint8_t v[13], d[9];
    ysfVchEncode(f, v);
    ysfVchDecode(v, g);
    if (g == f) okYsf++;
    dmrAmbeEncode(f, d);
    if (dmrAmbeDecode(d, g) && g == f) okDmr++;
  }
  CHECK(okYsf == 500);
  CHECK(okDmr == 500);
  // FEC: YSF majority vote fixes one bad copy of every protected bit
  Ambe49 f = randomAmbe(), g;
  uint8_t v[13];
  ysfVchEncode(f, v);
  // flip the on-air bit that carries copy 0 of each of the 27 protected bits (de-interleaved bit 3i)
  for (int i = 0; i < 27; i++) { int k = 3 * i; flip(v, (k % 26) * 4 + k / 26); }
  CHECK(ysfVchDecode(v, g) == 27);
  CHECK(g == f);
  // DMR: Golay corrects 3 errors in a and 3 in b
  uint8_t d[9];
  dmrAmbeEncode(f, d);
  flip(d, 0); flip(d, 4); flip(d, 1);       // a (positions 0, 4, 1)
  flip(d, 25); flip(d, 29); flip(d, 2);     // b (positions 25, 29, 2)
  CHECK(dmrAmbeDecode(d, g));
  CHECK(g == f);
}

static void testBurstAndFramePlacement() {
  uint8_t a[3][9], b[3][9], burst[33];
  memset(burst, 0x5A, sizeof(burst));
  for (int k = 0; k < 3; k++) for (int i = 0; i < 9; i++) a[k][i] = (uint8_t)rnd();
  dmrBurstPutVoice(burst, a);
  dmrBurstGetVoice(burst, b);
  CHECK(memcmp(a, b, sizeof(a)) == 0);
  // the 48 bits in the middle are left alone (sync / EMB)
  CHECK((burst[13] & 0x0F) == (0x5A & 0x0F) && burst[14] == 0x5A && burst[18] == 0x5A && (burst[19] & 0xF0) == (0x5A & 0xF0));
  // same as the voice dmrBuildVoiceBurstWith puts in a burst
  bool emb[128];
  dmrBuildEmbeddedLc(1234567, 91, true, emb);
  uint8_t voice[27];
  memcpy(voice, a, 27);
  dmrBuildVoiceBurstWith(2, 1, emb, voice, burst);
  dmrBurstGetVoice(burst, b);
  CHECK(memcmp(a, b, sizeof(a)) == 0);
  // YSF: the 5 VCH sit after the 5-byte data channel of each 18-byte block
  uint8_t frame[120], vin[5][13], vout[5][13];
  memset(frame, 0, sizeof(frame));
  for (int j = 0; j < 5; j++) for (int i = 0; i < 13; i++) vin[j][i] = (uint8_t)rnd();
  ysfDnPutVoice(frame, vin);
  ysfDnGetVoice(frame, vout);
  CHECK(memcmp(vin, vout, sizeof(vin)) == 0);
  CHECK(frame[30] == 0 && frame[35] == vin[0][0] && frame[53] == vin[1][0] && frame[107] == vin[4][0]);
}

static void testYsfFrames() {
  uint8_t f[120];
  YsfFich fich;
  ysf2dmrBuildHeader(f, false, "PU2ABC", "", false);
  CHECK(memcmp(f, YSF_SYNC, 5) == 0);
  CHECK(ysfFichDecode(f, fich));
  CHECK(fich.fi() == YSF_FI_HEADER && fich.dt() == YSF_DT_VD2 && fich.cs() == 2 && fich.cm() == YSF_CM_GROUP1);
  CHECK(fich.ft() == 6 && fich.fn() == 0 && fich.voip() && fich.mr() == YSF_MR_BUSY && !fich.dev());
  char src[11], dst[11];
  CHECK(ysfHeaderCallsigns(f, src, dst));
  CHECK(strcmp(src, "PU2ABC") == 0 && strcmp(dst, "**********") == 0);
  ysf2dmrBuildHeader(f, true, "1234567", "ALL", true);
  CHECK(ysfFichDecode(f, fich) && fich.fi() == YSF_FI_TERMINATOR && fich.dev());
  CHECK(ysfHeaderCallsigns(f, src, dst) && strcmp(src, "1234567") == 0 && strcmp(dst, "ALL") == 0);

  uint8_t vin[5][13], vout[5][13];
  for (int j = 0; j < 5; j++) ysfVchEncode(randomAmbe(), vin[j]);
  for (uint8_t fn = 0; fn <= 6; fn++) {
    ysf2dmrBuildVoice(f, fn, "PU2ABC", "", "TG 91", vin, false);
    CHECK(ysfFichDecode(f, fich) && fich.fi() == YSF_FI_COMMS && fich.fn() == fn && fich.dt() == YSF_DT_VD2);
    uint8_t dch[10];
    CHECK(ysfVd2Decode(f, dch));
    char s[11];
    ysfFieldToString(dch, s);
    if (fn == 0) CHECK(strcmp(s, "**********") == 0);
    if (fn == 1) CHECK(strcmp(s, "PU2ABC") == 0);
    if (fn == 2) CHECK(strcmp(s, "TG 91") == 0);
    if (fn == 3 || fn == 4) CHECK(s[0] == 0);
    if (fn == 5) CHECK(memcmp(dch, "     *****", 10) == 0);        // Rem 3/4 and DT1, as YSF2DMR sends them
    if (fn == 6) CHECK(dch[0] == 1 && dch[1] == 34 && dch[2] == 97 && dch[9] == 0);
    ysfDnGetVoice(f, vout);
    CHECK(memcmp(vin, vout, sizeof(vin)) == 0);     // the data channel did not touch the voice
  }
}

// YSF DN frames -> DMR bursts -> YSF DN frames: the speech frames come back unchanged and in order
static void testStreamRoundTrip() {
  const int FRAMES = 23;                         // 115 speech frames: not a multiple of 3 nor of 6 x 3
  Ambe49 sent[FRAMES * 5];
  Ysf2DmrUp up;
  up.start(1234567, 91, 1);
  Dmr2YsfDown down;
  down.start();
  Ambe49 back[400];
  int nBack = 0, bursts = 0, lastN = -1;
  bool numberingOk = true, lcOk = true;
  auto drainDown = [&](bool flush) {
    uint8_t vch[5][13], fn;
    while (down.nextFrame(vch, fn, flush))
      for (int j = 0; j < 5; j++) { Ambe49 g; ysfVchDecode(vch[j], g); if (nBack < 400) back[nBack++] = g; }
  };
  auto takeBurst = [&](const uint8_t *burst, uint8_t flags) {
    int n = flags == 0x10 ? 0 : flags;
    if (n != (lastN + 1) % 6) numberingOk = false;
    lastN = n;
    if (n == 0 && dmrSyncErrors(burst) != 0) lcOk = false;   // frame A: a clean MS voice sync
    bursts++;
    down.putBurst(burst);
    drainDown(false);
  };
  for (int t = 0; t < FRAMES; t++) {
    uint8_t frame[120], vch[5][13];
    memset(frame, 0, sizeof(frame));
    for (int j = 0; j < 5; j++) { sent[t * 5 + j] = randomAmbe(); ysfVchEncode(sent[t * 5 + j], vch[j]); }
    ysf2dmrBuildVoice(frame, (uint8_t)(t % 7), "PU2ABC", "", "TG 91", vch, false);
    up.putFrame(frame);
    uint8_t burst[33], flags;
    while (up.nextBurst(burst, flags, false)) takeBurst(burst, flags);
  }
  uint8_t burst[33], flags;
  while (up.nextBurst(burst, flags, true)) takeBurst(burst, flags);
  drainDown(true);
  CHECK(numberingOk && lcOk);
  CHECK(bursts % 6 == 0);                        // the superframe was finished with silence
  CHECK(up.n == 0 && up.fifo.count == 0);
  CHECK(bursts * 3 >= FRAMES * 5 && bursts * 3 < FRAMES * 5 + 18);
  bool same = nBack >= FRAMES * 5;
  for (int i = 0; same && i < FRAMES * 5; i++) same = back[i] == sent[i];
  CHECK(same);
  Ambe49 sil = ambeSilence();
  bool tailSilent = true;
  for (int i = FRAMES * 5; i < nBack; i++) tailSilent = tailSilent && back[i] == sil;
  CHECK(tailSilent);
  CHECK(nBack % 5 == 0);
}

// The embedded LC of the bursts names the right source and talkgroup (decoded as the DMR task does)
static void testEmbeddedLc() {
  Ysf2DmrUp up;
  up.start(7240001, 72401, 1);
  uint8_t frame[120];
  uint8_t vch[5][13];
  for (int j = 0; j < 5; j++) ysfVchSilence(vch[j]);
  ysf2dmrBuildVoice(frame, 0, "PU2ABC", "", "TG 72401", vch, false);
  bool emb[128];
  dmrBuildEmbeddedLc(7240001, 72401, true, emb);
  int seen = 0;
  for (int t = 0; t < 8; t++) {
    up.putFrame(frame);
    uint8_t burst[33], flags;
    while (up.nextBurst(burst, flags, false)) {
      if (flags >= 1 && flags <= 4) {          // B-E carry the LC fragments
        bool okFrag = true;
        for (int i = 0; i < 32; i++)
          okFrag = okFrag && (((burst[(116 + i) >> 3] >> (7 - ((116 + i) & 7))) & 1) == emb[(flags - 1) * 32 + i]);
        CHECK(okFrag);
        seen++;
      }
    }
  }
  CHECK(seen >= 4);
}

static void testModeLogic() {
  CHECK(mmdvmModeFromName("ysf2dmr") == MMDVM_MODE_YSF2DMR);
  CHECK(mmdvmModeFromName("C4FM > DMR") == MMDVM_MODE_YSF2DMR);
  CHECK(mmdvmModeFromName("c4fm") == MMDVM_MODE_YSF);
  CHECK(strcmp(mmdvmModeKey(MMDVM_MODE_YSF2DMR), "ysf2dmr") == 0);
  CHECK(strcmp(mmdvmModeName(MMDVM_MODE_YSF2DMR), "C4FM > DMR") == 0);
  CHECK(mmdvmModemMode(MMDVM_MODE_YSF2DMR) == MMDVM_MODE_YSF && mmdvmModemMode(MMDVM_MODE_DMR) == MMDVM_MODE_DMR);
  // The modem gets the YSF enable bit and the YSF state, never the cross mode's own bit
  MmdvmConfigInput in;
  in.mode = MMDVM_MODE_YSF2DMR;
  uint8_t c[23];
  mmdvmBuildConfig(in, c);
  CHECK(c[1] == 0x04 && c[3] == MMDVM_MODE_YSF);
  // Boot: kept when implemented
  uint16_t impl = mmdvmModeBit(MMDVM_MODE_DMR) | mmdvmModeBit(MMDVM_MODE_YSF) | mmdvmModeBit(MMDVM_MODE_YSF2DMR);
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_YSF2DMR, true, impl) == MMDVM_MODE_YSF2DMR);
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_YSF2DMR, true, impl & ~mmdvmModeBit(MMDVM_MODE_YSF2DMR)) == MMDVM_MODE_DMR);
  // The cross mode's own bit is outside the SET_CONFIG byte and never collides with a modem bit:
  // 0x40 is M17 in MMDVM_HS (C4FM > DMR used it before, so choosing it switched M17 on in the modem)
  CHECK((mmdvmModeBit(MMDVM_MODE_YSF2DMR) & 0xFF) == 0);
  for (uint8_t m = 1; m < MMDVM_MODE_COUNT; m++)
    for (uint8_t o = m + 1; o < MMDVM_MODE_COUNT; o++) CHECK(!(mmdvmModeBit(m) & mmdvmModeBit(o)));
  for (uint8_t m = 1; m < MMDVM_MODE_COUNT; m++) CHECK(!(mmdvmModeBit(m) & MMDVM_POCSAG_BIT));
  in.pocsag = true;
  mmdvmBuildConfig(in, c);
  CHECK(c[1] == (0x04 | 0x20) && !(c[1] & 0x40));
  // M17: SET_CONFIG bit 0x40, state 7, level in byte 21; the status reply reports it as 0x80
  MmdvmConfigInput m;
  m.mode = MMDVM_MODE_M17;
  m.globalLevel = 100;
  m.m17Level = 77;
  mmdvmBuildConfig(m, c);
  CHECK(c[1] == 0x40 && c[3] == 7 && c[21] == 77);
  m.m17Level = 0;
  mmdvmBuildConfig(m, c);
  CHECK(c[21] == 100);
  CHECK(mmdvmModeBit(MMDVM_MODE_M17) == 0x40 && mmdvmStatusModeBit(MMDVM_MODE_M17) == 0x80);
  CHECK(mmdvmStatusModeBit(MMDVM_MODE_YSF) == 0x04 && mmdvmStatusModeBit(mmdvmModemMode(MMDVM_MODE_YSF2DMR)) == 0x04);
  CHECK(mmdvmModeFromName("M17") == MMDVM_MODE_M17 && strcmp(mmdvmModeKey(MMDVM_MODE_M17), "m17") == 0);
  CHECK(mmdvmModemMode(MMDVM_MODE_M17) == MMDVM_MODE_M17);
  impl |= mmdvmModeBit(MMDVM_MODE_M17);
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_M17, true, impl) == MMDVM_MODE_M17);
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_M17, true, impl & ~0x40) == MMDVM_MODE_DMR);
  CHECK(mmdvmChooseBootMode(MMDVM_MODE_YSF2DMR, true, impl & ~0x40) == MMDVM_MODE_YSF2DMR);
  CHECK(ysf2dmrValidTg(91) && ysf2dmrValidTg(72401) && !ysf2dmrValidTg(0) && !ysf2dmrValidTg(4000) &&
        !ysf2dmrValidTg(9990) && !ysf2dmrValidTg(16776416));
}

int main() {
  testPrng();
  testGolden();
  testFrameRoundTrip();
  testBurstAndFramePlacement();
  testYsfFrames();
  testStreamRoundTrip();
  testEmbeddedLc();
  testModeLogic();
  printf("test_ysf2dmr: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
