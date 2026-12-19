#include "test_pgraph_flip_stall.h"

#include <pbkit/pbkit.h>
#include <windows.h>

#include "pfifo_tests/pfifo_test_common.h"
#include "pushbuffer.h"
#include "test_log.h"

using namespace PBKitPlusPlus;

namespace {

constexpr uint32_t kPgraphSurface = 0x00400710;
constexpr uint32_t kPgraphColorClearValue = 0x0040186C;
constexpr uint32_t kModulo = 3;
constexpr DWORD kHoldWatchMs = 50;

//! NV_PGRAPH_SURFACE's flip counters as READ, WRITE, MODULO: xemu places
//! them at bits 26:24, 22:20 and 30:28, Xermu at 2:0, 6:4 and 10:8.
uint32_t XemuCounters(uint32_t s) {
  return ((s >> 24) & 7) << 8 | ((s >> 20) & 7) << 4 | ((s >> 28) & 7);
}
uint32_t LowCounters(uint32_t s) {
  return (s & 7) << 8 | ((s >> 4) & 7) << 4 | ((s >> 8) & 7);
}

bool Cache1Empty() {
  return VIDEOREG(NV_PFIFO_CACHE1_DMA_GET) ==
             VIDEOREG(NV_PFIFO_CACHE1_DMA_PUT) &&
         (VIDEOREG(NV_PFIFO_CACHE1_STATUS) &
          NV_PFIFO_CACHE1_STATUS_LOW_MARK_EMPTY);
}

}  // namespace

bool TestPgraphFlipStall::Test() {
  // Let pbkit's own pending flips complete first.
  for (int i = 0; i < 3; ++i) {
    pb_wait_for_vbl();
  }
  if (!PreparePfifoIdle()) {
    TEST_FAIL("PFIFO did not idle; nothing was sent.");
    return false;
  }
  const uint32_t saved_surface = VIDEOREG(kPgraphSurface);

  bool ok = true;
  for (uint32_t increments = 0; increments < kModulo; ++increments) {
    const uint32_t marker = 0x5A5A0000 | increments;
    Pushbuffer::Begin();
    Pushbuffer::Push(NV097_SET_FLIP_READ, 0);
    Pushbuffer::Push(NV097_SET_FLIP_WRITE, 0);
    Pushbuffer::Push(NV097_SET_FLIP_MODULO, kModulo);
    for (uint32_t i = 0; i < increments; ++i) {
      Pushbuffer::Push(NV097_FLIP_INCREMENT_WRITE, 0);
    }
    Pushbuffer::Push(NV097_FLIP_STALL, 0);
    Pushbuffer::Push(NV097_SET_COLOR_CLEAR_VALUE, marker);
    Pushbuffer::End();

    const DWORD start = GetTickCount();
    while (GetTickCount() - start < kHoldWatchMs) {
    }
    const uint32_t surface = VIDEOREG(kPgraphSurface);
    const bool cache1_held = !Cache1Empty();
    const bool marker_seen = VIDEOREG(kPgraphColorClearValue) == marker;

    uint32_t triggers = 0;
    while (!Cache1Empty() && triggers < kModulo) {
      VIDEOREG(NV_PGRAPH_INCREMENT) |= NV_PGRAPH_INCREMENT_READ_3D_TRIGGER;
      ++triggers;
      const DWORD t = GetTickCount();
      while (GetTickCount() - t < 10 && !Cache1Empty()) {
      }
    }
    bool drained = WaitForPfifoDrained(1000);
    bool restored_to_drain = false;
    if (!drained) {
      // Whatever the counters' layout, pbkit's own values were not stalled.
      VIDEOREG(kPgraphSurface) = saved_surface;
      drained = WaitForPfifoDrained(1000);
      restored_to_drain = drained;
    }
    const bool marker_after = VIDEOREG(kPgraphColorClearValue) == marker;

    // The counters as the methods set them: READ 0, WRITE = increments.
    const uint32_t w = increments, r = 0;
    const bool xemu_holds = w == r;
    const bool no_free_buffer_holds = (w + 1) % kModulo == r;
    TEST_INFO_EX(
        TestFields("increments", increments, "surface", Hex32(surface),
                   "xemu_layout_rwm", Hex32(XemuCounters(surface)),
                   "low_layout_rwm", Hex32(LowCounters(surface)), "cache1_held",
                   static_cast<uint32_t>(cache1_held), "marker_seen",
                   static_cast<uint32_t>(marker_seen), "read_triggers",
                   triggers, "restored_to_drain",
                   static_cast<uint32_t>(restored_to_drain),
                   "marker_after_release", static_cast<uint32_t>(marker_after),
                   "xemu_predicts_hold", static_cast<uint32_t>(xemu_holds),
                   "no_free_buffer_predicts_hold",
                   static_cast<uint32_t>(no_free_buffer_holds)),
        "%u increment(s) (READ 0, WRITE %u, MODULO 3): read==write predicts "
        "hold %d, no-free-buffer predicts hold %d; measured CACHE1 held %d, "
        "marker seen %d, SURFACE %08X, %u READ trigger(s), drained only "
        "after restoring SURFACE %d, marker after %d.",
        increments, w, xemu_holds, no_free_buffer_holds, cache1_held,
        marker_seen, surface, triggers, restored_to_drain, marker_after);
    if (!drained) {
      TEST_FAIL("%u increment(s): PFIFO did not drain after %u READ triggers.",
                increments, triggers);
      ok = false;
      break;
    }
  }

  VIDEOREG(kPgraphSurface) = saved_surface;
  if (ok) {
    Pushbuffer::Flush();  // waits for an idle GPU: skipped when still stalled
  }
  return ok;
}
