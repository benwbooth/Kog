#include "ben_common.hpp"

ben::String ProcessError__message(const ProcessError& self) {
  BEN_TRACE_FN("ProcessError__message", "/home/ben/src/benos/benlang/stdlib/error.ben", 183);
  BEN_TRACE_LINE(184);
  return self.stderr_msg;
}

int64_t ProcessError__code(const ProcessError& self) {
  BEN_TRACE_FN("ProcessError__code", "/home/ben/src/benos/benlang/stdlib/error.ben", 185);
  BEN_TRACE_LINE(186);
  return self.exit_code;
}

