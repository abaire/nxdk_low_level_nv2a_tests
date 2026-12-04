#include "test_vsh_rounding_rsq.h"

#include <iterator>

#include "vsh_rounding_common.h"

namespace {

struct RsqProbeCase {
  const char* label;
  uint32_t input_bits;
  uint32_t expected_bits;
  uint32_t rn_bits;
  uint32_t rz_bits;
};

static constexpr RsqProbeCase kCases[] = {
    {"0.25", 0x3E800000, 0x40000000, 0x40000000, 0x40000000},
    {"1.0", 0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000},
    {"1.0_p1ulp", 0x3F800001, 0x3F7FFFFE, 0x3F7FFFFF, 0x3F7FFFFF},
    {"1.0_p2ulp", 0x3F800002, 0x3F7FFFFD, 0x3F7FFFFE, 0x3F7FFFFE},
    {"1.0_p4ulp", 0x3F800004, 0x3F7FFFFB, 0x3F7FFFFC, 0x3F7FFFFC},
    {"1.25", 0x3FA00000, 0x3F64F92D, 0x3F64F92E, 0x3F64F92E},
    {"1.5", 0x3FC00000, 0x3F5105EB, 0x3F5105EC, 0x3F5105EB},
    {"1.75", 0x3FE00000, 0x3F41848F, 0x3F41848F, 0x3F41848F},
    {"2.0_m1ulp", 0x3FFFFFFF, 0x3F3504F3, 0x3F3504F4, 0x3F3504F3},
    {"2.0", 0x40000000, 0x3F3504F3, 0x3F3504F3, 0x3F3504F3},
    {"2.5", 0x40200000, 0x3F21E89B, 0x3F21E89B, 0x3F21E89B},
    {"3.0", 0x40400000, 0x3F13CD39, 0x3F13CD3A, 0x3F13CD3A},
    {"3.5", 0x40600000, 0x3F08D676, 0x3F08D677, 0x3F08D677},
    {"4.0_m1ulp", 0x407FFFFF, 0x3F000000, 0x3F000000, 0x3F000000},
    {"4.0", 0x40800000, 0x3F000000, 0x3F000000, 0x3F000000},
    {"9.0", 0x41100000, 0x3EAAAAAA, 0x3EAAAAAB, 0x3EAAAAAA},
    {"16.0", 0x41800000, 0x3E800000, 0x3E800000, 0x3E800000},
    {"neg_2.0", 0xC0000000, 0x3F3504F3, 0x3F3504F3, 0x3F3504F3},
    {"neg_4.0", 0xC0800000, 0x3F000000, 0x3F000000, 0x3F000000},
    {"0x42E38E38", 0x42E38E38, 0x3DC00000, 0x3DC00000, 0x3DC00000},
};

}  // namespace

bool TestVshRoundingRsq::Test() {
  if (!VshInit()) {
    TEST_FAIL("Failed to initialize vertex shader test state.");
    return false;
  }

  bool pass = true;
  for (size_t base = 0; base < std::size(kCases); base += 4) {
    VshConstant in_c = {96, {0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000}};
    const size_t batch =
        (base + 4 <= std::size(kCases)) ? 4 : (std::size(kCases) - base);
    for (size_t i = 0; i < batch; ++i) {
      in_c.bits[i] = kCases[base + i].input_bits;
    }

    uint32_t outputs[4][4];
    if (!VshCompute(ComputeShader::kExcRsq, &in_c, 1, 188, 4, outputs)) {
      TEST_FAIL("Compute draw failed.");
      return false;
    }

    for (size_t i = 0; i < batch; ++i) {
      const auto& tc = kCases[base + i];
      const RoundingExpectation exp = {
          true,
          tc.expected_bits,
          {{"rn", tc.rn_bits}, {"rz", tc.rz_bits}, {"rz_m1", tc.rz_bits - 1}}};
      const VshRecordContext ctx = {
          "rounding_rsq",
          "RSQ",
          tc.label,
          nullptr,
          {{"in_a", &tc.input_bits, 1}},
      };
      pass &= VshReportRounding("RSQ", tc.label, outputs[i][0], exp, &ctx);
    }
  }
  return pass;
}
