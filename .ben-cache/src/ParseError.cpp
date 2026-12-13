#include "ben_common.hpp"

ben::String ParseError__message(const ParseError& self) {
  BEN_TRACE_FN("ParseError__message", "/home/ben/src/benos/benlang/stdlib/error.ben", 189);
  BEN_TRACE_LINE(190);
  return self.msg;
}

int64_t ParseError__code(const ParseError& self) {
  BEN_TRACE_FN("ParseError__code", "/home/ben/src/benos/benlang/stdlib/error.ben", 191);
  BEN_TRACE_LINE(192);
  return self.line;
}

