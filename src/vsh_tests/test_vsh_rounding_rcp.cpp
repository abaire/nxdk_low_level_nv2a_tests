#include "test_vsh_rounding_rcp.h"

#include <cmath>
#include <cstring>
#include <iterator>

#include "vsh_rounding_common.h"

namespace {

struct RcpProbeCase {
  const char* label;
  uint32_t input_bits;
  uint32_t expected_bits;
};

static constexpr RcpProbeCase kCases[] = {
    {"1.0", 0x3F800000, 0x3F800000},
    {"1.0_p1ulp", 0x3F800001, 0x3F7FFFFD},
    {"1.0_p2ulp", 0x3F800002, 0x3F7FFFFB},
    {"1.0_p3ulp", 0x3F800003, 0x3F7FFFF9},
    {"1.0_p4ulp", 0x3F800004, 0x3F7FFFF7},
    {"1.0_p16ulp", 0x3F800010, 0x3F7FFFDF},
    {"1.0625", 0x3F880000, 0x3F70F0F0},
    {"1.125", 0x3F900000, 0x3F638E38},
    {"1.25", 0x3FA00000, 0x3F4CCCCC},
    {"1.3333334", 0x3FAAAAAB, 0x3F3FFFFF},
    {"1.5", 0x3FC00000, 0x3F2AAAAA},
    {"1.625", 0x3FD00000, 0x3F1D89D8},
    {"1.75", 0x3FE00000, 0x3F124924},
    {"1.875", 0x3FF00000, 0x3F088888},
    {"2.0_m1ulp", 0x3FFFFFFF, 0x3F000000},
    {"2.0", 0x40000000, 0x3F000000},
    {"3.0", 0x40400000, 0x3EAAAAAA},
    {"7.0", 0x40E00000, 0x3E124924},
    {"10.0", 0x41200000, 0x3DCCCCCC},
    {"40.0", 0x42200000, 0x3CCCCCCC},
    {"0x42E38E37", 0x42E38E37, 0x3C100001},
    {"0x42E38E38", 0x42E38E38, 0x3C100000},
    {"0x42E38E39", 0x42E38E39, 0x3C0FFFFF},
    {"neg_0x42E38E38", 0xC2E38E38, 0xBC100000},
    {"frac_0.001_a", 0x3F81073A, 0x3F7DF5BD},
    {"frac_0.001_b", 0x3FB00212, 0x3F3A2C5A},
    {"frac_0.001_c", 0x3FE80BCF, 0x3F0D369A},
    {"frac_0.25_a", 0x3F950E0A, 0x3F5BD6AB},
    {"frac_0.25_b", 0x3FD50A7E, 0x3F19CF8E},
    {"frac_0.50_a", 0x3F85018F, 0x3F765D5A},
    {"frac_0.50_b", 0x3FC5048C, 0x3F2651ED},
    {"frac_0.75_a", 0x3FA500B9, 0x3F46972D},
    {"frac_0.75_b", 0x3FE5033A, 0x3F0F1575},
    {"frac_0.999_a", 0x3F8206BD, 0x3F7C02B0},
    {"frac_0.999_b", 0x3FB50F50, 0x3F34FA96},
    {"frac_0.999_c", 0x3FF50CB3, 0x3F05B848},
};

uint32_t FloatToBits(float f) {
  uint32_t u = 0;
  std::memcpy(&u, &f, sizeof(u));
  return u;
}

float BitsToFloat(uint32_t u) {
  float f = 0.0f;
  std::memcpy(&f, &u, sizeof(f));
  return f;
}

void ComputeExactRecipModels(uint32_t in_bits, uint32_t* out_rn,
                             uint32_t* out_rz) {
  const double x = static_cast<double>(BitsToFloat(in_bits));
  const double exact = 1.0 / x;
  const float rn_f = static_cast<float>(exact);
  const uint32_t rn = FloatToBits(rn_f);
  uint32_t rz = rn;
  if (std::fabs(static_cast<double>(rn_f)) > std::fabs(exact)) {
    rz = rn - 1;
  }
  *out_rn = rn;
  *out_rz = rz;
}

bool RunRecipProbes(ComputeShader shader, const char* op_name) {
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
    if (!VshCompute(shader, &in_c, 1, 188, 4, outputs)) {
      TEST_FAIL("Compute draw failed.");
      return false;
    }

    for (size_t i = 0; i < batch; ++i) {
      const auto& tc = kCases[base + i];
      uint32_t rn = 0;
      uint32_t rz = 0;
      ComputeExactRecipModels(tc.input_bits, &rn, &rz);
      const uint32_t actual = outputs[i][0];
      const RoundingExpectation exp = {
          true, tc.expected_bits, {{"rn", rn}, {"rz", rz}, {"rz_m1", rz - 1}}};
      const VshRecordContext ctx = {
          "rounding_rcp",
          op_name,
          tc.label,
          nullptr,
          {{"in_a", &tc.input_bits, 1}},
      };
      pass &= VshReportRounding(op_name, tc.label, actual, exp, &ctx);
    }
  }
  return pass;
}

}  // namespace

bool TestVshRoundingRcp::Test() {
  return RunRecipProbes(ComputeShader::kExcRcp, "RCP");
}

bool TestVshRoundingRcc::Test() {
  return RunRecipProbes(ComputeShader::kExcRcc, "RCC");
}
