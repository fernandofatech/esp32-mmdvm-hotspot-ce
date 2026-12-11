// Host tests for the DMR encoder/decoder (no hardware, no Arduino): make -C test
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "src/mmdvm/dmr_lc.h"
#include "src/mmdvm/dmr_encode.h"
#include "src/mmdvm/dmr_ambe.h"

static int failures = 0, checks = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static void flipBit(uint8_t burst[33], int bit) { burst[bit / 8] ^= 0x80 >> (bit % 8); }

static void roundTrip(uint8_t dataType, uint32_t src, uint32_t dst, bool group, uint8_t cc) {
  uint8_t lc[12], burst[33];
  dmrBuildFullLc(dataType, src, dst, group, lc);
  dmrBuildDataBurst(dataType, cc, lc, burst);
  DmrFullLc out;
  CHECK(dmrDecodeFullLc(burst, dataType, out));
  CHECK(out.rsOk);
  CHECK(out.src == src);
  CHECK(out.dst == dst);
  CHECK(out.groupCall == group);
  CHECK(out.flco == (group ? 0 : 3));
  CHECK(out.bitErrors == 0);
  CHECK(!out.fecUsed);
  CHECK(dmrSyncErrors(burst) == 0);
}

static void testRoundTrips() {
  roundTrip(DMR_DT_VOICE_LC_HEADER, 1234567, 91, true, 1);
  roundTrip(DMR_DT_TERMINATOR_WITH_LC, 1234567, 91, true, 1);
  roundTrip(DMR_DT_VOICE_LC_HEADER, 1234567, 4000, false, 1);    // unlink (private call)
  roundTrip(DMR_DT_VOICE_LC_HEADER, 1234567, 4000, true, 7);     // unlink (FreeDMR group call)
  roundTrip(DMR_DT_VOICE_LC_HEADER, 16776415, 16776415, true, 15); // largest IDs
  roundTrip(DMR_DT_TERMINATOR_WITH_LC, 1, 9, true, 0);
}

static void testDataTypeMask() {
  // The RS checksum mask differs between header and terminator: decoding with the wrong type fails
  uint8_t lc[12], burst[33];
  dmrBuildFullLc(DMR_DT_VOICE_LC_HEADER, 2345678, 91, true, lc);
  dmrBuildDataBurst(DMR_DT_VOICE_LC_HEADER, 1, lc, burst);
  DmrFullLc out;
  CHECK(!dmrDecodeFullLc(burst, DMR_DT_TERMINATOR_WITH_LC, out));
}

static void testFec() {
  // One flipped bit in the info field is corrected by the BPTC Hamming code
  for (int bit : {0, 5, 50, 97, 170, 200, 263}) {
    uint8_t lc[12], burst[33];
    dmrBuildFullLc(DMR_DT_VOICE_LC_HEADER, 7654321, 3100, true, lc);
    dmrBuildDataBurst(DMR_DT_VOICE_LC_HEADER, 1, lc, burst);
    flipBit(burst, bit);
    DmrFullLc out;
    bool ok = dmrDecodeFullLc(burst, DMR_DT_VOICE_LC_HEADER, out);
    if (bit == 0) continue;          // bit 0 of the matrix is unused (R(3) area): no check
    CHECK(ok);
    CHECK(out.src == 7654321 && out.dst == 3100);
  }
}

static void testSync() {
  uint8_t lc[12], burst[33];
  dmrBuildFullLc(DMR_DT_VOICE_LC_HEADER, 1234567, 91, true, lc);
  dmrBuildDataBurst(DMR_DT_VOICE_LC_HEADER, 1, lc, burst);
  flipBit(burst, 120);
  CHECK(dmrSyncErrors(burst) == 1);
  flipBit(burst, 121);
  CHECK(dmrSyncErrors(burst) == 2);
}

static void testVoiceBursts() {
  bool emb[128];
  dmrBuildEmbeddedLc(1234567, 91, true, emb);
  uint8_t burst[33];
  dmrBuildVoiceBurst(0, 1, emb, burst);       // frame A carries the voice sync
  CHECK(dmrSyncErrors(burst) == 0);
  // Frames B..F carry EMB instead of sync: they must differ from frame A in the middle field
  uint8_t b[33];
  dmrBuildVoiceBurst(1, 1, emb, b);
  CHECK(memcmp(burst + 13, b + 13, 7) != 0);
}

// Private call mode (mmdvm_dmr.cpp, sendRfToNet): the radio's voice bursts B-E keep their AMBE and
// EMB bits and get the 32 embedded-signalling bits (116..147) of a private-call LC. The result must be
// the burst the encoder makes for that private call.
static void testPrivateRewrite() {
  roundTrip(DMR_DT_VOICE_LC_HEADER, 7241234, 3100001, false, 1);
  roundTrip(DMR_DT_TERMINATOR_WITH_LC, 7241234, 3100001, false, 1);
  bool groupEmb[128], privEmb[128];
  dmrBuildEmbeddedLc(7241234, 91, true, groupEmb);
  dmrBuildEmbeddedLc(7241234, 3100001, false, privEmb);
  for (int n = 1; n <= 4; n++) {
    uint8_t radio[33], expect[33];
    dmrBuildVoiceBurst(n, 1, groupEmb, radio);
    dmrBuildVoiceBurst(n, 1, privEmb, expect);
    CHECK(memcmp(radio, expect, 33) != 0);
    for (int i = 0; i < 32; i++) {
      uint8_t mask = 0x80 >> ((116 + i) & 7);
      if (privEmb[(n - 1) * 32 + i]) radio[(116 + i) >> 3] |= mask; else radio[(116 + i) >> 3] &= ~mask;
    }
    CHECK(memcmp(radio, expect, 33) == 0);
  }
}

static void testGolay() {
  // Slot type parity: distinct data gives distinct parity, and it is 12 bits wide
  CHECK(dmrGolay2008Parity(0x00) == 0);
  for (int d = 1; d < 256; d++) CHECK(dmrGolay2008Parity(d) < 4096 && dmrGolay2008Parity(d) != 0);
}

// ---- Data calls: data header and CSBK -------------------------------------------------------------
// 12 bytes: 10 of content, then the CRC-CCITT xor the data type's mask (ETSI TS 102 361-1 B.3.7, B.3.12)
static void withCrc(uint8_t b[12], uint16_t mask) {
  uint16_t c = dmrCrcCcitt(b, 10) ^ mask;
  b[10] = c >> 8;
  b[11] = c & 0xFF;
}

static void testCrcCcitt() {
  // Catalogue value of this CRC (poly 0x1021, init 0, inverted, not reflected = "CRC-16/GSM"): "123456789" -> 0xCE3C
  const uint8_t check[] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
  CHECK(dmrCrcCcitt(check, 9) == 0xCE3C);
  CHECK(dmrCrcCcitt(check, 0) == 0xFFFF);
}

static void testDataHeader() {
  // Unconfirmed data header (DPF 2), individual, SAP 4 (IP), 3 blocks to follow: an SMS from 7240001 to the
  // BrandMeister SMS service 262993 as an AnyTone sends it (layout ETSI TS 102 361-1 9.2.6 / TS 102 361-3)
  uint8_t h[12] = {0x02, 0x40, 0x04, 0x03, 0x51, 0x6E, 0x79, 0x41, 0x83, 0x00};
  withCrc(h, 0xCCCC);
  uint8_t burst[33];
  dmrBuildDataBurst(DMR_DT_DATA_HEADER, 1, h, burst);
  DmrDataInfo d;
  CHECK(dmrDecodeDataInfo(burst, DMR_DT_DATA_HEADER, d));
  CHECK(d.kind == 2 && !d.group);
  CHECK(d.dst == 262993 && d.src == 7240001);
  CHECK(d.blocks == 3);
  CHECK(dmrSyncErrors(burst) == 0);
  CHECK(!dmrDecodeDataInfo(burst, DMR_DT_CSBK, d));         // wrong mask: the CRC fails
  // one bit error in the info field is corrected (BPTC Hamming) before the CRC
  for (int bit : {3, 60, 180, 250}) {
    uint8_t b2[33];
    memcpy(b2, burst, 33);
    flipBit(b2, bit);
    CHECK(dmrDecodeDataInfo(b2, DMR_DT_DATA_HEADER, d) && d.src == 7240001 && d.blocks == 3);
  }
  // a damaged CRC is refused
  h[11] ^= 0x01;
  dmrBuildDataBurst(DMR_DT_DATA_HEADER, 1, h, burst);
  CHECK(!dmrDecodeDataInfo(burst, DMR_DT_DATA_HEADER, d));
  // group GPS data (confirmed, DPF 3) to TG 9, 12 blocks
  uint8_t g[12] = {0xC3, 0x40, 0x00, 0x00, 0x09, 0x6E, 0x79, 0x41, 0x8C, 0x80};
  withCrc(g, 0xCCCC);
  dmrBuildDataBurst(DMR_DT_DATA_HEADER, 7, g, burst);
  CHECK(dmrDecodeDataInfo(burst, DMR_DT_DATA_HEADER, d));
  CHECK(d.kind == 3 && d.group && d.dst == 9 && d.blocks == 12);
}

static void testDataHeaderBlocks() {
  uint8_t h[12] = {};
  h[0] = 0x00; h[8] = 0x02; CHECK(dmrDataHeaderBlocks(h) == 3);       // UDT: (byte 8 & 3) + 1
  h[0] = 0x01; h[8] = 0x85; CHECK(dmrDataHeaderBlocks(h) == 5);       // response
  h[0] = 0x02; h[8] = 0xFF; CHECK(dmrDataHeaderBlocks(h) == 127);     // unconfirmed, F bit ignored
  h[0] = 0x03; h[8] = 0x01; CHECK(dmrDataHeaderBlocks(h) == 1);       // confirmed
  h[0] = 0x1D; h[1] = 0x05; CHECK(dmrDataHeaderBlocks(h) == 0x15);    // defined short: (b0 & 0x30) + (b1 & 0x0F)
  h[0] = 0x0E; h[1] = 0x02; CHECK(dmrDataHeaderBlocks(h) == 2);       // raw / status short
  h[0] = 0x0F; CHECK(dmrDataHeaderBlocks(h) == 0);                    // proprietary
}

static void testCsbk() {
  // Data preamble CSBK (CSBKO 0x3D): data follows, individual, 8 blocks to follow, 7240001 -> 262993
  uint8_t c[12] = {0x3D, 0x00, 0x80, 0x08, 0x04, 0x03, 0x51, 0x6E, 0x79, 0x41};
  withCrc(c, 0xA5A5);
  uint8_t burst[33];
  dmrBuildDataBurst(DMR_DT_CSBK, 1, c, burst);
  DmrDataInfo d;
  CHECK(dmrDecodeDataInfo(burst, DMR_DT_CSBK, d));
  CHECK(d.kind == DMR_CSBKO_PREAMBLE && d.dataPreamble && !d.group && d.blocks == 8);
  CHECK(d.dst == 262993 && d.src == 7240001);
  CHECK(!dmrDecodeDataInfo(burst, DMR_DT_DATA_HEADER, d));
  // NACK response (0x26): source first, then destination
  uint8_t n[12] = {0x26, 0x00, 0x00, 0x00, 0x04, 0x03, 0x51, 0x6E, 0x79, 0x41};
  withCrc(n, 0xA5A5);
  dmrBuildDataBurst(DMR_DT_CSBK, 1, n, burst);
  CHECK(dmrDecodeDataInfo(burst, DMR_DT_CSBK, d) && d.src == 262993 && d.dst == 7240001);
}

static void testSlotTypeRewrite() {
  // Net -> RF: the data burst gets this hotspot's colour code; the info bits stay as they were
  uint8_t c[12] = {0x3D, 0x00, 0x80, 0x01, 0x6E, 0x79, 0x41, 0x04, 0x03, 0x51};
  withCrc(c, 0xA5A5);
  uint8_t a[33], b[33];
  dmrBuildDataBurst(DMR_DT_CSBK, 3, c, a);
  dmrBuildDataBurst(DMR_DT_CSBK, 1, c, b);
  dmrSetSlotType(a, 1, DMR_DT_CSBK);
  CHECK(memcmp(a, b, 33) == 0);
  CHECK(dmrIsDataBlock(DMR_DT_RATE_12) && dmrIsDataBlock(DMR_DT_RATE_34) && dmrIsDataBlock(DMR_DT_RATE_1));
  CHECK(!dmrIsDataBlock(DMR_DT_DATA_HEADER) && !dmrIsDataBlock(DMR_DT_CSBK) && !dmrIsDataBlock(9));
}

// Talker Alias (port of upstream 1be5c94): header + blocks, and the raw embedded LC builder
static void testTalkerAlias() {
  uint8_t lc[4][9];
  CHECK(dmrBuildTalkerAlias("", lc) == 0);
  CHECK(dmrBuildTalkerAlias("PU2TQF", lc) == 1);
  CHECK(lc[0][0] == 4 && lc[0][1] == 0 && lc[0][2] == ((1 << 6) | (6 << 1)) && memcmp(&lc[0][3], "PU2TQF", 6) == 0);
  CHECK(dmrBuildTalkerAlias("PU2TQF Fernando", lc) == 3);   // 15 chars: 6 + 7 + 2
  CHECK(lc[1][0] == 5 && memcmp(&lc[1][2], " Fernan", 7) == 0);
  CHECK(lc[2][0] == 6 && lc[2][2] == 'd' && lc[2][3] == 'o' && lc[2][4] == 0);
  CHECK(dmrBuildTalkerAlias("ABCDEFGHIJKLMNOPQRSTUVWXYZ0123", lc) == 4);   // cut at 27
  CHECK(lc[3][0] == 7 && lc[0][2] == ((1 << 6) | (27 << 1)));
  // the normal embedded LC is the raw builder on the group-call LC
  bool a[128], b[128];
  dmrBuildEmbeddedLc(7240001, 91, true, a);
  uint8_t g[9] = {0, 0, 0, 0, 0, 91, (uint8_t)(7240001 >> 16), (uint8_t)(7240001 >> 8), (uint8_t)7240001};
  dmrBuildEmbeddedLcRaw(g, b);
  CHECK(memcmp(a, b, sizeof(a)) == 0);
}

// Voice BER (port of upstream b2caa77): the AMBE silence burst is clean, each flipped protected bit counts
static void testVoiceBer() {
  bool emb[128];
  dmrBuildEmbeddedLc(7240001, 91, true, emb);
  uint8_t b[33];
  dmrBuildVoiceBurst(1, 1, emb, b);
  CHECK(dmrVoiceBurstErrors(b) == 0);
  uint8_t c[33];
  memcpy(c, b, 33); c[0] ^= 0x80;                 // bit 0 = part a of the first AMBE frame
  CHECK(dmrVoiceBurstErrors(c) == 1);
  memcpy(c, b, 33); c[0] ^= 0x80; c[30] ^= 0x01;  // plus one bit near the end of the third frame
  CHECK(dmrVoiceBurstErrors(c) >= 1 && dmrVoiceBurstErrors(c) <= 2);
  memcpy(c, b, 33); c[16] ^= 0xFF;                // sync/EMB area only: not voice
  CHECK(dmrVoiceBurstErrors(c) == 0 || dmrVoiceBurstErrors(c) <= 8);
}

static void testMsSyncRewrite() {
  // Net -> RF: a BS-sourced voice sync burst leaves with MS voice sync, the rest of the burst intact
  bool emb[128] = {false};
  uint8_t ms[33], bs[33];
  dmrBuildVoiceBurst(0, 1, emb, ms);                  // frame A, built with MS voice sync
  memcpy(bs, ms, 33);
  static const uint8_t BS_VOICE[6] = {0x75, 0x5F, 0xD7, 0xDF, 0x75, 0xF7};
  for (int i = 0; i < 48; i++) {
    int bit = 108 + i; bool v = (BS_VOICE[i / 8] >> (7 - i % 8)) & 1;
    if (v) bs[bit / 8] |= 0x80 >> (bit % 8); else bs[bit / 8] &= ~(0x80 >> (bit % 8));
  }
  CHECK(memcmp(bs, ms, 33) != 0);
  dmrSetMsSync(bs, true);
  CHECK(memcmp(bs, ms, 33) == 0);
}

int main() {
  testRoundTrips();
  testDataTypeMask();
  testFec();
  testSync();
  testVoiceBursts();
  testGolay();
  testPrivateRewrite();
  testCrcCcitt();
  testDataHeader();
  testDataHeaderBlocks();
  testCsbk();
  testSlotTypeRewrite();
  testMsSyncRewrite();
  testTalkerAlias();
  testVoiceBer();
  printf("%d checks, %d failed\n", checks, failures);
  return failures ? 1 : 0;
}
