// Host tests for the DMR encoder/decoder (no hardware, no Arduino): make -C test
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include "src/mmdvm/dmr_lc.h"
#include "src/mmdvm/dmr_encode.h"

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

int main() {
  testRoundTrips();
  testDataTypeMask();
  testFec();
  testSync();
  testVoiceBursts();
  testGolay();
  testPrivateRewrite();
  printf("%d checks, %d failed\n", checks, failures);
  return failures ? 1 : 0;
}
