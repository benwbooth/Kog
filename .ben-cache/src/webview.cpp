#include "ben_common.hpp"

ben::String webview___cef_find_lib() {
  BEN_TRACE_FN("webview___cef_find_lib", "/home/ben/src/benos/benlang/stdlib/webview.ben", 42);
  BEN_TRACE_LINE(43);
  auto env_dir = env__get_env_or(ben::String("BEN_CEF_DIR"), ben::String(""));
  BEN_TRACE_LINE(44);
  if ((!env_dir.empty())) {
    auto p1 = (ben::to_str(env_dir) + ben::String("/libcef.so"));
    if (fs__path_exists(p1)) {
      return p1;
    }
    auto p2 = (ben::to_str(env_dir) + ben::String("/Release/libcef.so"));
    if (fs__path_exists(p2)) {
      return p2;
    }
    auto p3 = (ben::to_str(env_dir) + ben::String("/lib/libcef.so"));
    if (fs__path_exists(p3)) {
      return p3;
    }
  }
  BEN_TRACE_LINE(55);
  auto r = process__run_sh(ben::String("ls -1 /ben/store/*cef*/lib/libcef.so /nix/store/*cef-binary*/Release/libcef.so /usr/lib/libcef.so /usr/local/lib/libcef.so 2>/dev/null | head -n 1"));
  BEN_TRACE_LINE(56);
  if (static_cast<bool>(r)) {
    auto found = r.value_or(ben::String("")).trim();
    if ((!found.empty())) {
      return found;
    }
  }
  BEN_TRACE_LINE(60);
  return ben::String("libcef.so");
}

CefInfo webview__cef_probe() {
  BEN_TRACE_FN("webview__cef_probe", "/home/ben/src/benos/benlang/stdlib/webview.ben", 63);
  BEN_TRACE_LINE(64);
  auto lib_path = webview___cef_find_lib();
  BEN_TRACE_LINE(65);
  int64_t handle = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(66);
  auto ver = ben::String("");
  BEN_TRACE_LINE(67);
  auto chrome_ver = ben::String("");
  BEN_TRACE_LINE(68);
  auto ok = false;
  BEN_TRACE_LINE(69);
  {
    auto h = ben::ffi_dlopen(lib_path);
    if ((h != static_cast<int64_t>(0LL))) {
      handle = h;
      auto fn_ver = ben::ffi_dlsym(h, ben::String("cef_version_info"));
      auto fn_init = ben::ffi_dlsym(h, ben::String("cef_initialize"));
      auto fn_loop = ben::ffi_dlsym(h, ben::String("cef_do_message_loop_work"));
      if ((((fn_ver != static_cast<int64_t>(0LL)) && (fn_init != static_cast<int64_t>(0LL))) && (fn_loop != static_cast<int64_t>(0LL)))) {
        ok = true;
        auto v0 = ben::ffi_call1(fn_ver, static_cast<int64_t>(0LL));
        auto v1 = ben::ffi_call1(fn_ver, static_cast<int64_t>(1LL));
        auto v2 = ben::ffi_call1(fn_ver, static_cast<int64_t>(2LL));
        auto c0 = ben::ffi_call1(fn_ver, static_cast<int64_t>(4LL));
        auto c1 = ben::ffi_call1(fn_ver, static_cast<int64_t>(5LL));
        auto c2 = ben::ffi_call1(fn_ver, static_cast<int64_t>(6LL));
        auto c3 = ben::ffi_call1(fn_ver, static_cast<int64_t>(7LL));
        ver = (ben::to_str(v0) + ben::String(".") + ben::to_str(v1) + ben::String(".") + ben::to_str(v2));
        chrome_ver = (ben::to_str(c0) + ben::String(".") + ben::to_str(c1) + ben::String(".") + ben::to_str(c2) + ben::String(".") + ben::to_str(c3));
      }
    }
  }
  BEN_TRACE_LINE(88);
  return CefInfo{ok, ben::move(lib_path), ben::move(ver), ben::move(chrome_ver), handle};
}

void webview__cef_do_message_loop_work(const CefInfo& info) {
  BEN_TRACE_FN("webview__cef_do_message_loop_work", "/home/ben/src/benos/benlang/stdlib/webview.ben", 96);
  BEN_TRACE_LINE(97);
  if (((!info.available) || (info.handle == static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(99);
  {
    auto fn_loop = ben::ffi_dlsym(info.handle, ben::String("cef_do_message_loop_work"));
    if ((fn_loop != static_cast<int64_t>(0LL))) {
      (void)(ben::ffi_call0(fn_loop));
    }
  }
}

WebView webview__webview_new(const ben::String& url, const ben::String& html, int64_t width, int64_t height, bool dark_mode) {
  BEN_TRACE_FN("webview__webview_new", "/home/ben/src/benos/benlang/stdlib/webview.ben", 104);
  BEN_TRACE_LINE(105);
  auto info = webview__cef_probe();
  BEN_TRACE_LINE(106);
  ben::Array<ben::String> hist;
  BEN_TRACE_LINE(107);
  int64_t hidx = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(108);
  if ((!url.empty())) {
    hist.push_back(url);
    hidx = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(111);
  return WebView{(ben::String("wv-") + ben::to_str(ben::os_monotonic_ms(ben::Unit{}))), url, html, webview__webview_extract_title(html), width, height, static_cast<int64_t>(0LL), false, dark_mode, ben::move(hist), hidx, ben::move(info), ben::String(""), {}};
}

void webview__webview_load_url(WebView& wv, const ben::String& url) {
  BEN_TRACE_FN("webview__webview_load_url", "/home/ben/src/benos/benlang/stdlib/webview.ben", 128);
  BEN_TRACE_LINE(129);
  wv.url = url;
  BEN_TRACE_LINE(130);
  wv.scroll_y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(131);
  wv.history.push_back(url);
  BEN_TRACE_LINE(132);
  wv.history_idx = (__ben_field_or_len(wv.history) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(133);
  if (ben::str_starts_with(url, ben::String("file://"))) {
    auto p = ben::ben_slice(url, static_cast<int64_t>(7LL), static_cast<int64_t>(url.size()));
    if (fs__path_exists(p)) {
      wv.html = ben::or_else(fs__read_text(p), ben::String(""));
      wv.title = webview__webview_extract_title(wv.html);
    }
  }
}

void webview__webview_load_html(WebView& wv, const ben::String& html) {
  BEN_TRACE_FN("webview__webview_load_html", "/home/ben/src/benos/benlang/stdlib/webview.ben", 139);
  BEN_TRACE_LINE(140);
  wv.html = html;
  BEN_TRACE_LINE(141);
  wv.scroll_y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(142);
  auto t = webview__webview_extract_title(html);
  BEN_TRACE_LINE(143);
  if ((!t.empty())) {
    wv.title = ben::move(t);
  }
}

bool webview__webview_go_back(WebView& wv) {
  BEN_TRACE_FN("webview__webview_go_back", "/home/ben/src/benos/benlang/stdlib/webview.ben", 146);
  BEN_TRACE_LINE(147);
  if ((wv.history_idx > static_cast<int64_t>(0LL))) {
    wv.history_idx -= static_cast<int64_t>(1LL);
    wv.url = wv.history[wv.history_idx];
    wv.scroll_y = static_cast<int64_t>(0LL);
    return true;
  }
  BEN_TRACE_LINE(152);
  return false;
}

bool webview__webview_go_forward(WebView& wv) {
  BEN_TRACE_FN("webview__webview_go_forward", "/home/ben/src/benos/benlang/stdlib/webview.ben", 154);
  BEN_TRACE_LINE(155);
  if (((wv.history_idx >= static_cast<int64_t>(0LL)) && ((wv.history_idx + static_cast<int64_t>(1LL)) < __ben_field_or_len(wv.history)))) {
    wv.history_idx += static_cast<int64_t>(1LL);
    wv.url = wv.history[wv.history_idx];
    wv.scroll_y = static_cast<int64_t>(0LL);
    return true;
  }
  BEN_TRACE_LINE(160);
  return false;
}

void webview__webview_resize(WebView& wv, int64_t width, int64_t height) {
  BEN_TRACE_FN("webview__webview_resize", "/home/ben/src/benos/benlang/stdlib/webview.ben", 162);
  BEN_TRACE_LINE(163);
  if ((width > static_cast<int64_t>(0LL))) {
    wv.width = width;
  }
  BEN_TRACE_LINE(165);
  if ((height > static_cast<int64_t>(0LL))) {
    wv.height = height;
  }
}

void webview__webview_scroll(WebView& wv, int64_t dy) {
  BEN_TRACE_FN("webview__webview_scroll", "/home/ben/src/benos/benlang/stdlib/webview.ben", 168);
  BEN_TRACE_LINE(169);
  wv.scroll_y += dy;
  BEN_TRACE_LINE(170);
  if ((wv.scroll_y < static_cast<int64_t>(0LL))) {
    wv.scroll_y = static_cast<int64_t>(0LL);
  }
}

ben::String webview___decode_entities(const ben::String& s) {
  BEN_TRACE_FN("webview___decode_entities", "/home/ben/src/benos/benlang/stdlib/webview.ben", 173);
  BEN_TRACE_LINE(174);
  auto out = s;
  BEN_TRACE_LINE(175);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&amp;"), ben::String("&")));
  BEN_TRACE_LINE(176);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&lt;"), ben::String("<")));
  BEN_TRACE_LINE(177);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&gt;"), ben::String(">")));
  BEN_TRACE_LINE(178);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&quot;"), ben::String("\"")));
  BEN_TRACE_LINE(179);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&#39;"), ben::String("'")));
  BEN_TRACE_LINE(180);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&apos;"), ben::String("'")));
  BEN_TRACE_LINE(181);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&nbsp;"), ben::String(" ")));
  BEN_TRACE_LINE(182);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&mdash;"), ben::String("—")));
  BEN_TRACE_LINE(183);
  out = string__replace(out, ben::make_arr_or_tup(ben::String("&ndash;"), ben::String("–")));
  BEN_TRACE_LINE(184);
  return out;
}

ben::String webview___strip_tags(const ben::String& s) {
  BEN_TRACE_FN("webview___strip_tags", "/home/ben/src/benos/benlang/stdlib/webview.ben", 186);
  BEN_TRACE_LINE(187);
  auto out = ben::String("");
  BEN_TRACE_LINE(188);
  auto in_tag = false;
  BEN_TRACE_LINE(189);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(190);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(191);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b == static_cast<int64_t>(60LL))) {
      in_tag = true;
    } else {
      if ((b == static_cast<int64_t>(62LL))) {
        in_tag = false;
      } else {
        if ((!in_tag)) {
          out += ben::str_from_byte(b);
        }
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(200);
  return webview___decode_entities(out);
}

ben::String webview__webview_extract_title(const ben::String& html) {
  BEN_TRACE_FN("webview__webview_extract_title", "/home/ben/src/benos/benlang/stdlib/webview.ben", 202);
  BEN_TRACE_LINE(203);
  auto low = string__to_ascii_lower(html);
  BEN_TRACE_LINE(204);
  auto s = string__index_of(low, ben::String("<title"));
  BEN_TRACE_LINE(205);
  if ((s < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(207);
  auto gt = string__index_of(ben::ben_slice(low, s, static_cast<int64_t>(low.size())), ben::String(">"));
  BEN_TRACE_LINE(208);
  if ((gt < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(210);
  auto start = ((s + gt) + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(211);
  auto e = string__index_of(ben::ben_slice(low, start, static_cast<int64_t>(low.size())), ben::String("</title>"));
  BEN_TRACE_LINE(212);
  if ((e < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(214);
  return webview___decode_entities(ben::ben_slice(html, start, (start + e))).trim();
}

ben::String webview___extract_attr(const ben::String& tag, const ben::String& attr) {
  BEN_TRACE_FN("webview___extract_attr", "/home/ben/src/benos/benlang/stdlib/webview.ben", 216);
  BEN_TRACE_LINE(217);
  auto low = string__to_ascii_lower(tag);
  BEN_TRACE_LINE(218);
  auto needle = (ben::to_str(attr) + ben::String("="));
  BEN_TRACE_LINE(219);
  auto idx = string__index_of(low, needle);
  BEN_TRACE_LINE(220);
  if ((idx < static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(222);
  auto rest = ben::ben_slice(tag, (idx + __ben_field_or_len(needle)), static_cast<int64_t>(tag.size())).trim();
  BEN_TRACE_LINE(223);
  if (rest.empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(225);
  auto q = ben::str_byte_at(rest, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(226);
  if (((q == static_cast<int64_t>(34LL)) || (q == static_cast<int64_t>(39LL)))) {
    int64_t j = static_cast<int64_t>(1LL);
    while (((j < __ben_field_or_len(rest)) && (ben::str_byte_at(rest, j) != q))) {
      j += static_cast<int64_t>(1LL);
    }
    return ben::ben_slice(rest, static_cast<int64_t>(1LL), j);
  }
  BEN_TRACE_LINE(231);
  int64_t j = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(232);
  while ((j < __ben_field_or_len(rest))) {
    auto b = ben::str_byte_at(rest, j);
    if (((((b == static_cast<int64_t>(32LL)) || (b == static_cast<int64_t>(9LL))) || (b == static_cast<int64_t>(10LL))) || (b == static_cast<int64_t>(62LL)))) {
      break;
    }
    j += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(237);
  return ben::ben_slice(rest, static_cast<int64_t>(0LL), j);
}

ben::Array<WebBlock> webview__webview_parse_blocks(const ben::String& html) {
  BEN_TRACE_FN("webview__webview_parse_blocks", "/home/ben/src/benos/benlang/stdlib/webview.ben", 240);
  BEN_TRACE_LINE(241);
  ben::Array<WebBlock> blocks;
  BEN_TRACE_LINE(242);
  if (html.empty()) {
    return blocks;
  }
  BEN_TRACE_LINE(244);
  auto n = __ben_field_or_len(html);
  BEN_TRACE_LINE(245);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(246);
  auto cur_kind = ben::String("p");
  BEN_TRACE_LINE(247);
  auto cur_href = ben::String("");
  BEN_TRACE_LINE(248);
  auto cur_text = ben::String("");
  BEN_TRACE_LINE(249);
  auto skip_tag = ben::String("");
  BEN_TRACE_LINE(251);
  while ((i < n)) {
    auto b = ben::str_byte_at(html, i);
    if ((b == static_cast<int64_t>(60LL))) {
      auto j = (i + static_cast<int64_t>(1LL));
      while (((j < n) && (ben::str_byte_at(html, j) != static_cast<int64_t>(62LL)))) {
        j += static_cast<int64_t>(1LL);
      }
      auto tag_raw = ben::ben_slice(html, (i + static_cast<int64_t>(1LL)), j);
      auto tag_trim = tag_raw.trim();
      auto tag_low = string__to_ascii_lower(tag_trim);
      if ((!skip_tag.empty())) {
        if (ben::str_starts_with(tag_low, (ben::String("/") + ben::to_str(skip_tag)))) {
          skip_tag = ben::String("");
        }
        i = (j + static_cast<int64_t>(1LL));
        continue;
      }
      if (((ben::str_starts_with(tag_low, ben::String("script")) || ben::str_starts_with(tag_low, ben::String("style"))) || ben::str_starts_with(tag_low, ben::String("head")))) {
        if ((!ben::str_ends_with(tag_low, ben::String("/")))) {
          if (ben::str_starts_with(tag_low, ben::String("script"))) {
            skip_tag = ben::String("script");
          } else {
            if (ben::str_starts_with(tag_low, ben::String("style"))) {
              skip_tag = ben::String("style");
            } else {
              skip_tag = ben::String("head");
            }
          }
        }
        i = (j + static_cast<int64_t>(1LL));
        continue;
      }
      auto is_close = ben::str_starts_with(tag_low, ben::String("/"));
      auto tname = tag_low;
      if (is_close) {
        tname = ben::ben_slice(tag_low, static_cast<int64_t>(1LL), static_cast<int64_t>(tag_low.size()));
      }
      auto sp = string__index_of(tname, ben::String(" "));
      if ((sp >= static_cast<int64_t>(0LL))) {
        tname = ben::ben_slice(tname, static_cast<int64_t>(0LL), sp);
      }
      if ((((((((((tname == ben::String("h1")) || (tname == ben::String("h2"))) || (tname == ben::String("h3"))) || (tname == ben::String("p"))) || (tname == ben::String("pre"))) || (tname == ben::String("li"))) || (tname == ben::String("blockquote"))) || (tname == ben::String("div"))) || (tname == ben::String("tr")))) {
        auto cleaned = webview___decode_entities(cur_text).trim();
        if ((!cleaned.empty())) {
          blocks.push_back(WebBlock{cur_kind, cleaned, cur_href});
        }
        cur_text = ben::String("");
        cur_href = ben::String("");
        if (is_close) {
          cur_kind = ben::String("p");
        } else {
          if (((((tname == ben::String("h1")) || (tname == ben::String("h2"))) || (tname == ben::String("h3"))) || (tname == ben::String("li")))) {
            cur_kind = tname;
          } else {
            if ((tname == ben::String("pre"))) {
              cur_kind = ben::String("code");
            } else {
              if ((tname == ben::String("blockquote"))) {
                cur_kind = ben::String("quote");
              } else {
                cur_kind = ben::String("p");
              }
            }
          }
        }
      } else {
        if ((tname == ben::String("hr"))) {
          auto cleaned = webview___decode_entities(cur_text).trim();
          if ((!cleaned.empty())) {
            blocks.push_back(WebBlock{cur_kind, cleaned, cur_href});
            cur_text = ben::String("");
          }
          blocks.push_back(WebBlock{ben::String("hr"), ben::String(""), ben::String("")});
        } else {
          if ((tname == ben::String("br"))) {
            cur_text += ben::String("\n");
          } else {
            if (((tname == ben::String("a")) && (!is_close))) {
              auto href = webview___extract_attr(tag_trim, ben::String("href"));
              if ((!href.empty())) {
                cur_href = href;
              }
            }
          }
        }
      }
      i = (j + static_cast<int64_t>(1LL));
    } else {
      if (skip_tag.empty()) {
        if ((((b == static_cast<int64_t>(10LL)) || (b == static_cast<int64_t>(13LL))) || (b == static_cast<int64_t>(9LL)))) {
          if ((cur_kind == ben::String("code"))) {
            cur_text += ben::str_from_byte(b);
          } else {
            cur_text += ben::String(" ");
          }
        } else {
          cur_text += ben::str_from_byte(b);
        }
      }
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(328);
  auto tail = webview___decode_entities(cur_text).trim();
  BEN_TRACE_LINE(329);
  if ((!tail.empty())) {
    blocks.push_back(WebBlock{ben::move(cur_kind), ben::move(tail), ben::move(cur_href)});
  }
  BEN_TRACE_LINE(331);
  return blocks;
}

