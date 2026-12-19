#ifndef NXDK_LOW_LEVEL_NV2A_TESTS_INVESTIGATORY_TESTS_TEST_PGRAPH_FLIP_STALL_H
#define NXDK_LOW_LEVEL_NV2A_TESTS_INVESTIGATORY_TESTS_TEST_PGRAPH_FLIP_STALL_H

//! When FLIP_STALL holds the 3D pipeline.
//!
//! This is a measurement. Each case sets the flip counters with SET_FLIP_READ
//! 0, SET_FLIP_WRITE 0 and SET_FLIP_MODULO 3, sends FLIP_INCREMENT_WRITE 0, 1
//! or 2 times, then FLIP_STALL and SET_COLOR_CLEAR_VALUE with a marker. After
//! 50 ms it records whether the stall held: CACHE1 still holding the marker
//! method and NV_PGRAPH_COLORCLEARVALUE not yet showing the marker. It then
//! releases the stall with NV_PGRAPH_INCREMENT READ_3D triggers, as pbkit does
//! at vertical blank, and restores NV_PGRAPH_SURFACE.
//!
//! Candidates: xemu holds while READ_3D == WRITE_3D (only the case with no
//! increment holds); a rule of "no free buffer" holds while
//! (WRITE_3D + 1) % MODULO == READ_3D (only the case with two increments
//! holds; XODK rule 17 tells of the GPU drawing into the buffer on screen).
//!
//! Validates that:
//! 1. PFIFO drains after every case once the read counter has moved.
struct TestPgraphFlipStall {
  static constexpr const char* Name() { return "PGRAPH Flip Stall"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_NV2A_TESTS_INVESTIGATORY_TESTS_TEST_PGRAPH_FLIP_STALL_H
