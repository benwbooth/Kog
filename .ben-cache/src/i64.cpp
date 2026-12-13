#include "ben_common.hpp"

bool i64__is_alpha_byte(int64_t self) {
  BEN_TRACE_FN("i64__is_alpha_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 164);
  BEN_TRACE_LINE(165);
  return string__is_alpha_byte(self);
}

bool i64__is_digit_byte(int64_t self) {
  BEN_TRACE_FN("i64__is_digit_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 166);
  BEN_TRACE_LINE(167);
  return string__is_digit_byte(self);
}

bool i64__is_ident_byte(int64_t self) {
  BEN_TRACE_FN("i64__is_ident_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 168);
  BEN_TRACE_LINE(169);
  return string__is_ident_byte(self);
}

bool i64__is_space_byte(int64_t self) {
  BEN_TRACE_FN("i64__is_space_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 170);
  BEN_TRACE_LINE(171);
  return string__is_space_byte(self);
}

bool i64__is_hex_byte(int64_t self) {
  BEN_TRACE_FN("i64__is_hex_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 172);
  BEN_TRACE_LINE(173);
  return string__is_hex_byte(self);
}

