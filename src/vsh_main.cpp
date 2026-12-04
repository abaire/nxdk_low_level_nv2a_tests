#ifndef XBOX
#error Must be built with nxdk
#endif

#include "test_runner.h"
#include "test_suite.h"
#include "vsh_tests/test_vsh_a0_before_start.h"
#include "vsh_tests/test_vsh_a0_beyond_end.h"
#include "vsh_tests/test_vsh_a0_offset_beyond_end.h"
#include "vsh_tests/test_vsh_exceptional_ilu.h"
#include "vsh_tests/test_vsh_exceptional_mac.h"
#include "vsh_tests/test_vsh_exceptional_paths.h"
#include "vsh_tests/test_vsh_log_denormal.h"
#include "vsh_tests/test_vsh_log_negative_exponent.h"
#include "vsh_tests/test_vsh_rounding_add.h"
#include "vsh_tests/test_vsh_rounding_dot.h"
#include "vsh_tests/test_vsh_rounding_dst.h"
#include "vsh_tests/test_vsh_rounding_expp.h"
#include "vsh_tests/test_vsh_rounding_lit.h"
#include "vsh_tests/test_vsh_rounding_logp.h"
#include "vsh_tests/test_vsh_rounding_mad.h"
#include "vsh_tests/test_vsh_rounding_mul.h"
#include "vsh_tests/test_vsh_rounding_rcp.h"
#include "vsh_tests/test_vsh_rounding_rsq.h"
#include "vsh_tests/test_vsh_rugby_projection.h"

static const char* kDefaultLogPath =
    R"(e:\devkit\nxdk_low_level_nv2a_tests\vsh_log.json)";

static constexpr TestCase kTests[] = {
    TestCase::From<TestVshA0BeforeStart>(),
    TestCase::From<TestVshA0BeyondEnd>(),
    TestCase::From<TestVshA0OffsetBeyondEnd>(),
    TestCase::From<TestVshLogNegativeExponent>(),
    TestCase::From<TestVshLogDenormal>(),
    TestCase::From<TestVshRoundingMul>(),
    TestCase::From<TestVshRoundingAdd>(),
    TestCase::From<TestVshRoundingDst>(),
    TestCase::From<TestVshRoundingMad>(),
    TestCase::From<TestVshRoundingDot>(),
    TestCase::From<TestVshRoundingDotAccumulation>(),
    TestCase::From<TestVshRoundingRcp>(),
    TestCase::From<TestVshRoundingRcc>(),
    TestCase::From<TestVshRoundingRsq>(),
    TestCase::From<TestVshRoundingExpp>(),
    TestCase::From<TestVshRoundingLogp>(),
    TestCase::From<TestVshRoundingLit>(),
    TestCase::From<TestVshRugbyProjection>(),
    TestCase::From<TestVshExceptionalMov>(),
    TestCase::From<TestVshExceptionalMul>(),
    TestCase::From<TestVshExceptionalAdd>(),
    TestCase::From<TestVshExceptionalMad>(),
    TestCase::From<TestVshExceptionalDot>(),
    TestCase::From<TestVshExceptionalMin>(),
    TestCase::From<TestVshExceptionalMax>(),
    TestCase::From<TestVshExceptionalSlt>(),
    TestCase::From<TestVshExceptionalSge>(),
    TestCase::From<TestVshExceptionalDst>(),
    TestCase::From<TestVshExceptionalRcp>(),
    TestCase::From<TestVshExceptionalRcc>(),
    TestCase::From<TestVshExceptionalRsq>(),
    TestCase::From<TestVshExceptionalExpp>(),
    TestCase::From<TestVshExceptionalLogp>(),
    TestCase::From<TestVshExceptionalLit>(),
    TestCase::From<TestVshExceptionalArl>(),
    TestCase::From<TestVshExceptionalAttribute>(),
    TestCase::From<TestVshExceptionalFogChain>(),
};

int main() {
  TestRunner runner("VSH", kDefaultLogPath, kTests, std::size(kTests));
  return runner.Run();
}
