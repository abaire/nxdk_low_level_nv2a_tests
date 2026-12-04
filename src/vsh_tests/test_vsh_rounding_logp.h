#ifndef NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_LOGP_H
#define NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_LOGP_H

//! Probes the bit-exact rounding and approximation of the NV2A vertex shader
//! LOGP instruction on finite normal inputs.
//!
//! Records `.x` (`floor(log2(|x|))`), `.y` (`|x| / 2^floor(log2(|x|))`), and
//! `.z` (`log2(|x|)`) against precomputed IEEE-754 `rn` and `rz` references
//! across:
//! 1. Powers of two (0.5, 1.0, 2.0, 16.0).
//! 2. Mantissas across [1.0, 2.0) including `1.0 + 1 ulp` and `2.0 - 1 ulp`.
//! 3. Non-power-of-two values (0.75, 1.3333334, 3.0, 10.0, 0x42E38E38) and a
//!    negative input (-1.5).
struct TestVshRoundingLogp {
  static constexpr const char* Name() { return "VSH Rounding LOGP"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_LOGP_H
