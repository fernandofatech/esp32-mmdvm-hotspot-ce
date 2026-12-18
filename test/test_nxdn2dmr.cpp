// Host tests for the NXDN <-> DMR streams of the NXDN > DMR and DMR > NXDN cross modes
// (src/mmdvm/nxdn2dmr_codec.*, by PD2EMC, ported to the CE). No test audio needed: random AMBE+2
// frames go DMR -> NXDN -> DMR and must come back bit exact.
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include "src/mmdvm/nxdn2dmr_codec.h"
#include "src/mmdvm/nxdn_codec.h"

static int checks = 0, failures = 0;
#define CHECK(cond) do { checks++; if (!(cond)) { failures++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond); } } while (0)

static uint32_t rng = 12345;
static uint32_t rnd() { rng = rng * 1103515245u + 12345u; return rng >> 7; }
static Ambe49 randomFrame() {
  Ambe49 f;
  f.a = rnd() & 0xFFF;
  f.b = rnd() & 0xFFF;
  f.c = rnd() & 0x1FFFFFF;
  return f;
}

static void testPutGet() {
  uint8_t half[14];
  for (int t = 0; t < 200; t++) {
    memset(half, t & 1 ? 0xFF : 0x00, sizeof(half));
    Ambe49 f0 = randomFrame(), f1 = randomFrame();
    nxdnNetPutAmbe(half, 0, f0);
    nxdnNetPutAmbe(half, 1, f1);
    CHECK(nxdnNetGetAmbe(half, 0) == f0);
    CHECK(nxdnNetGetAmbe(half, 1) == f1);
  }
}

static void testControlRecordsAreNotVoice() {
  uint8_t net[NXDN2DMR_NET];
  Nxdn2DmrUp up;
  up.start(1234567, 91, 1);
  nxdn2dmrControl(net, NXDN_MSG_VCALL, 1234, 65000, 1);
  CHECK(!up.putNet(net));
  nxdn2dmrControl(net, NXDN_MSG_TX_REL, 1234, 65000, 1);
  CHECK(!up.putNet(net));
  CHECK(up.fifo.count == 0);
}

// DMR bursts (built from known frames) -> NXDN records -> DMR bursts -> frames
static void testRoundTrip() {
  const int N = 120;                              // 40 bursts, 30 records
  static Ambe49 sent[N], got[N];
  for (int i = 0; i < N; i++) sent[i] = randomFrame();
  Ysf2DmrUp src;                                  // makes the first DMR bursts
  src.start(1234567, 91, 1);
  Dmr2NxdnDown down;
  down.startCall(1234, 91, 1);
  Nxdn2DmrUp up;
  up.start(1234567, 91, 1);
  Dmr2YsfDown sink;
  sink.start();
  int in = 0, out = 0, records = 0, bursts = 0, bad = 0;
  uint8_t burst[33], net[NXDN2DMR_NET], flags;
  for (int guard = 0; guard < 10000 && out < N; guard++) {
    bool flush = in == N;
    // one step at a time, as the modes run (the FIFOs hold 32 frames)
    if (in < N && src.fifo.count < 6) for (int k = 0; k < 3 && in < N; k++) src.fifo.push(sent[in++]);
    if (src.nextBurst(burst, flags, flush)) { bursts++; bad += down.putBurst(burst); }
    if (down.nextRecord(net, flush)) {
      records++;
      CHECK(nxdnLichUsc(net[0]) == NXDN_USC_SACCH_SS);
      CHECK(up.putNet(net));
    }
    while (up.nextBurst(burst, flags, flush)) bad += sink.putBurst(burst);
    Ambe49 f;
    while (out < N && sink.fifo.pop(f)) got[out++] = f;
  }
  CHECK(bad == 0);
  CHECK(out == N);
  CHECK(records >= N / 4);
  CHECK(bursts >= N / 3);
  int same = 0;
  for (int i = 0; i < N && i < out; i++) same += got[i] == sent[i];
  CHECK(same == N);
  if (same != N) {
    printf("  %d of %d frames came back the same\n", same, N);
  }
}

int main() {
  testPutGet();
  testControlRecordsAreNotVoice();
  testRoundTrip();
  printf("test_nxdn2dmr: %d checks, %d failures\n", checks, failures);
  return failures ? 1 : 0;
}
