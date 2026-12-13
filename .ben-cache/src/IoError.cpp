#include "ben_common.hpp"

ben::String IoError__message(const IoError& self) {
  BEN_TRACE_FN("IoError__message", "/home/ben/src/benos/benlang/stdlib/error.ben", 177);
  BEN_TRACE_LINE(178);
  return self.msg;
}

int64_t IoError__code(const IoError& self) {
  BEN_TRACE_FN("IoError__code", "/home/ben/src/benos/benlang/stdlib/error.ben", 179);
  BEN_TRACE_LINE(180);
  return self.errno_code;
}

