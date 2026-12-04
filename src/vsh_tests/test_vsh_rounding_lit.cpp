#include "test_vsh_rounding_lit.h"

#include <iterator>

#include "vsh_rounding_common.h"

namespace {

struct LitProbeCase {
  const char* label;
  uint32_t in_bits[4];
  uint32_t expected_bits;
  uint32_t rn_bits;
  uint32_t rz_bits;
};

static constexpr LitProbeCase kCases[] = {
    {"p0.5_e2",
     {0x3F800000, 0x3F000000, 0x00000000, 0x40000000},
     0x3E800000,
     0x3E800000,
     0x3E800000},
    {"p0.5_e4",
     {0x3F800000, 0x3F000000, 0x00000000, 0x40800000},
     0x3D800000,
     0x3D800000,
     0x3D800000},
    {"p0.75_e8",
     {0x3F800000, 0x3F400000, 0x00000000, 0x41000000},
     0x3DCD2866,
     0x3DCD0800,
     0x3DCD0800},
    {"p0.9_e16",
     {0x3F800000, 0x3F666666, 0x00000000, 0x41800000},
     0x3E3DB1C4,
     0x3E3DBFCB,
     0x3E3DBFCA},
    {"p0.9_e32",
     {0x3F800000, 0x3F666666, 0x00000000, 0x42000000},
     0x3D0C907C,
     0x3D0CA4C1,
     0x3D0CA4C1},
    {"p0.99_e64",
     {0x3F800000, 0x3F7D70A4, 0x00000000, 0x42800000},
     0x3F069460,
     0x3F068D83,
     0x3F068D83},
    {"p0.5_e0.5",
     {0x3F800000, 0x3F000000, 0x00000000, 0x3F000000},
     0x3F350600,
     0x3F3504F3,
     0x3F3504F3},
    {"p0.8_eMax",
     {0x3F800000, 0x3F4CCCCD, 0x00000000, 0x42FFFE00},
     0x2ADEB6F2,
     0x2ADE01E7,
     0x2ADE01E6},
};

}  // namespace

bool TestVshRoundingLit::Test() {
  if (!VshInit()) {
    TEST_FAIL("Failed to initialize vertex shader test state.");
    return false;
  }

  bool pass = true;
  for (size_t base = 0; base < std::size(kCases); base += 4) {
    VshConstant inputs[4];
    const size_t batch =
        (base + 4 <= std::size(kCases)) ? 4 : (std::size(kCases) - base);
    for (size_t i = 0; i < 4; ++i) {
      const auto& tc = kCases[base + (i < batch ? i : 0)];
      inputs[i] = {
          static_cast<uint32_t>(96 + i),
          {tc.in_bits[0], tc.in_bits[1], tc.in_bits[2], tc.in_bits[3]}};
    }

    uint32_t outputs[4][4];
    if (!VshCompute(ComputeShader::kExcLit, inputs, 4, 188, 4, outputs)) {
      TEST_FAIL("Compute draw failed.");
      return false;
    }

    for (size_t i = 0; i < batch; ++i) {
      const auto& tc = kCases[base + i];
      const RoundingExpectation exp = {
          true, tc.expected_bits, {{"rn", tc.rn_bits}, {"rz", tc.rz_bits}}};
      const VshRecordContext ctx = {
          "rounding_lit", "LIT", tc.label, "z", {{"in_v", tc.in_bits, 4}},
      };
      pass &= VshReportRounding("LIT", tc.label, outputs[i][2], exp, &ctx);
    }
  }
  return pass;
}
