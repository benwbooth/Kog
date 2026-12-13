#include "ben_common.hpp"

int64_t icons___r64(int64_t p, int64_t idx) {
  BEN_TRACE_FN("icons___r64", "src/icons.ben", 11);
  BEN_TRACE_LINE(12);
  return ben::ffi_read_i64(p, (idx * static_cast<int64_t>(8LL)));
}

void icons___w64(int64_t p, int64_t idx, int64_t v) {
  BEN_TRACE_FN("icons___w64", "src/icons.ben", 15);
  BEN_TRACE_LINE(16);
  {
    ben::ffi_write_i64(p, (idx * static_cast<int64_t>(8LL)), v);
  }
}

int64_t icons___icon_cache() {
  BEN_TRACE_FN("icons___icon_cache", "src/icons.ben", 20);
  BEN_TRACE_LINE(21);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(22);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(21LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc((static_cast<int64_t>(128LL) * static_cast<int64_t>(32LL)));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), (static_cast<int64_t>(128LL) * static_cast<int64_t>(32LL)));
      ben::ffi_global_set(static_cast<int64_t>(21LL), p);
    }
  }
  BEN_TRACE_LINE(28);
  return p;
}

ben::String icons___resolve_kog_svg(const ben::String& name) {
  BEN_TRACE_FN("icons___resolve_kog_svg", "src/icons.ben", 30);
  BEN_TRACE_LINE(31);
  auto cands = ben::make_arr_or_tup((ben::String("/home/ben/src/kog-ben/assets/icons/") + ben::to_str(name) + ben::String(".svg")), (ben::String("assets/icons/") + ben::to_str(name) + ben::String(".svg")), (ben::String("/home/ben/src/Kog/qml/icons/") + ben::to_str(name) + ben::String(".svg")));
  BEN_TRACE_LINE(36);
  { auto __ben_iter = cands;
  for (const auto& p : __ben_iter) {
    if (fs__path_exists(p)) {
      return p;
    }
  } }
  BEN_TRACE_LINE(39);
  return ben::String("");
}

bool icons__draw_svg(int64_t c, const ben::String& name, int64_t lx, int64_t ly, int64_t lsize, const Color& col, bool keep_color) {
  BEN_TRACE_FN("icons__draw_svg", "src/icons.ben", 41);
  BEN_TRACE_LINE(42);
  auto slot_c = ui_canvas__canvas_slot(c);
  BEN_TRACE_LINE(43);
  if ((((slot_c == static_cast<int64_t>(0LL)) || name.empty()) || (lsize <= static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(45);
  auto sc = icons___r64(slot_c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(46);
  auto px = (lsize * sc);
  BEN_TRACE_LINE(47);
  auto key = ui_canvas__str_hash64(name, (px * static_cast<int64_t>(131LL)));
  BEN_TRACE_LINE(48);
  auto idx = (key % static_cast<int64_t>(128LL));
  BEN_TRACE_LINE(49);
  if ((idx < static_cast<int64_t>(0LL))) {
    idx = (static_cast<int64_t>(0LL) - idx);
  }
  BEN_TRACE_LINE(51);
  auto slot = (icons___icon_cache() + (idx * static_cast<int64_t>(32LL)));
  BEN_TRACE_LINE(52);
  int64_t buf = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(53);
  if ((((icons___r64(slot, static_cast<int64_t>(0LL)) == key) && (icons___r64(slot, static_cast<int64_t>(1LL)) == px)) && (icons___r64(slot, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL)))) {
    buf = icons___r64(slot, static_cast<int64_t>(3LL));
  } else {
    auto path = icons___resolve_kog_svg(name);
    if (path.empty()) {
      return false;
    }
    auto svg = ui_canvas__load_svg();
    buf = SvgLoader__rasterize_file(svg, path, px);
    if ((buf == static_cast<int64_t>(0LL))) {
      return false;
    }
    auto old_b = icons___r64(slot, static_cast<int64_t>(3LL));
    if ((old_b != static_cast<int64_t>(0LL))) {
      {
        ben::ffi_free(old_b);
      }
    }
    icons___w64(slot, static_cast<int64_t>(0LL), key);
    icons___w64(slot, static_cast<int64_t>(1LL), px);
    icons___w64(slot, static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
    icons___w64(slot, static_cast<int64_t>(3LL), buf);
  }
  BEN_TRACE_LINE(72);
  vulkan__batch_flush(c);
  BEN_TRACE_LINE(73);
  auto dx0 = (lx * sc);
  BEN_TRACE_LINE(74);
  auto dy0 = (ly * sc);
  BEN_TRACE_LINE(75);
  auto ua = col.a;
  BEN_TRACE_LINE(76);
  if (((ua <= static_cast<int64_t>(0LL)) || (ua > static_cast<int64_t>(255LL)))) {
    ua = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(78);
  {
    int64_t y = static_cast<int64_t>(0LL);
    while ((y < px)) {
      int64_t x = static_cast<int64_t>(0LL);
      while ((x < px)) {
        auto sp = ben::ffi_read_u32(buf, (((y * px) + x) * static_cast<int64_t>(4LL)));
        auto sa = ((sp / static_cast<int64_t>(16777216LL)) % static_cast<int64_t>(256LL));
        if ((sa > static_cast<int64_t>(0LL))) {
          auto eff_a = ((sa * ua) / static_cast<int64_t>(255LL));
          if ((eff_a > static_cast<int64_t>(0LL))) {
            auto sr = col.r;
            auto sg = col.g;
            auto sb = col.b;
            if (keep_color) {
              sr = ((sp / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(256LL));
              sg = ((sp / static_cast<int64_t>(256LL)) % static_cast<int64_t>(256LL));
              sb = (sp % static_cast<int64_t>(256LL));
              if ((sa < static_cast<int64_t>(255LL))) {
                sr = ((sr * static_cast<int64_t>(255LL)) / sa);
                sg = ((sg * static_cast<int64_t>(255LL)) / sa);
                sb = ((sb * static_cast<int64_t>(255LL)) / sa);
                if ((sr > static_cast<int64_t>(255LL))) {
                  sr = static_cast<int64_t>(255LL);
                }
                if ((sg > static_cast<int64_t>(255LL))) {
                  sg = static_cast<int64_t>(255LL);
                }
                if ((sb > static_cast<int64_t>(255LL))) {
                  sb = static_cast<int64_t>(255LL);
                }
              }
            }
            ui_canvas__blend_pixel(slot_c, (dx0 + x), (dy0 + y), sr, sg, sb, eff_a);
          }
        }
        x += static_cast<int64_t>(1LL);
      }
      y += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(108);
  return true;
}

void icons__draw_kog_badge(int64_t c, int64_t lx, int64_t ly, int64_t lsize, int64_t rad) {
  BEN_TRACE_FN("icons__draw_kog_badge", "src/icons.ben", 111);
  BEN_TRACE_LINE(112);
  ui__ui_fill_rect(c, lx, ly, lsize, lsize, rad, static_cast<int64_t>(26LL), static_cast<int64_t>(98LL), static_cast<int64_t>(214LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(113);
  ui__ui_fill_rect(c, lx, ly, lsize, (lsize / static_cast<int64_t>(2LL)), rad, static_cast<int64_t>(59LL), static_cast<int64_t>(130LL), static_cast<int64_t>(246LL), static_cast<int64_t>(110LL));
  BEN_TRACE_LINE(114);
  ui__ui_stroke_rect(c, lx, ly, lsize, lsize, rad, static_cast<int64_t>(120LL), static_cast<int64_t>(185LL), static_cast<int64_t>(255LL), static_cast<int64_t>(90LL));
  BEN_TRACE_LINE(115);
  auto psz = ((lsize * static_cast<int64_t>(84LL)) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(116);
  auto pad = ((lsize - psz) / static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(117);
  if ((!icons__draw_svg(c, ben::String("kog"), (lx + pad), (ly + pad), psz, ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), true))) {
    auto cx = (lx + (lsize / static_cast<int64_t>(2LL)));
    auto cy = (ly + (lsize / static_cast<int64_t>(2LL)));
    ui__ui_fill_rect(c, (cx - static_cast<int64_t>(4LL)), (cy - static_cast<int64_t>(4LL)), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(230LL));
  }
}

void icons__draw_cover(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, int64_t rad, const ben::String& seed, const ben::String& fmt) {
  BEN_TRACE_FN("icons__draw_cover", "src/icons.ben", 123);
  BEN_TRACE_LINE(124);
  if (((lw <= static_cast<int64_t>(0LL)) || (lh <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(126);
  auto h = theme__str_hash(seed);
  BEN_TRACE_LINE(127);
  auto c_top = theme__scale_color(theme__swatch(h), static_cast<int64_t>(78LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(128);
  auto c_bot = theme__scale_color(theme__swatch((h + static_cast<int64_t>(3LL))), static_cast<int64_t>(34LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(129);
  vulkan__batch_flush(c);
  BEN_TRACE_LINE(130);
  auto sc = ui_canvas__canvas_scale(c);
  BEN_TRACE_LINE(131);
  auto rx = (lx * sc);
  BEN_TRACE_LINE(132);
  auto ry = (ly * sc);
  BEN_TRACE_LINE(133);
  auto rw = (lw * sc);
  BEN_TRACE_LINE(134);
  auto rh = (lh * sc);
  BEN_TRACE_LINE(135);
  auto pr = (rad * sc);
  BEN_TRACE_LINE(136);
  if ((pr > (rw / static_cast<int64_t>(2LL)))) {
    pr = (rw / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(138);
  if ((pr > (rh / static_cast<int64_t>(2LL)))) {
    pr = (rh / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(140);
  auto cx0 = ui_canvas__canvas_clip_x0(c);
  BEN_TRACE_LINE(141);
  auto cy0 = ui_canvas__canvas_clip_y0(c);
  BEN_TRACE_LINE(142);
  auto cx1 = ui_canvas__canvas_clip_x1(c);
  BEN_TRACE_LINE(143);
  auto cy1 = ui_canvas__canvas_clip_y1(c);
  BEN_TRACE_LINE(144);
  auto x0 = rx;
  BEN_TRACE_LINE(145);
  auto y0 = ry;
  BEN_TRACE_LINE(146);
  auto x1 = (rx + rw);
  BEN_TRACE_LINE(147);
  auto y1 = (ry + rh);
  BEN_TRACE_LINE(148);
  if ((x0 < cx0)) {
    x0 = ben::move(cx0);
  }
  BEN_TRACE_LINE(150);
  if ((y0 < cy0)) {
    y0 = ben::move(cy0);
  }
  BEN_TRACE_LINE(152);
  if ((x1 > cx1)) {
    x1 = ben::move(cx1);
  }
  BEN_TRACE_LINE(154);
  if ((y1 > cy1)) {
    y1 = ben::move(cy1);
  }
  BEN_TRACE_LINE(156);
  auto slot_c = ui_canvas__canvas_slot(c);
  BEN_TRACE_LINE(157);
  if ((((slot_c == static_cast<int64_t>(0LL)) || (x0 >= x1)) || (y0 >= y1))) {
    return;
  }
  BEN_TRACE_LINE(159);
  auto px = icons___r64(slot_c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(160);
  auto pw = icons___r64(slot_c, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(161);
  auto y = ben::move(y0);
  BEN_TRACE_LINE(162);
  while ((y < y1)) {
    auto ty = (y - ry);
    auto rr = (c_top.r + (((c_bot.r - c_top.r) * ty) / rh));
    auto gg = (c_top.g + (((c_bot.g - c_top.g) * ty) / rh));
    auto bb = (c_top.b + (((c_bot.b - c_top.b) * ty) / rh));
    auto packed = ui_canvas__pack_argb(rr, gg, bb, static_cast<int64_t>(255LL));
    auto x = x0;
    while ((x < x1)) {
      int64_t cov = static_cast<int64_t>(255LL);
      if ((pr > static_cast<int64_t>(0LL))) {
        int64_t dx = static_cast<int64_t>(0LL);
        int64_t dy = static_cast<int64_t>(0LL);
        if ((x < (rx + pr))) {
          dx = ((rx + pr) - x);
        } else {
          if ((x >= ((rx + rw) - pr))) {
            dx = ((x - ((rx + rw) - pr)) + static_cast<int64_t>(1LL));
          }
        }
        if ((y < (ry + pr))) {
          dy = ((ry + pr) - y);
        } else {
          if ((y >= ((ry + rh) - pr))) {
            dy = ((y - ((ry + rh) - pr)) + static_cast<int64_t>(1LL));
          }
        }
        if (((dx > static_cast<int64_t>(0LL)) && (dy > static_cast<int64_t>(0LL)))) {
          auto d2 = ((dx * dx) + (dy * dy));
          auto r2 = (pr * pr);
          auto ro = ((pr + static_cast<int64_t>(1LL)) * (pr + static_cast<int64_t>(1LL)));
          if ((d2 >= ro)) {
            cov = static_cast<int64_t>(0LL);
          } else {
            if ((d2 > r2)) {
              cov = (((ro - d2) * static_cast<int64_t>(255LL)) / (ro - r2));
            }
          }
        }
      }
      if ((cov >= static_cast<int64_t>(255LL))) {
        {
          ben::ffi_write_i32(px, (((y * pw) + x) * static_cast<int64_t>(4LL)), packed);
        }
      } else {
        if ((cov > static_cast<int64_t>(0LL))) {
          ui_canvas__blend_pixel(slot_c, x, y, rr, gg, bb, cov);
        }
      }
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(197);
  if (((lw >= static_cast<int64_t>(36LL)) && (lh >= static_cast<int64_t>(36LL)))) {
    auto acc = theme__swatch((h + static_cast<int64_t>(1LL)));
    auto glow_sz = ((lw * static_cast<int64_t>(56LL)) / static_cast<int64_t>(100LL));
    auto glow_x = (lx + ((lw - glow_sz) / static_cast<int64_t>(2LL)));
    auto glow_y = (ly + ((lh - glow_sz) / static_cast<int64_t>(2LL)));
    ui__ui_fill_rect(c, glow_x, glow_y, glow_sz, glow_sz, (glow_sz / static_cast<int64_t>(2LL)), acc.r, acc.g, acc.b, static_cast<int64_t>(44LL));
    ui__ui_fill_rect(c, (lx + rad), (ly + static_cast<int64_t>(1LL)), (lw - (rad * static_cast<int64_t>(2LL))), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL));
    ui__ui_stroke_rect(c, lx, ly, lw, lh, rad, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(28LL));
    auto isz = ((lw * static_cast<int64_t>(36LL)) / static_cast<int64_t>(100LL));
    if ((isz < static_cast<int64_t>(14LL))) {
      isz = static_cast<int64_t>(14LL);
    }
    if ((isz > static_cast<int64_t>(42LL))) {
      isz = static_cast<int64_t>(42LL);
    }
    auto iname = ben::String("kog-format-chip-light");
    if ((fmt == ben::String("MIDI"))) {
      iname = ben::String("kog-format-midi-light");
    } else {
      if ((fmt == ben::String("SID"))) {
        iname = ben::String("kog-format-c64-light");
      } else {
        if ((fmt == ben::String("SPC"))) {
          iname = ben::String("kog-format-snes-light");
        } else {
          if ((fmt == ben::String("NSF"))) {
            iname = ben::String("kog-format-nes-light");
          } else {
            if (((((fmt == ben::String("MOD")) || (fmt == ben::String("XM"))) || (fmt == ben::String("IT"))) || (fmt == ben::String("FUR")))) {
              iname = ben::String("kog-format-tracker-light");
            } else {
              if ((((fmt == ben::String("FLAC")) || (fmt == ben::String("MP3"))) || (fmt == ben::String("OGG")))) {
                iname = ben::String("kog-format-audio-light");
              }
            }
          }
        }
      }
    }
    (void)(icons__draw_svg(c, iname, (lx + ((lw - isz) / static_cast<int64_t>(2LL))), (ly + ((lh - isz) / static_cast<int64_t>(2LL))), isz, ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(228LL)), false));
  } else {
    if (((lw >= static_cast<int64_t>(16LL)) && (lh >= static_cast<int64_t>(16LL)))) {
      auto isz = (lw - static_cast<int64_t>(4LL));
      (void)(icons__draw_svg(c, ben::String("kog-format-chip-light"), (lx + static_cast<int64_t>(2LL)), (ly + static_cast<int64_t>(2LL)), isz, ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(200LL)), false));
    }
  }
}

void icons__draw_slider(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, int64_t pct, bool hovered, bool blue_fill, const KogTheme& th) {
  BEN_TRACE_FN("icons__draw_slider", "src/icons.ben", 230);
  BEN_TRACE_LINE(231);
  if ((lw <= static_cast<int64_t>(10LL))) {
    return;
  }
  BEN_TRACE_LINE(233);
  auto p = pct;
  BEN_TRACE_LINE(234);
  if ((p < static_cast<int64_t>(0LL))) {
    p = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(236);
  if ((p > static_cast<int64_t>(100LL))) {
    p = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(238);
  auto track_h = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(239);
  auto ty = (ly + ((lh - track_h) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(240);
  ui__ui_fill_rect(c, lx, ty, lw, track_h, static_cast<int64_t>(2LL), static_cast<int64_t>(44LL), static_cast<int64_t>(52LL), static_cast<int64_t>(72LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(241);
  auto fw = ((lw * p) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(242);
  if ((fw > static_cast<int64_t>(0LL))) {
    auto fc = th.text_muted;
    if ((blue_fill || hovered)) {
      fc = th.accent;
    }
    ui__ui_fill_rect(c, lx, ty, fw, track_h, static_cast<int64_t>(2LL), fc.r, fc.g, fc.b, static_cast<int64_t>(255LL));
  }
  BEN_TRACE_LINE(247);
  auto thumb_r = static_cast<int64_t>(5LL);
  BEN_TRACE_LINE(248);
  auto tx = ((lx + fw) - thumb_r);
  BEN_TRACE_LINE(249);
  auto tcy = ((ly + (lh / static_cast<int64_t>(2LL))) - thumb_r);
  BEN_TRACE_LINE(250);
  auto tc = th.text_muted;
  BEN_TRACE_LINE(251);
  if ((blue_fill || hovered)) {
    tc = th.accent;
  }
  BEN_TRACE_LINE(253);
  ui__ui_fill_rect(c, tx, tcy, (thumb_r * static_cast<int64_t>(2LL)), (thumb_r * static_cast<int64_t>(2LL)), thumb_r, tc.r, tc.g, tc.b, static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(254);
  ui__ui_stroke_rect(c, tx, tcy, (thumb_r * static_cast<int64_t>(2LL)), (thumb_r * static_cast<int64_t>(2LL)), thumb_r, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(180LL));
}

void icons__draw_eq_graph(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, const ben::Array<int64_t>& bands, bool enabled, const KogTheme& th) {
  BEN_TRACE_FN("icons__draw_eq_graph", "src/icons.ben", 257);
  BEN_TRACE_LINE(258);
  ui__ui_fill_rect(c, lx, ly, lw, lh, static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), static_cast<int64_t>(16LL), static_cast<int64_t>(26LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(259);
  ui__ui_stroke_rect(c, lx, ly, lw, lh, static_cast<int64_t>(8LL), th.border.r, th.border.g, th.border.b, static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(261);
  auto cy = (ly + (lh / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(262);
  ui__ui_draw_line(c, (lx + static_cast<int64_t>(12LL)), cy, ((lx + lw) - static_cast<int64_t>(12LL)), cy, static_cast<int64_t>(72LL), static_cast<int64_t>(86LL), static_cast<int64_t>(118LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(263);
  ui__ui_draw_line(c, (lx + static_cast<int64_t>(12LL)), (ly + (lh / static_cast<int64_t>(4LL))), ((lx + lw) - static_cast<int64_t>(12LL)), (ly + (lh / static_cast<int64_t>(4LL))), static_cast<int64_t>(36LL), static_cast<int64_t>(44LL), static_cast<int64_t>(64LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(264);
  ui__ui_draw_line(c, (lx + static_cast<int64_t>(12LL)), (ly + ((lh * static_cast<int64_t>(3LL)) / static_cast<int64_t>(4LL))), ((lx + lw) - static_cast<int64_t>(12LL)), (ly + ((lh * static_cast<int64_t>(3LL)) / static_cast<int64_t>(4LL))), static_cast<int64_t>(36LL), static_cast<int64_t>(44LL), static_cast<int64_t>(64LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(265);
  auto labels = ben::make_arr_or_tup(ben::String("31"), ben::String("62"), ben::String("125"), ben::String("250"), ben::String("500"), ben::String("1k"), ben::String("2k"), ben::String("4k"), ben::String("8k"), ben::String("16k"));
  BEN_TRACE_LINE(266);
  auto n = static_cast<int64_t>(10LL);
  BEN_TRACE_LINE(267);
  auto col_w = ((lw - static_cast<int64_t>(32LL)) / n);
  BEN_TRACE_LINE(268);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(269);
  while ((i < n)) {
    int64_t db = static_cast<int64_t>(0LL);
    if ((i < __ben_field_or_len(bands))) {
      db = bands[i];
    }
    if ((db > static_cast<int64_t>(12LL))) {
      db = static_cast<int64_t>(12LL);
    }
    if ((db < (-static_cast<int64_t>(12LL)))) {
      db = (-static_cast<int64_t>(12LL));
    }
    auto bx = (((lx + static_cast<int64_t>(16LL)) + (i * col_w)) + (col_w / static_cast<int64_t>(2LL)));
    auto track_y0 = (ly + static_cast<int64_t>(18LL));
    auto track_h = (lh - static_cast<int64_t>(46LL));
    ui__ui_fill_rect(c, (bx - static_cast<int64_t>(2LL)), track_y0, static_cast<int64_t>(4LL), track_h, static_cast<int64_t>(2LL), static_cast<int64_t>(32LL), static_cast<int64_t>(40LL), static_cast<int64_t>(58LL), static_cast<int64_t>(255LL));
    auto norm_y = (track_y0 + (((static_cast<int64_t>(12LL) - db) * track_h) / static_cast<int64_t>(24LL)));
    auto bar_col = th.accent;
    if ((!enabled)) {
      bar_col = th.text_faint;
    }
    if ((db >= static_cast<int64_t>(0LL))) {
      ui__ui_fill_rect(c, (bx - static_cast<int64_t>(4LL)), norm_y, static_cast<int64_t>(8LL), (cy - norm_y), static_cast<int64_t>(3LL), bar_col.r, bar_col.g, bar_col.b, static_cast<int64_t>(210LL));
    } else {
      ui__ui_fill_rect(c, (bx - static_cast<int64_t>(4LL)), cy, static_cast<int64_t>(8LL), (norm_y - cy), static_cast<int64_t>(3LL), bar_col.r, bar_col.g, bar_col.b, static_cast<int64_t>(210LL));
    }
    ui__ui_fill_rect(c, (bx - static_cast<int64_t>(7LL)), (norm_y - static_cast<int64_t>(7LL)), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(7LL), static_cast<int64_t>(240LL), static_cast<int64_t>(244LL), static_cast<int64_t>(252LL), static_cast<int64_t>(255LL));
    ui__ui_draw_text(c, (bx - static_cast<int64_t>(10LL)), ((ly + lh) - static_cast<int64_t>(22LL)), labels[i], static_cast<int64_t>(11LL), false, th.text_muted.r, th.text_muted.g, th.text_muted.b, static_cast<int64_t>(255LL));
    i += static_cast<int64_t>(1LL);
  }
}

void icons__draw_piano_row(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, int64_t active_note, const Color& col) {
  BEN_TRACE_FN("icons__draw_piano_row", "src/icons.ben", 294);
  BEN_TRACE_LINE(295);
  ui__ui_fill_rect(c, lx, ly, lw, lh, static_cast<int64_t>(4LL), static_cast<int64_t>(14LL), static_cast<int64_t>(18LL), static_cast<int64_t>(28LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(296);
  auto num_white = static_cast<int64_t>(28LL);
  BEN_TRACE_LINE(297);
  auto kw = ((lw - static_cast<int64_t>(8LL)) / num_white);
  BEN_TRACE_LINE(298);
  if ((kw < static_cast<int64_t>(4LL))) {
    return;
  }
  BEN_TRACE_LINE(300);
  int64_t wi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(301);
  int64_t note = static_cast<int64_t>(36LL);
  BEN_TRACE_LINE(302);
  auto white_steps = ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(4LL), static_cast<int64_t>(5LL), static_cast<int64_t>(7LL), static_cast<int64_t>(9LL), static_cast<int64_t>(11LL));
  BEN_TRACE_LINE(303);
  while ((wi < num_white)) {
    auto oct = (wi / static_cast<int64_t>(7LL));
    auto step = white_steps[(wi % static_cast<int64_t>(7LL))];
    auto midi = ((static_cast<int64_t>(36LL) + (oct * static_cast<int64_t>(12LL))) + step);
    auto kx = ((lx + static_cast<int64_t>(4LL)) + (wi * kw));
    auto wr = static_cast<int64_t>(216LL);
    auto wg = static_cast<int64_t>(222LL);
    auto wb = static_cast<int64_t>(235LL);
    if ((midi == active_note)) {
      wr = col.r;
      wg = col.g;
      wb = col.b;
    }
    ui__ui_fill_rect(c, kx, (ly + static_cast<int64_t>(3LL)), (kw - static_cast<int64_t>(1LL)), (lh - static_cast<int64_t>(6LL)), static_cast<int64_t>(2LL), wr, wg, wb, static_cast<int64_t>(255LL));
    wi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(318);
  auto black_offsets = ben::make_arr_or_tup(static_cast<int64_t>(1LL), static_cast<int64_t>(3LL), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(6LL), static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(319);
  int64_t bi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(320);
  while ((bi < (num_white - static_cast<int64_t>(1LL)))) {
    auto bo = black_offsets[(bi % static_cast<int64_t>(7LL))];
    if ((bo >= static_cast<int64_t>(0LL))) {
      auto oct = (bi / static_cast<int64_t>(7LL));
      auto midi = ((static_cast<int64_t>(36LL) + (oct * static_cast<int64_t>(12LL))) + bo);
      auto kx = (((lx + static_cast<int64_t>(4LL)) + (bi * kw)) + ((kw * static_cast<int64_t>(2LL)) / static_cast<int64_t>(3LL)));
      auto bw = ((kw * static_cast<int64_t>(2LL)) / static_cast<int64_t>(3LL));
      auto bh = (((lh - static_cast<int64_t>(6LL)) * static_cast<int64_t>(60LL)) / static_cast<int64_t>(100LL));
      auto br = static_cast<int64_t>(18LL);
      auto bg = static_cast<int64_t>(22LL);
      auto bb = static_cast<int64_t>(32LL);
      if ((midi == active_note)) {
        br = col.r;
        bg = col.g;
        bb = col.b;
      }
      ui__ui_fill_rect(c, kx, (ly + static_cast<int64_t>(3LL)), bw, bh, static_cast<int64_t>(1LL), br, bg, bb, static_cast<int64_t>(255LL));
    }
    bi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(337);
  note += static_cast<int64_t>(0LL);
}

