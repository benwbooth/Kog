#include "ben_common.hpp"

ben::String Array_String__join(const ben::Array<ben::String>& self, const ben::String& sep) {
  BEN_TRACE_FN("Array_String__join", "/home/ben/src/benos/benlang/stdlib/string.ben", 153);
  BEN_TRACE_LINE(154);
  return string__join(self, sep);
}

