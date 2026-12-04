#ifndef NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_RCP_H
#define NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_RCP_H

//! Validates the bit-exact rounding and approximation of the NV2A vertex shader
//! RCP instruction on finite normal inputs.
//!
//! Hardware outputs are checked against captured NV2A values and compared
//! against IEEE-754 round-to-nearest (`rn`), round-toward-zero (`rz`), and
//! `rz - 1 ulp`:
//! 1. Powers of two (1.0, 2.0) return exact reciprocals.
//! 2. Non-power-of-two inputs never exceed `rz` (even when exact 1/x is 0.999
//!    ULP above `rz`) and return either `rz` or `rz - 1 ulp`.
//! 3. Negative inputs truncate symmetrically toward zero.
struct TestVshRoundingRcp {
  static constexpr const char* Name() { return "VSH Rounding RCP"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

//! Validates the bit-exact rounding and approximation of the NV2A vertex shader
//! RCC instruction on finite normal inputs.
//!
//! Runs the same input table as TestVshRoundingRcp and validates that:
//! 1. RCC matches the captured hardware outputs on all finite normal inputs.
//! 2. RCC and RCP produce bit-for-bit identical results for in-range inputs.
struct TestVshRoundingRcc {
  static constexpr const char* Name() { return "VSH Rounding RCC"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_RCP_H
