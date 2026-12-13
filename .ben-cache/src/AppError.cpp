#include "ben_common.hpp"

ben::String AppError__message(const AppError& self) {
  BEN_TRACE_FN("AppError__message", "/home/ben/src/benos/benlang/stdlib/error.ben", 195);
  BEN_TRACE_LINE(196);
  return self.msg;
}

int64_t AppError__code(const AppError& self) {
  BEN_TRACE_FN("AppError__code", "/home/ben/src/benos/benlang/stdlib/error.ben", 197);
  BEN_TRACE_LINE(198);
  return self.code;
}

