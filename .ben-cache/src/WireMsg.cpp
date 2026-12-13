#include "ben_common.hpp"

void WireMsg__push_u32(WireMsg& self, int64_t v) {
  BEN_TRACE_FN("WireMsg__push_u32", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 96);
  BEN_TRACE_LINE(97);
  self.words.push_back(v);
}

void WireMsg__push_str(WireMsg& self, const ben::String& s) {
  BEN_TRACE_FN("WireMsg__push_str", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 99);
  BEN_TRACE_LINE(100);
  auto len = (__ben_field_or_len(s) + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(101);
  self.words.push_back(len);
  BEN_TRACE_LINE(102);
  auto wcount = ((len + static_cast<int64_t>(3LL)) / static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(103);
  {
    auto cp = ben::ffi_cstr(s);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < wcount)) {
      int64_t word = static_cast<int64_t>(0LL);
      int64_t b = static_cast<int64_t>(0LL);
      while ((b < static_cast<int64_t>(4LL))) {
        auto idx = ((i * static_cast<int64_t>(4LL)) + b);
        int64_t ch = static_cast<int64_t>(0LL);
        if ((idx < __ben_field_or_len(s))) {
          ch = ben::ffi_read_u8(cp, idx);
        }
        int64_t shift = static_cast<int64_t>(1LL);
        if ((b == static_cast<int64_t>(1LL))) {
          shift = static_cast<int64_t>(256LL);
        } else {
          if ((b == static_cast<int64_t>(2LL))) {
            shift = static_cast<int64_t>(65536LL);
          } else {
            if ((b == static_cast<int64_t>(3LL))) {
              shift = static_cast<int64_t>(16777216LL);
            }
          }
        }
        word += (ch * shift);
        b += static_cast<int64_t>(1LL);
      }
      self.words.push_back(word);
      i += static_cast<int64_t>(1LL);
    }
  }
}

ben::Array<int64_t> WireMsg__finish(WireMsg& self) {
  BEN_TRACE_FN("WireMsg__finish", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 126);
  BEN_TRACE_LINE(127);
  auto byte_len = (__ben_field_or_len(self.words) * static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(128);
  auto op = (ben::get_idx<1>(self.words) % static_cast<int64_t>(65536LL));
  BEN_TRACE_LINE(129);
  self.words.set(static_cast<int64_t>(1LL), ((byte_len * static_cast<int64_t>(65536LL)) + op));
  BEN_TRACE_LINE(130);
  return self.words;
}

