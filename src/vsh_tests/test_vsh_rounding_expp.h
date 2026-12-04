#ifndef NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_EXPP_H
#define NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_EXPP_H

//! Probes the bit-exact rounding and approximation of the NV2A vertex shader
//! EXPP instruction on finite normal inputs.
//!
//! Records `.x` (`2^floor(x)`), `.y` (`x - floor(x)`), and `.z` (`2^x`) against
//! precomputed IEEE-754 `rn` and `rz` references across:
//! 1. Integer inputs (0.0, 1.0, -1.0, 10.0).
//! 2. Dyadic fractional inputs (+/-0.25, +/-0.5, +/-0.75).
//! 3. Non-dyadic positive and negative inputs (0.1, 1/3, 1.7, -2.3, 0.001,
//!    0.999).
struct TestVshRoundingExpp {
  static constexpr const char* Name() { return "VSH Rounding EXPP"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_EXPP_H
