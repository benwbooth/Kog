#include "ben_common.hpp"

ben::String ansi__esc() {
  BEN_TRACE_FN("ansi__esc", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 4);
  BEN_TRACE_LINE(4);
  return ben::str_from_byte(static_cast<int64_t>(27LL));
}

ben::String ansi__reset() {
  BEN_TRACE_FN("ansi__reset", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 6);
  BEN_TRACE_LINE(6);
  return (ben::to_str(ansi__esc()) + ben::String("[0m"));
}

ben::String ansi__bold() {
  BEN_TRACE_FN("ansi__bold", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 7);
  BEN_TRACE_LINE(7);
  return (ben::to_str(ansi__esc()) + ben::String("[1m"));
}

ben::String ansi__dim() {
  BEN_TRACE_FN("ansi__dim", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 8);
  BEN_TRACE_LINE(8);
  return (ben::to_str(ansi__esc()) + ben::String("[2m"));
}

ben::String ansi__red() {
  BEN_TRACE_FN("ansi__red", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 9);
  BEN_TRACE_LINE(9);
  return (ben::to_str(ansi__esc()) + ben::String("[31m"));
}

ben::String ansi__bold_red() {
  BEN_TRACE_FN("ansi__bold_red", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 10);
  BEN_TRACE_LINE(10);
  return (ben::to_str(ansi__esc()) + ben::String("[1;31m"));
}

ben::String ansi__green() {
  BEN_TRACE_FN("ansi__green", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 11);
  BEN_TRACE_LINE(11);
  return (ben::to_str(ansi__esc()) + ben::String("[32m"));
}

ben::String ansi__yellow() {
  BEN_TRACE_FN("ansi__yellow", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 12);
  BEN_TRACE_LINE(12);
  return (ben::to_str(ansi__esc()) + ben::String("[33m"));
}

ben::String ansi__bold_yellow() {
  BEN_TRACE_FN("ansi__bold_yellow", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 13);
  BEN_TRACE_LINE(13);
  return (ben::to_str(ansi__esc()) + ben::String("[1;33m"));
}

ben::String ansi__bold_blue() {
  BEN_TRACE_FN("ansi__bold_blue", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 14);
  BEN_TRACE_LINE(14);
  return (ben::to_str(ansi__esc()) + ben::String("[1;34m"));
}

ben::String ansi__bold_magenta() {
  BEN_TRACE_FN("ansi__bold_magenta", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 15);
  BEN_TRACE_LINE(15);
  return (ben::to_str(ansi__esc()) + ben::String("[1;35m"));
}

ben::String ansi__cyan() {
  BEN_TRACE_FN("ansi__cyan", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 16);
  BEN_TRACE_LINE(16);
  return (ben::to_str(ansi__esc()) + ben::String("[36m"));
}

ben::String ansi__bold_cyan() {
  BEN_TRACE_FN("ansi__bold_cyan", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 17);
  BEN_TRACE_LINE(17);
  return (ben::to_str(ansi__esc()) + ben::String("[1;36m"));
}

ben::String ansi__magenta() {
  BEN_TRACE_FN("ansi__magenta", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 18);
  BEN_TRACE_LINE(18);
  return (ben::to_str(ansi__esc()) + ben::String("[35m"));
}

ben::String ansi__bright_magenta() {
  BEN_TRACE_FN("ansi__bright_magenta", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 19);
  BEN_TRACE_LINE(19);
  return (ben::to_str(ansi__esc()) + ben::String("[95m"));
}

ben::String ansi__blue() {
  BEN_TRACE_FN("ansi__blue", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 20);
  BEN_TRACE_LINE(20);
  return (ben::to_str(ansi__esc()) + ben::String("[34m"));
}

ben::String ansi__url_blue() {
  BEN_TRACE_FN("ansi__url_blue", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 21);
  BEN_TRACE_LINE(21);
  return (ben::to_str(ansi__esc()) + ben::String("[4;34m"));
}

ben::String ansi__underline_red() {
  BEN_TRACE_FN("ansi__underline_red", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 22);
  BEN_TRACE_LINE(22);
  return (ben::to_str(ansi__esc()) + ben::String("[4;31m"));
}

ben::String ansi__rev_video() {
  BEN_TRACE_FN("ansi__rev_video", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 23);
  BEN_TRACE_LINE(23);
  return (ben::to_str(ansi__esc()) + ben::String("[7m"));
}

ben::String ansi__bg_dark() {
  BEN_TRACE_FN("ansi__bg_dark", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 24);
  BEN_TRACE_LINE(24);
  return (ben::to_str(ansi__esc()) + ben::String("[48;5;236m"));
}

ben::String ansi__bg_sel() {
  BEN_TRACE_FN("ansi__bg_sel", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 25);
  BEN_TRACE_LINE(25);
  return (ben::to_str(ansi__esc()) + ben::String("[48;5;24m"));
}

ben::String ansi__bold_white() {
  BEN_TRACE_FN("ansi__bold_white", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 26);
  BEN_TRACE_LINE(26);
  return (ben::to_str(ansi__esc()) + ben::String("[1;37m"));
}

ben::String ansi__dim_gray() {
  BEN_TRACE_FN("ansi__dim_gray", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 27);
  BEN_TRACE_LINE(27);
  return (ben::to_str(ansi__esc()) + ben::String("[2;37m"));
}

LineCol ansi__line_col(const ben::String& src, int64_t offset) {
  BEN_TRACE_FN("ansi__line_col", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 34);
  BEN_TRACE_LINE(35);
  auto clamped = offset;
  BEN_TRACE_LINE(36);
  if ((clamped > __ben_field_or_len(src))) {
    clamped = __ben_field_or_len(src);
  }
  BEN_TRACE_LINE(38);
  if ((clamped < static_cast<int64_t>(0LL))) {
    clamped = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(40);
  auto line = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(41);
  auto col = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(42);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(43);
  while ((i < clamped)) {
    if ((ben::str_byte_at(src, i) == static_cast<int64_t>(10LL))) {
      line += static_cast<int64_t>(1LL);
      col = static_cast<int64_t>(1LL);
    } else {
      col += static_cast<int64_t>(1LL);
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(50);
  return LineCol{line, col};
}

bool ansi__is_ben_keyword(const ben::String& word) {
  BEN_TRACE_FN("ansi__is_ben_keyword", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 54);
  BEN_TRACE_LINE(55);
  return [&]() -> bool { auto __m = (word); if (__m == ben::String("def")) { return true;
} else if (__m == ben::String("gen")) { return true;
} else if (__m == ben::String("mut")) { return true;
} else if (__m == ben::String("if")) { return true;
} else if (__m == ben::String("elif")) { return true;
} else if (__m == ben::String("else")) { return true;
} else if (__m == ben::String("while")) { return true;
} else if (__m == ben::String("for")) { return true;
} else if (__m == ben::String("in")) { return true;
} else if (__m == ben::String("match")) { return true;
} else if (__m == ben::String("struct")) { return true;
} else if (__m == ben::String("enum")) { return true;
} else if (__m == ben::String("class")) { return true;
} else if (__m == ben::String("impl")) { return true;
} else if (__m == ben::String("protocol")) { return true;
} else if (__m == ben::String("newtype")) { return true;
} else if (__m == ben::String("macro")) { return true;
} else if (__m == ben::String("import")) { return true;
} else if (__m == ben::String("from")) { return true;
} else if (__m == ben::String("return")) { return true;
} else if (__m == ben::String("yield")) { return true;
} else if (__m == ben::String("fail")) { return true;
} else if (__m == ben::String("do")) { return true;
} else if (__m == ben::String("catch")) { return true;
} else if (__m == ben::String("inherit")) { return true;
} else if (__m == ben::String("inout")) { return true;
} else if (__m == ben::String("borrowing")) { return true;
} else if (__m == ben::String("consuming")) { return true;
} else if (__m == ben::String("consume")) { return true;
} else if (__m == ben::String("and")) { return true;
} else if (__m == ben::String("or")) { return true;
} else if (__m == ben::String("not")) { return true;
} else if (__m == ben::String("as")) { return true;
} else if (__m == ben::String("true")) { return true;
} else if (__m == ben::String("false")) { return true;
} else if (__m == ben::String("extern")) { return true;
} else if (__m == ben::String("where")) { return true;
} else if (__m == ben::String("unsafe")) { return true;
} else if (__m == ben::String("async")) { return true;
} else if (__m == ben::String("await")) { return true;
} else { return false;
} }();
}

bool ansi__is_ben_type_word(const ben::String& word) {
  BEN_TRACE_FN("ansi__is_ben_type_word", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 98);
  BEN_TRACE_LINE(99);
  if (word.empty()) {
    return false;
  }
  BEN_TRACE_LINE(101);
  auto b0 = ben::str_byte_at(word, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(102);
  if (((b0 >= static_cast<int64_t>(65LL)) && (b0 <= static_cast<int64_t>(90LL)))) {
    return true;
  }
  BEN_TRACE_LINE(104);
  return [&]() -> bool { auto __m = (word); if (__m == ben::String("i8")) { return true;
} else if (__m == ben::String("i16")) { return true;
} else if (__m == ben::String("i32")) { return true;
} else if (__m == ben::String("i64")) { return true;
} else if (__m == ben::String("u8")) { return true;
} else if (__m == ben::String("u16")) { return true;
} else if (__m == ben::String("u32")) { return true;
} else if (__m == ben::String("u64")) { return true;
} else if (__m == ben::String("isize")) { return true;
} else if (__m == ben::String("usize")) { return true;
} else if (__m == ben::String("f32")) { return true;
} else if (__m == ben::String("f64")) { return true;
} else if (__m == ben::String("bool")) { return true;
} else if (__m == ben::String("str")) { return true;
} else { return false;
} }();
}

ben::String ansi__highlight_ben_line(const ben::String& line, bool color) {
  BEN_TRACE_FN("ansi__highlight_ben_line", "/home/ben/src/benos/benlang/stdlib/ansi.ben", 125);
  BEN_TRACE_LINE(126);
  if ((!color)) {
    return line;
  }
  BEN_TRACE_LINE(128);
  auto rst = ansi__reset();
  BEN_TRACE_LINE(129);
  auto kw = ansi__magenta();
  BEN_TRACE_LINE(130);
  auto ty = ansi__yellow();
  BEN_TRACE_LINE(131);
  auto st = ansi__green();
  BEN_TRACE_LINE(132);
  auto num = ansi__yellow();
  BEN_TRACE_LINE(133);
  auto fn_c = ansi__blue();
  BEN_TRACE_LINE(134);
  auto op_c = ansi__cyan();
  BEN_TRACE_LINE(135);
  auto var_c = ansi__red();
  BEN_TRACE_LINE(136);
  auto emb_c = ansi__bright_magenta();
  BEN_TRACE_LINE(137);
  auto url_c = ansi__url_blue();
  BEN_TRACE_LINE(138);
  auto cmt = ansi__dim();
  BEN_TRACE_LINE(140);
  auto n = __ben_field_or_len(line);
  BEN_TRACE_LINE(141);
  auto out = ben::String("");
  BEN_TRACE_LINE(142);
  auto i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(143);
  auto at_cmd = true;
  BEN_TRACE_LINE(144);
  while ((i < n)) {
    auto b = ben::str_byte_at(line, i);
    if (((b == static_cast<int64_t>(32LL)) || (b == static_cast<int64_t>(9LL)))) {
      out += ben::str_from_byte(b);
      i += static_cast<int64_t>(1LL);
      continue;
    }
    if ((b == static_cast<int64_t>(35LL))) {
      out += (ben::to_str(cmt) + ben::to_str(ben::ben_slice(line, i, static_cast<int64_t>(line.size()))) + ben::to_str(rst));
      break;
    }
    if (((ben::str_starts_with(ben::ben_slice(line, i, static_cast<int64_t>(line.size())), ben::String("https://")) || ben::str_starts_with(ben::ben_slice(line, i, static_cast<int64_t>(line.size())), ben::String("http://"))) || ben::str_starts_with(ben::ben_slice(line, i, static_cast<int64_t>(line.size())), ben::String("file://")))) {
      auto start = i;
      while ((i < n)) {
        auto cb = ben::str_byte_at(line, i);
        if ((((((((cb == static_cast<int64_t>(32LL)) || (cb == static_cast<int64_t>(9LL))) || (cb == static_cast<int64_t>(34LL))) || (cb == static_cast<int64_t>(39LL))) || (cb == static_cast<int64_t>(41LL))) || (cb == static_cast<int64_t>(93LL))) || (cb == static_cast<int64_t>(125LL)))) {
          break;
        }
        i += static_cast<int64_t>(1LL);
      }
      out += (ben::to_str(url_c) + ben::to_str(ben::ben_slice(line, start, i)) + ben::to_str(rst));
      at_cmd = false;
      continue;
    }
    if ((b == static_cast<int64_t>(34LL))) {
      out += (ben::to_str(st) + ben::String("\""));
      i += static_cast<int64_t>(1LL);
      while ((i < n)) {
        auto cb = ben::str_byte_at(line, i);
        if (((cb == static_cast<int64_t>(92LL)) && ((i + static_cast<int64_t>(1LL)) < n))) {
          out += (ben::to_str(op_c) + ben::to_str(ben::ben_slice(line, i, (i + static_cast<int64_t>(2LL)))) + ben::to_str(st));
          i += static_cast<int64_t>(2LL);
          continue;
        }
        if ((cb == static_cast<int64_t>(36LL))) {
          if ((((i + static_cast<int64_t>(1LL)) < n) && (ben::str_byte_at(line, (i + static_cast<int64_t>(1LL))) == static_cast<int64_t>(123LL)))) {
            auto start = i;
            i += static_cast<int64_t>(2LL);
            while (((i < n) && (ben::str_byte_at(line, i) != static_cast<int64_t>(125LL)))) {
              i += static_cast<int64_t>(1LL);
            }
            if ((i < n)) {
              i += static_cast<int64_t>(1LL);
            }
            out += (ben::to_str(emb_c) + ben::to_str(ben::ben_slice(line, start, i)) + ben::to_str(st));
            continue;
          } else {
            if ((((i + static_cast<int64_t>(1LL)) < n) && string__is_alpha_byte(ben::str_byte_at(line, (i + static_cast<int64_t>(1LL)))))) {
              auto start = i;
              i += static_cast<int64_t>(1LL);
              while (((i < n) && string__is_ident_byte(ben::str_byte_at(line, i)))) {
                i += static_cast<int64_t>(1LL);
              }
              out += (ben::to_str(emb_c) + ben::to_str(ben::ben_slice(line, start, i)) + ben::to_str(st));
              continue;
            }
          }
        }
        if ((cb == static_cast<int64_t>(34LL))) {
          out += (ben::String("\"") + ben::to_str(rst));
          i += static_cast<int64_t>(1LL);
          break;
        }
        out += ben::str_from_byte(cb);
        i += static_cast<int64_t>(1LL);
      }
      out += rst;
      at_cmd = false;
      continue;
    }
    if ((b == static_cast<int64_t>(39LL))) {
      auto start = i;
      i += static_cast<int64_t>(1LL);
      while ((i < n)) {
        auto cb = ben::str_byte_at(line, i);
        if ((cb == static_cast<int64_t>(39LL))) {
          i += static_cast<int64_t>(1LL);
          break;
        }
        i += static_cast<int64_t>(1LL);
      }
      out += (ben::to_str(st) + ben::to_str(ben::ben_slice(line, start, i)) + ben::to_str(rst));
      at_cmd = false;
      continue;
    }
    if ((b == static_cast<int64_t>(36LL))) {
      auto start = i;
      i += static_cast<int64_t>(1LL);
      if (((i < n) && (ben::str_byte_at(line, i) == static_cast<int64_t>(123LL)))) {
        while (((i < n) && (ben::str_byte_at(line, i) != static_cast<int64_t>(125LL)))) {
          i += static_cast<int64_t>(1LL);
        }
        if ((i < n)) {
          i += static_cast<int64_t>(1LL);
        }
      } else {
        while (((i < n) && string__is_ident_byte(ben::str_byte_at(line, i)))) {
          i += static_cast<int64_t>(1LL);
        }
      }
      out += (ben::to_str(var_c) + ben::to_str(ben::ben_slice(line, start, i)) + ben::to_str(rst));
      at_cmd = false;
      continue;
    }
    if ((((b == static_cast<int64_t>(45LL)) && ((i + static_cast<int64_t>(1LL)) < n)) && (string__is_alpha_byte(ben::str_byte_at(line, (i + static_cast<int64_t>(1LL)))) || (ben::str_byte_at(line, (i + static_cast<int64_t>(1LL))) == static_cast<int64_t>(45LL))))) {
      auto start = i;
      i += static_cast<int64_t>(1LL);
      while ((i < n)) {
        auto cb = ben::str_byte_at(line, i);
        if ((string__is_ident_byte(cb) || (cb == static_cast<int64_t>(45LL)))) {
          i += static_cast<int64_t>(1LL);
        } else {
          break;
        }
      }
      out += (ben::to_str(op_c) + ben::to_str(ben::ben_slice(line, start, i)) + ben::to_str(rst));
      at_cmd = false;
      continue;
    }
    if (string__is_digit_byte(b)) {
      auto start = i;
      while ((i < n)) {
        auto cb = ben::str_byte_at(line, i);
        if ((string__is_ident_byte(cb) || (cb == static_cast<int64_t>(46LL)))) {
          i += static_cast<int64_t>(1LL);
        } else {
          break;
        }
      }
      out += (ben::to_str(num) + ben::to_str(ben::ben_slice(line, start, i)) + ben::to_str(rst));
      at_cmd = false;
      continue;
    }
    if (((string__is_alpha_byte(b) || (b == static_cast<int64_t>(64LL))) || (b == static_cast<int64_t>(95LL)))) {
      auto start = i;
      i += static_cast<int64_t>(1LL);
      while (((i < n) && string__is_ident_byte(ben::str_byte_at(line, i)))) {
        i += static_cast<int64_t>(1LL);
      }
      auto word = ben::ben_slice(line, start, i);
      if (ben::str_starts_with(word, ben::String("@"))) {
        out += (ben::to_str(ty) + ben::to_str(word) + ben::to_str(rst));
      } else {
        if (((word == ben::String("true")) || (word == ben::String("false")))) {
          out += (ben::to_str(num) + ben::to_str(word) + ben::to_str(rst));
        } else {
          if (ansi__is_ben_keyword(word)) {
            out += (ben::to_str(kw) + ben::to_str(word) + ben::to_str(rst));
          } else {
            if (ansi__is_ben_type_word(word)) {
              out += (ben::to_str(ty) + ben::to_str(word) + ben::to_str(rst));
            } else {
              if (at_cmd) {
                out += (ben::to_str(fn_c) + ben::to_str(word) + ben::to_str(rst));
              } else {
                if (((start > static_cast<int64_t>(0LL)) && (ben::str_byte_at(line, (start - static_cast<int64_t>(1LL))) == static_cast<int64_t>(46LL)))) {
                  out += (ben::to_str(op_c) + ben::to_str(word) + ben::to_str(rst));
                } else {
                  out += word;
                }
              }
            }
          }
        }
      }
      at_cmd = false;
      continue;
    }
    if ((((b == static_cast<int64_t>(124LL)) || (b == static_cast<int64_t>(59LL))) || (b == static_cast<int64_t>(38LL)))) {
      out += (ben::to_str(op_c) + ben::to_str(ben::str_from_byte(b)) + ben::to_str(rst));
      at_cmd = true;
      i += static_cast<int64_t>(1LL);
      continue;
    }
    if (((((((((((b == static_cast<int64_t>(45LL)) || (b == static_cast<int64_t>(61LL))) || (b == static_cast<int64_t>(33LL))) || (b == static_cast<int64_t>(63LL))) || (b == static_cast<int64_t>(60LL))) || (b == static_cast<int64_t>(62LL))) || (b == static_cast<int64_t>(43LL))) || (b == static_cast<int64_t>(42LL))) || (b == static_cast<int64_t>(47LL))) || (b == static_cast<int64_t>(58LL)))) {
      out += (ben::to_str(op_c) + ben::to_str(ben::str_from_byte(b)) + ben::to_str(rst));
      i += static_cast<int64_t>(1LL);
      continue;
    }
    if (((((((((b == static_cast<int64_t>(40LL)) || (b == static_cast<int64_t>(41LL))) || (b == static_cast<int64_t>(91LL))) || (b == static_cast<int64_t>(93LL))) || (b == static_cast<int64_t>(123LL))) || (b == static_cast<int64_t>(125LL))) || (b == static_cast<int64_t>(44LL))) || (b == static_cast<int64_t>(46LL)))) {
      out += (ben::to_str(cmt) + ben::to_str(ben::str_from_byte(b)) + ben::to_str(rst));
      i += static_cast<int64_t>(1LL);
      continue;
    }
    out += ben::str_from_byte(b);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(296);
  return out;
}

