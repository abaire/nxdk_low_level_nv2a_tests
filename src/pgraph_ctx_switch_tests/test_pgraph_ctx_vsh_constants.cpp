#include "test_pgraph_ctx_vsh_constants.h"

#include <pbkit/pbkit.h>

#include <cstdint>
#include <cstring>

#include "nv2astate.h"
#include "pushbuffer.h"
#include "test_log.h"

namespace {

constexpr uint32_t kRdiVtxConstants0 = 0x170000;
constexpr uint32_t kRdiVtxConstants1 = 0xCC0000;
constexpr uint32_t kC96Index = 96;
constexpr uint32_t kCtxDwordCount = 0xDFC;
constexpr uint32_t kCtxBInst = 0x8000;
constexpr uint32_t kPraminVshConstantsOffset = 0x231C;
constexpr uint32_t kPraminC96Offset =
    kPraminVshConstantsOffset + kC96Index * 16;

struct BankSnapshot {
  uint32_t rdi17[4];
  uint32_t rdicc[4];
};

void ReadConstantRdi(uint32_t rdi_base, uint32_t index, uint32_t out[4]) {
  VIDEOREG(NV_PGRAPH_RDI_INDEX) = rdi_base + index * 16;
  for (uint32_t component = 0; component < 4; ++component) {
    out[3 - component] = VIDEOREG(NV_PGRAPH_RDI_DATA);
  }
}

void WriteConstantRdi(uint32_t rdi_base, uint32_t index, const uint32_t in[4]) {
  VIDEOREG(NV_PGRAPH_RDI_INDEX) = rdi_base + index * 16;
  for (uint32_t component = 0; component < 4; ++component) {
    VIDEOREG(NV_PGRAPH_RDI_DATA) = in[3 - component];
  }
}

void WritePraminC96(uint32_t pramin_base, const uint32_t xyzw[4]) {
  for (uint32_t i = 0; i < 4; ++i) {
    VIDEOREG(pramin_base + kPraminC96Offset + i * 4) = xyzw[3 - i];
  }
}

BankSnapshot CaptureC96() {
  BankSnapshot s{};
  ReadConstantRdi(kRdiVtxConstants0, kC96Index, s.rdi17);
  ReadConstantRdi(kRdiVtxConstants1, kC96Index, s.rdicc);
  return s;
}

uint32_t NextRand(uint32_t* state) {
  uint32_t x = *state;
  x ^= x << 13;
  x ^= x >> 17;
  x ^= x << 5;
  *state = x;
  return x;
}

bool Vec4Equal(const uint32_t a[4], const uint32_t b[4]) {
  return std::memcmp(a, b, 4 * sizeof(uint32_t)) == 0;
}

bool CheckBanks(const char* stage, const BankSnapshot& actual,
                const uint32_t expected_17[4], const uint32_t expected_cc[4]) {
  const bool ok_17 = Vec4Equal(actual.rdi17, expected_17);
  const bool ok_cc = Vec4Equal(actual.rdicc, expected_cc);
  const LogFields fields = TestFields(
      "stage", stage, "rdi17_x", Hex32(actual.rdi17[0]), "rdi17_y",
      Hex32(actual.rdi17[1]), "rdi17_z", Hex32(actual.rdi17[2]), "rdi17_w",
      Hex32(actual.rdi17[3]), "rdicc_x", Hex32(actual.rdicc[0]), "rdicc_y",
      Hex32(actual.rdicc[1]), "rdicc_z", Hex32(actual.rdicc[2]), "rdicc_w",
      Hex32(actual.rdicc[3]), "expected_17_x", Hex32(expected_17[0]),
      "expected_17_y", Hex32(expected_17[1]), "expected_17_z",
      Hex32(expected_17[2]), "expected_17_w", Hex32(expected_17[3]),
      "expected_cc_x", Hex32(expected_cc[0]), "expected_cc_y",
      Hex32(expected_cc[1]), "expected_cc_z", Hex32(expected_cc[2]),
      "expected_cc_w", Hex32(expected_cc[3]));

  if (ok_17 && ok_cc) {
    TEST_PASS_EX(
        fields, "%s: 17=(%08lX %08lX %08lX %08lX) CC=(%08lX %08lX %08lX %08lX)",
        stage, static_cast<unsigned long>(actual.rdi17[0]),
        static_cast<unsigned long>(actual.rdi17[1]),
        static_cast<unsigned long>(actual.rdi17[2]),
        static_cast<unsigned long>(actual.rdi17[3]),
        static_cast<unsigned long>(actual.rdicc[0]),
        static_cast<unsigned long>(actual.rdicc[1]),
        static_cast<unsigned long>(actual.rdicc[2]),
        static_cast<unsigned long>(actual.rdicc[3]));
    return true;
  }

  TEST_FAIL_EX(
      fields,
      "%s mismatch: 17=(%08lX %08lX %08lX %08lX) exp=(%08lX %08lX %08lX "
      "%08lX), CC=(%08lX %08lX %08lX %08lX) exp=(%08lX %08lX %08lX %08lX)",
      stage, static_cast<unsigned long>(actual.rdi17[0]),
      static_cast<unsigned long>(actual.rdi17[1]),
      static_cast<unsigned long>(actual.rdi17[2]),
      static_cast<unsigned long>(actual.rdi17[3]),
      static_cast<unsigned long>(expected_17[0]),
      static_cast<unsigned long>(expected_17[1]),
      static_cast<unsigned long>(expected_17[2]),
      static_cast<unsigned long>(expected_17[3]),
      static_cast<unsigned long>(actual.rdicc[0]),
      static_cast<unsigned long>(actual.rdicc[1]),
      static_cast<unsigned long>(actual.rdicc[2]),
      static_cast<unsigned long>(actual.rdicc[3]),
      static_cast<unsigned long>(expected_cc[0]),
      static_cast<unsigned long>(expected_cc[1]),
      static_cast<unsigned long>(expected_cc[2]),
      static_cast<unsigned long>(expected_cc[3]));
  return false;
}

}  // namespace

bool TestPgraphCtxVshConstants::Test() {
  pb_reset();
  PBKitPlusPlus::Pushbuffer::Begin();
  PBKitPlusPlus::Pushbuffer::Push(NV097_NO_OPERATION, 0);
  PBKitPlusPlus::Pushbuffer::End();
  PBKitPlusPlus::NV2AState::PBKitBusyWait();
  pb_wait_until_gr_not_busy();

  uint32_t rng = VIDEOREG(NV_PTIMER_TIME_0) ^ VIDEOREG(NV_PTIMER_TIME_1);
  if (rng == 0) {
    rng = 0x12345678;
  }
  const uint32_t pat_a[4] = {0xAAAAAAAA, NextRand(&rng), NextRand(&rng),
                             NextRand(&rng)};
  const uint32_t pat_rdi[4] = {0xBBBBBBBB, NextRand(&rng), NextRand(&rng),
                               NextRand(&rng)};
  const uint32_t pat_b[4] = {0xCCCCCCCC, NextRand(&rng), NextRand(&rng),
                             NextRand(&rng)};

  const uint32_t saved_fifo = VIDEOREG(NV_PGRAPH_FIFO);
  VIDEOREG(NV_PGRAPH_FIFO) = NV_PGRAPH_FIFO_ACCESS_DISABLE;
  pb_wait_until_gr_not_busy();

  const uint32_t ctx_a_inst = VIDEOREG(NV_PGRAPH_CHANNEL_CTX_POINTER) &
                              NV_PGRAPH_CHANNEL_CTX_POINTER_INST;
  const uint32_t ctx_a_base = NV_PRAMIN + (ctx_a_inst << 4);
  const uint32_t ctx_b_base = NV_PRAMIN + (kCtxBInst << 4);

  VIDEOREG(NV_PGRAPH_CHANNEL_CTX_STATUS) =
      NV_PGRAPH_CHANNEL_CTX_STATUS_UNLOADED;
  pb_wait_until_gr_not_busy();
  VIDEOREG(ctx_a_base) |= 1;

  for (uint32_t i = 0; i < kCtxDwordCount; ++i) {
    VIDEOREG(ctx_b_base + i * 4) = VIDEOREG(ctx_a_base + i * 4);
  }
  WritePraminC96(ctx_a_base, pat_a);
  WritePraminC96(ctx_b_base, pat_b);

  VIDEOREG(NV_PGRAPH_CHANNEL_CTX_POINTER) = ctx_a_inst;
  VIDEOREG(NV_PGRAPH_CHANNEL_CTX_STATUS) = NV_PGRAPH_CHANNEL_CTX_STATUS_LOADED;
  pb_wait_until_gr_not_busy();
  const BankSnapshot load_a = CaptureC96();

  WriteConstantRdi(kRdiVtxConstants0, kC96Index, pat_rdi);
  const BankSnapshot after_rdi = CaptureC96();

  VIDEOREG(NV_PGRAPH_CHANNEL_CTX_POINTER) = kCtxBInst;
  VIDEOREG(NV_PGRAPH_CHANNEL_CTX_STATUS) = NV_PGRAPH_CHANNEL_CTX_STATUS_LOADED;
  pb_wait_until_gr_not_busy();
  const BankSnapshot load_b = CaptureC96();

  VIDEOREG(NV_PGRAPH_CHANNEL_CTX_POINTER) = ctx_a_inst;
  VIDEOREG(NV_PGRAPH_CHANNEL_CTX_STATUS) = NV_PGRAPH_CHANNEL_CTX_STATUS_LOADED;
  pb_wait_until_gr_not_busy();
  const BankSnapshot reload_a = CaptureC96();

  VIDEOREG(NV_PGRAPH_FIFO) = saved_fifo;

  bool pass = true;
  pass &= CheckBanks("LOAD_A", load_a, pat_a, pat_a);
  pass &= CheckBanks("AFTER_RDI_17", after_rdi, pat_rdi, pat_a);
  pass &= CheckBanks("LOAD_B", load_b, pat_b, pat_b);
  pass &= CheckBanks("RELOAD_A", reload_a, pat_a, pat_a);
  return pass;
}
