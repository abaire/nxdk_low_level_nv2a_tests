#include "test_vsh_rounding_expp.h"

#include <iterator>

#include "vsh_rounding_common.h"

namespace {

struct ExppProbeCase {
  const char* label;
  uint32_t input_bits;
  uint32_t expected_bits[3];
  uint32_t rn_bits[3];
  uint32_t rz_bits[3];
};

static constexpr ExppProbeCase kCases[] = {
    {"0.0",
     0x00000000,
     {0x3F800000, 0x00000000, 0x3F800000},
     {0x3F800000, 0x00000000, 0x3F800000},
     {0x3F800000, 0x00000000, 0x3F800000}},
    {"1.0",
     0x3F800000,
     {0x40000000, 0x00000000, 0x40000000},
     {0x40000000, 0x00000000, 0x40000000},
     {0x40000000, 0x00000000, 0x40000000}},
    {"neg_1.0",
     0xBF800000,
     {0x3F000000, 0x00000000, 0x3F000000},
     {0x3F000000, 0x00000000, 0x3F000000},
     {0x3F000000, 0x00000000, 0x3F000000}},
    {"10.0",
     0x41200000,
     {0x44800000, 0x00000000, 0x44800000},
     {0x44800000, 0x00000000, 0x44800000},
     {0x44800000, 0x00000000, 0x44800000}},
    {"0.25",
     0x3E800000,
     {0x3F800000, 0x3E800000, 0x3F983800},
     {0x3F800000, 0x3E800000, 0x3F9837F0},
     {0x3F800000, 0x3E800000, 0x3F9837F0}},
    {"0.5",
     0x3F000000,
     {0x3F800000, 0x3F000000, 0x3FB50600},
     {0x3F800000, 0x3F000000, 0x3FB504F3},
     {0x3F800000, 0x3F000000, 0x3FB504F3}},
    {"0.75",
     0x3F400000,
     {0x3F800000, 0x3F400000, 0x3FD74600},
     {0x3F800000, 0x3F400000, 0x3FD744FD},
     {0x3F800000, 0x3F400000, 0x3FD744FC}},
    {"neg_0.25",
     0xBE800000,
     {0x3F000000, 0x3F400000, 0x3F574600},
     {0x3F000000, 0x3F400000, 0x3F5744FD},
     {0x3F000000, 0x3F400000, 0x3F5744FC}},
    {"neg_0.5",
     0xBF000000,
     {0x3F000000, 0x3F000000, 0x3F350600},
     {0x3F000000, 0x3F000000, 0x3F3504F3},
     {0x3F000000, 0x3F000000, 0x3F3504F3}},
    {"neg_0.75",
     0xBF400000,
     {0x3F000000, 0x3E800000, 0x3F183800},
     {0x3F000000, 0x3E800000, 0x3F1837F0},
     {0x3F000000, 0x3E800000, 0x3F1837F0}},
    {"0.1",
     0x3DCCCCCD,
     {0x3F800000, 0x3DCCCCCD, 0x3F89309A},
     {0x3F800000, 0x3DCCCCCD, 0x3F892FDF},
     {0x3F800000, 0x3DCCCCCD, 0x3F892FDF}},
    {"0.33333334",
     0x3EAAAAAB,
     {0x3F800000, 0x3EAAAAAB, 0x3FA14504},
     {0x3F800000, 0x3EAAAAAB, 0x3FA14518},
     {0x3F800000, 0x3EAAAAAB, 0x3FA14517}},
    {"1.7",
     0x3FD9999A,
     {0x40000000, 0x3F333334, 0x404FF098},
     {0x40000000, 0x3F333334, 0x404FEFC6},
     {0x40000000, 0x3F333334, 0x404FEFC6}},
    {"neg_2.3",
     0xC0133333,
     {0x3E000000, 0x3F333334, 0x3E4FF098},
     {0x3E000000, 0x3F333334, 0x3E4FEFC6},
     {0x3E000000, 0x3F333334, 0x3E4FEFC6}},
    {"0.001",
     0x3A83126F,
     {0x3F800000, 0x3A83126F, 0x3F801670},
     {0x3F800000, 0x3A83126F, 0x3F8016B9},
     {0x3F800000, 0x3A83126F, 0x3F8016B8}},
    {"0.999",
     0x3F7FBE77,
     {0x3F800000, 0x3F7FBE77, 0x3FFFCCDA},
     {0x3F800000, 0x3F7FBE77, 0x3FFFD297},
     {0x3F800000, 0x3F7FBE77, 0x3FFFD297}},
};

}  // namespace

bool TestVshRoundingExpp::Test() {
  if (!VshInit()) {
    TEST_FAIL("Failed to initialize vertex shader test state.");
    return false;
  }

  static constexpr const char* kComps[3] = {"x", "y", "z"};
  bool pass = true;
  for (size_t base = 0; base < std::size(kCases); base += 4) {
    VshConstant in_c = {96, {0, 0, 0, 0}};
    const size_t batch =
        (base + 4 <= std::size(kCases)) ? 4 : (std::size(kCases) - base);
    for (size_t i = 0; i < batch; ++i) {
      in_c.bits[i] = kCases[base + i].input_bits;
    }

    uint32_t outputs[4][4];
    if (!VshCompute(ComputeShader::kExcExpp, &in_c, 1, 188, 4, outputs)) {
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
            "rounding_expp",
            "EXPP",
            tc.label,
            kComps[c],
            {{"in_a", &tc.input_bits, 1}},
        };
        pass &= VshReportRounding("EXPP", tc.label, outputs[i][c], exp, &ctx);
      }
    }
  }
  return pass;
}
