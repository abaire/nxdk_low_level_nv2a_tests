#include "test_vsh_rounding_logp.h"

#include <iterator>

#include "vsh_rounding_common.h"

namespace {

struct LogpProbeCase {
  const char* label;
  uint32_t input_bits;
  uint32_t expected_bits[3];
  uint32_t rn_bits[3];
  uint32_t rz_bits[3];
};

static constexpr LogpProbeCase kCases[] = {
    {"0.5",
     0x3F000000,
     {0xBF800000, 0x3F800000, 0xBF800000},
     {0xBF800000, 0x3F800000, 0xBF800000},
     {0xBF800000, 0x3F800000, 0xBF800000}},
    {"1.0",
     0x3F800000,
     {0x00000000, 0x3F800000, 0x00000000},
     {0x00000000, 0x3F800000, 0x00000000},
     {0x00000000, 0x3F800000, 0x00000000}},
    {"1.0_p1ulp",
     0x3F800001,
     {0x00000000, 0x3F800001, 0x00000000},
     {0x00000000, 0x3F800001, 0x3438AA3A},
     {0x00000000, 0x3F800001, 0x3438AA3A}},
    {"1.125",
     0x3F900000,
     {0x00000000, 0x3F900000, 0x3E2E2D00},
     {0x00000000, 0x3F900000, 0x3E2E00D2},
     {0x00000000, 0x3F900000, 0x3E2E00D1}},
    {"1.25",
     0x3FA00000,
     {0x00000000, 0x3FA00000, 0x3EA4E700},
     {0x00000000, 0x3FA00000, 0x3EA4D3C2},
     {0x00000000, 0x3FA00000, 0x3EA4D3C2}},
    {"1.5",
     0x3FC00000,
     {0x00000000, 0x3FC00000, 0x3F15C780},
     {0x00000000, 0x3FC00000, 0x3F15C01A},
     {0x00000000, 0x3FC00000, 0x3F15C01A}},
    {"1.75",
     0x3FE00000,
     {0x00000000, 0x3FE00000, 0x3F4EB4C0},
     {0x00000000, 0x3FE00000, 0x3F4EAED0},
     {0x00000000, 0x3FE00000, 0x3F4EAECF}},
    {"2.0_m1ulp",
     0x3FFFFFFF,
     {0x00000000, 0x3FFFFFFF, 0x3F7FF9F5},
     {0x00000000, 0x3FFFFFFF, 0x3F7FFFFF},
     {0x00000000, 0x3FFFFFFF, 0x3F7FFFFE}},
    {"2.0",
     0x40000000,
     {0x3F800000, 0x3F800000, 0x3F800000},
     {0x3F800000, 0x3F800000, 0x3F800000},
     {0x3F800000, 0x3F800000, 0x3F800000}},
    {"3.0",
     0x40400000,
     {0x3F800000, 0x3FC00000, 0x3FCAE3C0},
     {0x3F800000, 0x3FC00000, 0x3FCAE00D},
     {0x3F800000, 0x3FC00000, 0x3FCAE00D}},
    {"10.0",
     0x41200000,
     {0x40400000, 0x3FA00000, 0x40549CE0},
     {0x40400000, 0x3FA00000, 0x40549A78},
     {0x40400000, 0x3FA00000, 0x40549A78}},
    {"16.0",
     0x41800000,
     {0x40800000, 0x3F800000, 0x40800000},
     {0x40800000, 0x3F800000, 0x40800000},
     {0x40800000, 0x3F800000, 0x40800000}},
    {"neg_1.5",
     0xBFC00000,
     {0x00000000, 0x3FC00000, 0x3F15C780},
     {0x00000000, 0x3FC00000, 0x3F15C01A},
     {0x00000000, 0x3FC00000, 0x3F15C01A}},
    {"0.75",
     0x3F400000,
     {0xBF800000, 0x3FC00000, 0xBED47100},
     {0xBF800000, 0x3FC00000, 0xBED47FCC},
     {0xBF800000, 0x3FC00000, 0xBED47FCB}},
    {"1.3333334",
     0x3FAAAAAB,
     {0x00000000, 0x3FAAAAAB, 0x3ED479EA},
     {0x00000000, 0x3FAAAAAB, 0x3ED47FCD},
     {0x00000000, 0x3FAAAAAB, 0x3ED47FCC}},
    {"0x42E38E38",
     0x42E38E38,
     {0x40C00000, 0x3FE38E38, 0x40DA9007},
     {0x40C00000, 0x3FE38E38, 0x40DA8FF9},
     {0x40C00000, 0x3FE38E38, 0x40DA8FF9}},
};

}  // namespace

bool TestVshRoundingLogp::Test() {
  if (!VshInit()) {
    TEST_FAIL("Failed to initialize vertex shader test state.");
    return false;
  }

  static constexpr const char* kComps[3] = {"x", "y", "z"};
  bool pass = true;
  for (size_t base = 0; base < std::size(kCases); base += 4) {
    VshConstant in_c = {96, {0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000}};
    const size_t batch =
        (base + 4 <= std::size(kCases)) ? 4 : (std::size(kCases) - base);
    for (size_t i = 0; i < batch; ++i) {
      in_c.bits[i] = kCases[base + i].input_bits;
    }

    uint32_t outputs[4][4];
    if (!VshCompute(ComputeShader::kExcLogp, &in_c, 1, 188, 4, outputs)) {
      TEST_FAIL("Compute draw failed.");
      return false;
    }

    for (size_t i = 0; i < batch; ++i) {
      const auto& tc = kCases[base + i];
      for (int c = 0; c < 3; ++c) {
        const RoundingExpectation exp = {
            true,
            tc.expected_bits[c],
            {{"rn", tc.rn_bits[c]}, {"rz", tc.rz_bits[c]}}};
        const VshRecordContext ctx = {
            "rounding_logp",
            "LOGP",
            tc.label,
            kComps[c],
            {{"in_a", &tc.input_bits, 1}},
        };
        pass &= VshReportRounding("LOGP", tc.label, outputs[i][c], exp, &ctx);
      }
    }
  }
  return pass;
}
