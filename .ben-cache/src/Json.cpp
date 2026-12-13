#include "ben_common.hpp"

Json Json__get(const Json& self, const ben::String& key) {
  BEN_TRACE_FN("Json__get", "/home/ben/src/benos/benlang/stdlib/json.ben", 102);
  BEN_TRACE_LINE(103);
  if ((!self.found)) {
    return Json{ben::String(""), false};
  }
  BEN_TRACE_LINE(105);
  auto val = ben::or_else(json__get(self.raw, key), ben::String("__BEN_JSON_MISSING__"));
  BEN_TRACE_LINE(106);
  if ((val == ben::String("__BEN_JSON_MISSING__"))) {
    return Json{ben::String(""), false};
  }
  BEN_TRACE_LINE(108);
  return Json{ben::move(val), true};
}

ben::Option<ben::String> Json__as_str(const Json& self) {
  BEN_TRACE_FN("Json__as_str", "/home/ben/src/benos/benlang/stdlib/json.ben", 110);
  BEN_TRACE_LINE(111);
  if ((!self.found)) {
    return ben::None;
  }
  BEN_TRACE_LINE(113);
  return ben::some(self.raw);
}

ben::Option<bool> Json__as_bool(const Json& self) {
  BEN_TRACE_FN("Json__as_bool", "/home/ben/src/benos/benlang/stdlib/json.ben", 115);
  BEN_TRACE_LINE(116);
  if ((!self.found)) {
    return ben::None;
  }
  BEN_TRACE_LINE(118);
  auto t = self.raw.trim();
  BEN_TRACE_LINE(119);
  if ((t == ben::String("true"))) {
    return ben::some(true);
  }
  BEN_TRACE_LINE(121);
  if ((t == ben::String("false"))) {
    return ben::some(false);
  }
  BEN_TRACE_LINE(123);
  return ben::None;
}

ben::Option<int64_t> Json__as_i64(const Json& self) {
  BEN_TRACE_FN("Json__as_i64", "/home/ben/src/benos/benlang/stdlib/json.ben", 125);
  BEN_TRACE_LINE(126);
  if ((!self.found)) {
    return ben::None;
  }
  BEN_TRACE_LINE(128);
  auto t = self.raw.trim();
  BEN_TRACE_LINE(129);
  auto n = __ben_field_or_len(t);
  BEN_TRACE_LINE(130);
  if ((n == static_cast<int64_t>(0LL))) {
    return ben::None;
  }
  BEN_TRACE_LINE(132);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(133);
  auto neg = false;
  BEN_TRACE_LINE(134);
  if ((ben::str_byte_at(t, static_cast<int64_t>(0LL)) == static_cast<int64_t>(45LL))) {
    neg = true;
    i = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(137);
  if ((i >= n)) {
    return ben::None;
  }
  BEN_TRACE_LINE(139);
  int64_t acc = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(140);
  while ((i < n)) {
    auto b = ben::str_byte_at(t, i);
    if (((b < static_cast<int64_t>(48LL)) || (b > static_cast<int64_t>(57LL)))) {
      return ben::None;
    }
    acc = ((acc * static_cast<int64_t>(10LL)) + (b - static_cast<int64_t>(48LL)));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(146);
  if (neg) {
    acc = (static_cast<int64_t>(0LL) - acc);
  }
  BEN_TRACE_LINE(148);
  return ben::some(acc);
}

