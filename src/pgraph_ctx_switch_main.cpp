#ifndef XBOX
#error Must be built with nxdk
#endif

#include <iterator>

#include "pgraph_ctx_switch_tests/test_pgraph_ctx_vsh_constants.h"
#include "test_runner.h"
#include "test_suite.h"

static const char* kDefaultLogPath =
    R"(e:\devkit\nxdk_low_level_nv2a_tests\pgraph_ctx_switch_log.json)";

static constexpr TestCase kTests[] = {
    TestCase::From<TestPgraphCtxVshConstants>(),
};

int main() {
  TestRunner runner("PGRAPH_CTX_SWITCH", kDefaultLogPath, kTests,
                    std::size(kTests));
  return runner.Run();
}
