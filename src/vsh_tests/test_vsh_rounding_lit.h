#ifndef NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_LIT_H
#define NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_LIT_H

//! Probes the bit-exact rounding and approximation of the NV2A vertex shader
//! LIT instruction specular term (`.z`) on finite normal inputs.
//!
//! Records `.z` (`max(v.y, 0)^clamp(v.w)`) against precomputed IEEE-754 `rn`
//! and `rz` references across:
//! 1. Fractional and integer specular exponents (0.5, 2, 4, 8, 16, 32, 64).
//! 2. Near-max clamped exponent (127.99609375 = 128 - 1/256).
struct TestVshRoundingLit {
  static constexpr const char* Name() { return "VSH Rounding LIT"; }
  static constexpr const char* Source() { return __FILE__; }
  static bool Test();
};

#endif  // NXDK_LOW_LEVEL_NV2A_TESTS_TEST_VSH_ROUNDING_LIT_H
