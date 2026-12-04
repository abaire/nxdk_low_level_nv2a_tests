#ifndef NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_RSQ_H
#define NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_RSQ_H

//! Probes the bit-exact rounding and approximation of the NV2A vertex shader
//! RSQ instruction on finite normal inputs.
//!
//! Records hardware outputs against precomputed IEEE-754 `rn`, `rz`, and
//! `rz - 1 ulp` of `1 / sqrt(|x|)` across:
//! 1. Exact power-of-four squares (0.25, 1.0, 4.0, 16.0) and non-power-of-two
//!    exact squares (9.0).
//! 2. Values just above 1.0 (`1.0 + {1, 2, 4} ulps`) and across both even and
//!    odd exponent ranges [1.0, 4.0).
//! 3. Negative finite inputs to verify sign handling (`abs(x)`).
struct TestVshRoundingRsq {
  static constexpr const char* Name() { return "VSH Rounding RSQ"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_RSQ_H
