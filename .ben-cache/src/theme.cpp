#include "ben_common.hpp"

KogTheme theme__dark_theme() {
  BEN_TRACE_FN("theme__dark_theme", "src/theme.ben", 25);
  BEN_TRACE_LINE(26);
  return KogTheme{ui__rgb(static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(20LL)), ui__rgb(static_cast<int64_t>(13LL), static_cast<int64_t>(17LL), static_cast<int64_t>(26LL)), ui__rgb(static_cast<int64_t>(10LL), static_cast<int64_t>(13LL), static_cast<int64_t>(20LL)), ui__rgb(static_cast<int64_t>(20LL), static_cast<int64_t>(25LL), static_cast<int64_t>(38LL)), ui__rgb(static_cast<int64_t>(28LL), static_cast<int64_t>(35LL), static_cast<int64_t>(53LL)), ui__rgb(static_cast<int64_t>(36LL), static_cast<int64_t>(45LL), static_cast<int64_t>(68LL)), ui__rgb(static_cast<int64_t>(19LL), static_cast<int64_t>(36LL), static_cast<int64_t>(66LL)), ui__rgb(static_cast<int64_t>(37LL), static_cast<int64_t>(46LL), static_cast<int64_t>(68LL)), ui__rgb(static_cast<int64_t>(238LL), static_cast<int64_t>(242LL), static_cast<int64_t>(249LL)), ui__rgb(static_cast<int64_t>(144LL), static_cast<int64_t>(156LL), static_cast<int64_t>(180LL)), ui__rgb(static_cast<int64_t>(92LL), static_cast<int64_t>(104LL), static_cast<int64_t>(128LL)), ui__rgb(static_cast<int64_t>(59LL), static_cast<int64_t>(130LL), static_cast<int64_t>(246LL)), ui__rgb(static_cast<int64_t>(96LL), static_cast<int64_t>(165LL), static_cast<int64_t>(250LL)), ui__rgb(static_cast<int64_t>(80LL), static_cast<int64_t>(200LL), static_cast<int64_t>(239LL)), ui__rgb(static_cast<int64_t>(52LL), static_cast<int64_t>(211LL), static_cast<int64_t>(153LL)), ui__rgb(static_cast<int64_t>(251LL), static_cast<int64_t>(191LL), static_cast<int64_t>(36LL)), ui__rgb(static_cast<int64_t>(248LL), static_cast<int64_t>(113LL), static_cast<int64_t>(113LL)), ui__rgb(static_cast<int64_t>(245LL), static_cast<int64_t>(247LL), static_cast<int64_t>(252LL)), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL))};
}

Color theme__scale_color(const Color& c, int64_t num, int64_t den) {
  BEN_TRACE_FN("theme__scale_color", "src/theme.ben", 47);
  BEN_TRACE_LINE(48);
  if ((den <= static_cast<int64_t>(0LL))) {
    return c;
  }
  BEN_TRACE_LINE(50);
  auto r = ((c.r * num) / den);
  BEN_TRACE_LINE(51);
  auto g = ((c.g * num) / den);
  BEN_TRACE_LINE(52);
  auto b = ((c.b * num) / den);
  BEN_TRACE_LINE(53);
  if ((r > static_cast<int64_t>(255LL))) {
    r = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(55);
  if ((g > static_cast<int64_t>(255LL))) {
    g = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(57);
  if ((b > static_cast<int64_t>(255LL))) {
    b = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(59);
  if ((r < static_cast<int64_t>(0LL))) {
    r = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(61);
  if ((g < static_cast<int64_t>(0LL))) {
    g = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(63);
  if ((b < static_cast<int64_t>(0LL))) {
    b = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(65);
  return ui__rgba(r, g, b, c.a);
}

ben::String theme__format_duration(int64_t secs) {
  BEN_TRACE_FN("theme__format_duration", "src/theme.ben", 67);
  BEN_TRACE_LINE(68);
  auto s = secs;
  BEN_TRACE_LINE(69);
  if ((s < static_cast<int64_t>(0LL))) {
    s = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(71);
  auto h = (s / static_cast<int64_t>(3600LL));
  BEN_TRACE_LINE(72);
  auto m = ((s % static_cast<int64_t>(3600LL)) / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(73);
  auto rem = (s % static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(74);
  auto ss = ben::to_str(rem);
  BEN_TRACE_LINE(75);
  if ((rem < static_cast<int64_t>(10LL))) {
    ss = (ben::String("0") + ben::to_str(rem));
  }
  BEN_TRACE_LINE(77);
  if ((h > static_cast<int64_t>(0LL))) {
    auto mm = ben::to_str(m);
    if ((m < static_cast<int64_t>(10LL))) {
      mm = (ben::String("0") + ben::to_str(m));
    }
    return (ben::to_str(h) + ben::String(":") + ben::to_str(mm) + ben::String(":") + ben::to_str(ss));
  }
  BEN_TRACE_LINE(82);
  return (ben::to_str(m) + ben::String(":") + ben::to_str(ss));
}

Color theme__swatch(int64_t idx) {
  BEN_TRACE_FN("theme__swatch", "src/theme.ben", 84);
  BEN_TRACE_LINE(85);
  auto k = (idx % static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(86);
  if ((k == static_cast<int64_t>(0LL))) {
    return ui__rgb(static_cast<int64_t>(59LL), static_cast<int64_t>(130LL), static_cast<int64_t>(246LL));
  } else {
    if ((k == static_cast<int64_t>(1LL))) {
      return ui__rgb(static_cast<int64_t>(80LL), static_cast<int64_t>(200LL), static_cast<int64_t>(239LL));
    } else {
      if ((k == static_cast<int64_t>(2LL))) {
        return ui__rgb(static_cast<int64_t>(139LL), static_cast<int64_t>(92LL), static_cast<int64_t>(246LL));
      } else {
        if ((k == static_cast<int64_t>(3LL))) {
          return ui__rgb(static_cast<int64_t>(236LL), static_cast<int64_t>(72LL), static_cast<int64_t>(153LL));
        } else {
          if ((k == static_cast<int64_t>(4LL))) {
            return ui__rgb(static_cast<int64_t>(16LL), static_cast<int64_t>(185LL), static_cast<int64_t>(129LL));
          } else {
            if ((k == static_cast<int64_t>(5LL))) {
              return ui__rgb(static_cast<int64_t>(245LL), static_cast<int64_t>(158LL), static_cast<int64_t>(11LL));
            } else {
              if ((k == static_cast<int64_t>(6LL))) {
                return ui__rgb(static_cast<int64_t>(239LL), static_cast<int64_t>(68LL), static_cast<int64_t>(68LL));
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(100);
  return ui__rgb(static_cast<int64_t>(99LL), static_cast<int64_t>(102LL), static_cast<int64_t>(241LL));
}

int64_t theme__str_hash(const ben::String& s) {
  BEN_TRACE_FN("theme__str_hash", "src/theme.ben", 102);
  BEN_TRACE_LINE(103);
  int64_t h = static_cast<int64_t>(5381LL);
  BEN_TRACE_LINE(104);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(105);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(106);
  while ((i < n)) {
    h = (((h * static_cast<int64_t>(33LL)) + ben::str_byte_at(s, i)) % static_cast<int64_t>(1000000007LL));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(109);
  if ((h < static_cast<int64_t>(0LL))) {
    h = (static_cast<int64_t>(0LL) - h);
  }
  BEN_TRACE_LINE(111);
  return h;
}

ben::String theme__truncate_text(const ben::String& s, int64_t max_chars) {
  BEN_TRACE_FN("theme__truncate_text", "src/theme.ben", 113);
  BEN_TRACE_LINE(114);
  if (((__ben_field_or_len(s) <= max_chars) || (max_chars <= static_cast<int64_t>(3LL)))) {
    return s;
  }
  BEN_TRACE_LINE(116);
  auto cut = (max_chars - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(117);
  while ((((cut > static_cast<int64_t>(0LL)) && (ben::str_byte_at(s, cut) >= static_cast<int64_t>(128LL))) && (ben::str_byte_at(s, cut) < static_cast<int64_t>(192LL)))) {
    cut -= static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(119);
  return (ben::to_str(ben::ben_slice(s, static_cast<int64_t>(0LL), cut)) + ben::String("…"));
}

