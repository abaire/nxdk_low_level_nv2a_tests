#ifndef NXDK_LOW_LEVEL_NV2A_TESTS_TEST_PGRAPH_CTX_VSH_CONSTANTS_H
#define NXDK_LOW_LEVEL_NV2A_TESTS_TEST_PGRAPH_CTX_VSH_CONSTANTS_H

//! Validates that NV2A PGRAPH context loads (`NV_PGRAPH_CHANNEL_CTX_STATUS` =
//! `NV_PGRAPH_CHANNEL_CTX_STATUS_LOADED` / `READ_IN`) restore vertex shader
//! constant registers (`c[0..191]`) from PRAMIN when bit 0 of PRAMIN dword 0
//! (the 3D context flag) is set.
//!
//! Hardware layout: the 192 VSH constants live at `context_base + 0x231C`
//! (`0xC00` bytes total), with each register stored in `(w, z, y, x)` order.
//!
//! Validates that:
//! 1. Loading PRAMIN context A updates both RDI constant banks (`0x17` and
//!    `0xCC`) for `c[96]` to context A's pattern.
//! 2. Writing a distinct pattern to `c[96]` via RDI `0x17` updates bank `0x17`
//!    without modifying bank `0xCC`.
//! 3. Switching `NV_PGRAPH_CHANNEL_CTX_POINTER` to a second PRAMIN context B
//!    and triggering `READ_IN` overwrites the RDI write and loads context B's
//!    `c[96]` into both banks (`0x17` and `0xCC`).
//! 4. Switching `NV_PGRAPH_CHANNEL_CTX_POINTER` back to context A and
//!    triggering `READ_IN` restores context A's `c[96]` into both banks.
struct TestPgraphCtxVshConstants {
  static constexpr const char* Name() {
    return "PGRAPH Context Switch VSH Constants";
  }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_NV2A_TESTS_TEST_PGRAPH_CTX_VSH_CONSTANTS_H
