#include "ben_common.hpp"

bool json___is_ws(int64_t b) {
  BEN_TRACE_FN("json___is_ws", "/home/ben/src/benos/benlang/stdlib/json.ben", 9);
  BEN_TRACE_LINE(10);
  return ((((b == static_cast<int64_t>(32LL)) || (b == static_cast<int64_t>(9LL))) || (b == static_cast<int64_t>(10LL))) || (b == static_cast<int64_t>(13LL)));
}

ben::String json__quote(const ben::String& s) {
  BEN_TRACE_FN("json__quote", "/home/ben/src/benos/benlang/stdlib/json.ben", 13);
  BEN_TRACE_LINE(14);
  auto out = ben::String("\"");
  BEN_TRACE_LINE(15);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(16);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(17);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b == static_cast<int64_t>(34LL))) {
      out += ben::String("\\\"");
    } else {
      if ((b == static_cast<int64_t>(92LL))) {
        out += ben::String("\\\\");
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
  BEN_TRACE_LINE(32);
  out += ben::String("\"");
  BEN_TRACE_LINE(33);
  return out;
}

ben::Result<ben::String, ParseError> json__get(const ben::String& raw, const ben::String& key) {
  BEN_TRACE_FN("json__get", "/home/ben/src/benos/benlang/stdlib/json.ben", 36);
  BEN_TRACE_LINE(37);
  auto needle = (ben::String("\"") + ben::to_str(key) + ben::String("\""));
  BEN_TRACE_LINE(38);
  auto n = __ben_field_or_len(raw);
  BEN_TRACE_LINE(39);
  auto nl = __ben_field_or_len(needle);
  BEN_TRACE_LINE(40);
  int64_t pos = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(41);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(42);
  while (((i + nl) <= n)) {
    auto matched = true;
    int64_t k = static_cast<int64_t>(0LL);
    while ((k < nl)) {
      if ((ben::str_byte_at(raw, (i + k)) != ben::str_byte_at(needle, k))) {
        matched = false;
        break;
      }
      k += static_cast<int64_t>(1LL);
    }
    if (matched) {
      auto j = (i + nl);
      while (((j < n) && json___is_ws(ben::str_byte_at(raw, j)))) {
        j += static_cast<int64_t>(1LL);
      }
      if (((j < n) && (ben::str_byte_at(raw, j) == static_cast<int64_t>(58LL)))) {
        pos = (j + static_cast<int64_t>(1LL));
        break;
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(58);
  if ((pos < static_cast<int64_t>(0LL))) {
    return __ben_try_err((ben::String("missing json key: ") + ben::to_str(key)));
  }
  BEN_TRACE_LINE(60);
  while (((pos < n) && json___is_ws(ben::str_byte_at(raw, pos)))) {
    pos += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(62);
  if ((pos >= n)) {
    return __ben_try_err(ben::String("empty json value"));
  }
  BEN_TRACE_LINE(64);
  if ((ben::str_byte_at(raw, pos) == static_cast<int64_t>(34LL))) {
    pos += static_cast<int64_t>(1LL);
    auto out = ben::String("");
    while (((pos < n) && (ben::str_byte_at(raw, pos) != static_cast<int64_t>(34LL)))) {
      auto b = ben::str_byte_at(raw, pos);
      if (((b == static_cast<int64_t>(92LL)) && ((pos + static_cast<int64_t>(1LL)) < n))) {
        pos += static_cast<int64_t>(1LL);
        auto c = ben::str_byte_at(raw, pos);
        if ((c == static_cast<int64_t>(110LL))) {
          out += ben::String("\n");
        } else {
          if ((c == static_cast<int64_t>(114LL))) {
            out += ben::String("\r");
          } else {
            if ((c == static_cast<int64_t>(116LL))) {
              out += ben::String("\t");
            } else {
              out += ben::str_from_byte(c);
            }
          }
        }
      } else {
        out += ben::str_from_byte(b);
      }
      pos += static_cast<int64_t>(1LL);
    }
    return out;
  }
  BEN_TRACE_LINE(84);
  auto vs = pos;
  BEN_TRACE_LINE(85);
  while ((pos < n)) {
    auto b = ben::str_byte_at(raw, pos);
    if (((((((b == static_cast<int64_t>(44LL)) || (b == static_cast<int64_t>(125LL))) || (b == static_cast<int64_t>(93LL))) || (b == static_cast<int64_t>(32LL))) || (b == static_cast<int64_t>(10LL))) || (b == static_cast<int64_t>(13LL)))) {
      break;
    }
    pos += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(90);
  return ben::ben_slice(raw, vs, pos);
}

Json json__parse(const ben::String& raw) {
  BEN_TRACE_FN("json__parse", "/home/ben/src/benos/benlang/stdlib/json.ben", 94);
  BEN_TRACE_LINE(95);
  return Json{raw, (!raw.trim().empty())};
}

Json json__json(const ben::String& raw) {
  BEN_TRACE_FN("json__json", "/home/ben/src/benos/benlang/stdlib/json.ben", 98);
  BEN_TRACE_LINE(99);
  return json__parse(raw);
}

ben::Result<ben::String, ParseError> json__field(const ben::String& raw, const ben::String& key) {
  BEN_TRACE_FN("json__field", "/home/ben/src/benos/benlang/stdlib/json.ben", 151);
  BEN_TRACE_LINE(152);
  return json__get(raw, key);
}

ben::String json__kv(const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("json__kv", "/home/ben/src/benos/benlang/stdlib/json.ben", 155);
  BEN_TRACE_LINE(156);
  return (ben::to_str(json__quote(key)) + ben::String(":") + ben::to_str(json__quote(val)));
}

ben::String json__kv_int(const ben::String& key, int64_t val) {
  BEN_TRACE_FN("json__kv_int", "/home/ben/src/benos/benlang/stdlib/json.ben", 159);
  BEN_TRACE_LINE(160);
  return (ben::to_str(json__quote(key)) + ben::String(":") + ben::to_str(val));
}

ben::String json__kv_bool(const ben::String& key, bool val) {
  BEN_TRACE_FN("json__kv_bool", "/home/ben/src/benos/benlang/stdlib/json.ben", 163);
  BEN_TRACE_LINE(164);
  return (ben::to_str(json__quote(key)) + ben::String(":") + ben::to_str(val));
}

ben::String json__obj(const ben::Array<ben::String>& fields) {
  BEN_TRACE_FN("json__obj", "/home/ben/src/benos/benlang/stdlib/json.ben", 167);
  BEN_TRACE_LINE(168);
  return (ben::String("{") + ben::to_str(ben::str_join(fields, ben::String(","))) + ben::String("}"));
}

ben::String json__arr(const ben::Array<ben::String>& items) {
  BEN_TRACE_FN("json__arr", "/home/ben/src/benos/benlang/stdlib/json.ben", 171);
  BEN_TRACE_LINE(172);
  return (ben::String("[") + ben::to_str(ben::str_join(items, ben::String(","))) + ben::String("]"));
}

