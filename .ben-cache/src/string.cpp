#include "ben_common.hpp"

bool string__is_blank(const ben::String& s) {
  BEN_TRACE_FN("string__is_blank", "/home/ben/src/benos/benlang/stdlib/string.ben", 4);
  BEN_TRACE_LINE(5);
  return s.trim().empty();
}

ben::Array<ben::String> string__split(const ben::String& s, const ben::String& sep) {
  BEN_TRACE_FN("string__split", "/home/ben/src/benos/benlang/stdlib/string.ben", 8);
  BEN_TRACE_LINE(8);
  return ben::str_split(s, sep);
}

ben::String string__join(const ben::Array<ben::String>& xs, const ben::String& sep) {
  BEN_TRACE_FN("string__join", "/home/ben/src/benos/benlang/stdlib/string.ben", 11);
  BEN_TRACE_LINE(11);
  return ben::str_join(xs, sep);
}

ben::String string__repeat(const ben::String& s, int64_t n) {
  BEN_TRACE_FN("string__repeat", "/home/ben/src/benos/benlang/stdlib/string.ben", 14);
  BEN_TRACE_LINE(14);
  return ben::str_repeat(s, n);
}

bool string__has_prefix(const ben::String& s, const ben::String& pfx) {
  BEN_TRACE_FN("string__has_prefix", "/home/ben/src/benos/benlang/stdlib/string.ben", 17);
  BEN_TRACE_LINE(17);
  return ben::str_starts_with(s, pfx);
}

bool string__has_suffix(const ben::String& s, const ben::String& sfx) {
  BEN_TRACE_FN("string__has_suffix", "/home/ben/src/benos/benlang/stdlib/string.ben", 20);
  BEN_TRACE_LINE(20);
  return ben::str_ends_with(s, sfx);
}

bool string__contains(const ben::String& s, const ben::String& sub) {
  BEN_TRACE_FN("string__contains", "/home/ben/src/benos/benlang/stdlib/string.ben", 23);
  BEN_TRACE_LINE(23);
  return ben::str_contains(s, sub);
}

int64_t string__index_of(const ben::String& s, const ben::String& needle) {
  BEN_TRACE_FN("string__index_of", "/home/ben/src/benos/benlang/stdlib/string.ben", 26);
  BEN_TRACE_LINE(27);
  if ((__ben_field_or_len(needle) == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(29);
  if ((!ben::str_contains(s, needle))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(31);
  auto parts = ben::str_split(s, needle);
  BEN_TRACE_LINE(32);
  return __ben_field_or_len(ben::get_idx<0>(parts));
}

ben::String string__replace_all(const ben::String& s, const ben::Array<ben::String>& pairs) {
  BEN_TRACE_FN("string__replace_all", "/home/ben/src/benos/benlang/stdlib/string.ben", 35);
  BEN_TRACE_LINE(36);
  auto cur = s;
  BEN_TRACE_LINE(37);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(38);
  while (((i + static_cast<int64_t>(1LL)) < __ben_field_or_len(pairs))) {
    cur = string__join(string__split(cur, pairs[i]), pairs[(i + static_cast<int64_t>(1LL))]);
    i += static_cast<int64_t>(2LL);
  }
  BEN_TRACE_LINE(41);
  return cur;
}

ben::String string__replace(const ben::String& s, const ben::Array<ben::String>& pairs) {
  BEN_TRACE_FN("string__replace", "/home/ben/src/benos/benlang/stdlib/string.ben", 45);
  BEN_TRACE_LINE(46);
  return string__replace_all(s, pairs);
}

ben::String string__substr(const ben::String& s, int64_t start, int64_t end_idx) {
  BEN_TRACE_FN("string__substr", "/home/ben/src/benos/benlang/stdlib/string.ben", 49);
  BEN_TRACE_LINE(50);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(51);
  auto hi = end_idx;
  BEN_TRACE_LINE(52);
  if ((hi > n)) {
    hi = ben::move(n);
  }
  BEN_TRACE_LINE(54);
  auto i = start;
  BEN_TRACE_LINE(55);
  if ((i < static_cast<int64_t>(0LL))) {
    i = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(57);
  auto out = ben::String("");
  BEN_TRACE_LINE(58);
  while ((i < hi)) {
    out = (out + ben::str_from_byte(ben::str_byte_at(s, i)));
    i = (i + static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(61);
  return out;
}

ben::String string__strip_prefix(const ben::String& s, const ben::String& pfx) {
  BEN_TRACE_FN("string__strip_prefix", "/home/ben/src/benos/benlang/stdlib/string.ben", 64);
  BEN_TRACE_LINE(65);
  return [&]() -> ben::String { if (string__has_prefix(s, pfx)) { return ben::ben_slice(s, __ben_field_or_len(pfx), static_cast<int64_t>(s.size()));
} else { return s;
} }();
}

bool string__is_alpha_byte(int64_t b) {
  BEN_TRACE_FN("string__is_alpha_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 71);
  BEN_TRACE_LINE(72);
  return ((((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL)))) || (b == static_cast<int64_t>(95LL)));
}

bool string__is_digit_byte(int64_t b) {
  BEN_TRACE_FN("string__is_digit_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 74);
  BEN_TRACE_LINE(75);
  return ((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)));
}

bool string__is_ident_byte(int64_t b) {
  BEN_TRACE_FN("string__is_ident_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 77);
  BEN_TRACE_LINE(78);
  return (string__is_alpha_byte(b) || string__is_digit_byte(b));
}

bool string__is_space_byte(int64_t b) {
  BEN_TRACE_FN("string__is_space_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 80);
  BEN_TRACE_LINE(81);
  return (((b == static_cast<int64_t>(32LL)) || (b == static_cast<int64_t>(9LL))) || (b == static_cast<int64_t>(13LL)));
}

bool string__is_hex_byte(int64_t b) {
  BEN_TRACE_FN("string__is_hex_byte", "/home/ben/src/benos/benlang/stdlib/string.ben", 83);
  BEN_TRACE_LINE(84);
  return ((string__is_digit_byte(b) || ((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(70LL)))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(102LL))));
}

ben::String string__pad_left(const ben::String& s, int64_t w) {
  BEN_TRACE_FN("string__pad_left", "/home/ben/src/benos/benlang/stdlib/string.ben", 87);
  BEN_TRACE_LINE(88);
  if ((__ben_field_or_len(s) >= w)) {
    return s;
  }
  BEN_TRACE_LINE(90);
  return (string__repeat(ben::String(" "), (w - __ben_field_or_len(s))) + s);
}

ben::String string__pad_right(const ben::String& s, int64_t w) {
  BEN_TRACE_FN("string__pad_right", "/home/ben/src/benos/benlang/stdlib/string.ben", 93);
  BEN_TRACE_LINE(94);
  if ((__ben_field_or_len(s) >= w)) {
    return s;
  }
  BEN_TRACE_LINE(96);
  return (s + string__repeat(ben::String(" "), (w - __ben_field_or_len(s))));
}

ben::String string__to_ascii_lower(const ben::String& s) {
  BEN_TRACE_FN("string__to_ascii_lower", "/home/ben/src/benos/benlang/stdlib/string.ben", 176);
  BEN_TRACE_LINE(177);
  auto out = ben::String("");
  BEN_TRACE_LINE(178);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(179);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(180);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if (((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL)))) {
      out += ben::str_from_byte((b + static_cast<int64_t>(32LL)));
    } else {
      out += ben::str_from_byte(b);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(187);
  return out;
}

ben::String string__escape_c(const ben::String& s) {
  BEN_TRACE_FN("string__escape_c", "/home/ben/src/benos/benlang/stdlib/string.ben", 190);
  BEN_TRACE_LINE(191);
  auto out = ben::String("");
  BEN_TRACE_LINE(192);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(193);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(194);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b == static_cast<int64_t>(92LL))) {
      out += ben::String("\\\\");
    } else {
      if ((b == static_cast<int64_t>(34LL))) {
        out += ben::String("\\\"");
      } else {
        if ((b == static_cast<int64_t>(10LL))) {
          out += ben::String("\\n");
        } else {
          if ((b == static_cast<int64_t>(13LL))) {
            out += ben::String("\\r");
          } else {
            if ((b == static_cast<int64_t>(9LL))) {
              out += ben::String("\\t");
            } else {
              out += ben::str_from_byte(b);
            }
          }
        }
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(209);
  return out;
}

int64_t string__parse_i64(const ben::String& s, int64_t default_val) {
  BEN_TRACE_FN("string__parse_i64", "/home/ben/src/benos/benlang/stdlib/string.ben", 212);
  BEN_TRACE_LINE(213);
  auto t = s.trim();
  BEN_TRACE_LINE(214);
  auto n = __ben_field_or_len(t);
  BEN_TRACE_LINE(215);
  if ((n == static_cast<int64_t>(0LL))) {
    return default_val;
  }
  BEN_TRACE_LINE(217);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(218);
  auto neg = false;
  BEN_TRACE_LINE(219);
  if ((ben::str_byte_at(t, static_cast<int64_t>(0LL)) == static_cast<int64_t>(45LL))) {
    neg = true;
    i = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(222);
  if ((i >= n)) {
    return default_val;
  }
  BEN_TRACE_LINE(224);
  int64_t acc = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(225);
  while ((i < n)) {
    auto b = ben::str_byte_at(t, i);
    if ((!string__is_digit_byte(b))) {
      return default_val;
    }
    acc = ((acc * static_cast<int64_t>(10LL)) + (b - static_cast<int64_t>(48LL)));
    i = (i + static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(231);
  if (neg) {
    return (static_cast<int64_t>(0LL) - acc);
  }
  BEN_TRACE_LINE(233);
  return acc;
}

