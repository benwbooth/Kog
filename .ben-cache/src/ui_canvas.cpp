#include "ben_common.hpp"

int64_t ui_canvas__r64(int64_t p, int64_t idx) {
  BEN_TRACE_FN("ui_canvas__r64", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 16);
  BEN_TRACE_LINE(17);
  return ben::ffi_read_i64(p, (idx * static_cast<int64_t>(8LL)));
}

void ui_canvas__w64(int64_t p, int64_t idx, int64_t v) {
  BEN_TRACE_FN("ui_canvas__w64", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 20);
  BEN_TRACE_LINE(21);
  {
    ben::ffi_write_i64(p, (idx * static_cast<int64_t>(8LL)), v);
  }
}

int64_t ui_canvas__canvas_table() {
  BEN_TRACE_FN("ui_canvas__canvas_table", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 28);
  BEN_TRACE_LINE(29);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(30);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(1LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc((static_cast<int64_t>(32LL) * static_cast<int64_t>(80LL)));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), (static_cast<int64_t>(32LL) * static_cast<int64_t>(80LL)));
      ben::ffi_global_set(static_cast<int64_t>(1LL), p);
    }
  }
  BEN_TRACE_LINE(36);
  return p;
}

int64_t ui_canvas__canvas_slot(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_slot", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 38);
  BEN_TRACE_LINE(39);
  if (((id <= static_cast<int64_t>(0LL)) || (id >= static_cast<int64_t>(32LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(41);
  return (ui_canvas__canvas_table() + (id * static_cast<int64_t>(80LL)));
}

void ui_canvas__canvas_clear_clip(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_clear_clip", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 43);
  BEN_TRACE_LINE(44);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(45);
  if ((c == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(47);
  ui_canvas__w64(c, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(48);
  ui_canvas__w64(c, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(49);
  ui_canvas__w64(c, static_cast<int64_t>(7LL), ui_canvas__r64(c, static_cast<int64_t>(3LL)));
  BEN_TRACE_LINE(50);
  ui_canvas__w64(c, static_cast<int64_t>(8LL), ui_canvas__r64(c, static_cast<int64_t>(4LL)));
}

void ui_canvas__canvas_resize(int64_t id, int64_t w, int64_t h, int64_t sc) {
  BEN_TRACE_FN("ui_canvas__canvas_resize", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 52);
  BEN_TRACE_LINE(53);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(54);
  if ((c == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(56);
  auto lw = w;
  BEN_TRACE_LINE(57);
  auto lh = h;
  BEN_TRACE_LINE(58);
  if ((lw < static_cast<int64_t>(1LL))) {
    lw = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(60);
  if ((lh < static_cast<int64_t>(1LL))) {
    lh = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(62);
  auto cur_sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(63);
  if ((sc >= static_cast<int64_t>(1LL))) {
    cur_sc = sc;
  }
  BEN_TRACE_LINE(65);
  if ((cur_sc < static_cast<int64_t>(1LL))) {
    cur_sc = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(67);
  ui_canvas__w64(c, static_cast<int64_t>(0LL), lw);
  BEN_TRACE_LINE(68);
  ui_canvas__w64(c, static_cast<int64_t>(1LL), lh);
  BEN_TRACE_LINE(69);
  ui_canvas__w64(c, static_cast<int64_t>(2LL), cur_sc);
  BEN_TRACE_LINE(70);
  auto nw = (lw * cur_sc);
  BEN_TRACE_LINE(71);
  auto nh = (lh * cur_sc);
  BEN_TRACE_LINE(72);
  auto old_px = ui_canvas__r64(c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(73);
  if ((((old_px == static_cast<int64_t>(0LL)) || (nw != ui_canvas__r64(c, static_cast<int64_t>(3LL)))) || (nh != ui_canvas__r64(c, static_cast<int64_t>(4LL))))) {
    {
      if ((old_px != static_cast<int64_t>(0LL))) {
        ben::ffi_free(old_px);
      }
      auto px = ben::ffi_alloc(((nw * nh) * static_cast<int64_t>(4LL)));
      ui_canvas__w64(c, static_cast<int64_t>(3LL), nw);
      ui_canvas__w64(c, static_cast<int64_t>(4LL), nh);
      ui_canvas__w64(c, static_cast<int64_t>(9LL), px);
    }
  }
  BEN_TRACE_LINE(81);
  ui_canvas__canvas_clear_clip(id);
  BEN_TRACE_LINE(82);
  auto px = ui_canvas__r64(c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(83);
  auto n = (nw * nh);
  BEN_TRACE_LINE(84);
  {
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      ben::ffi_write_i32(px, (i * static_cast<int64_t>(4LL)), (-static_cast<int64_t>(15000803LL)));
      i += static_cast<int64_t>(1LL);
    }
  }
}

int64_t ui_canvas__canvas_new(int64_t w, int64_t h) {
  BEN_TRACE_FN("ui_canvas__canvas_new", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 90);
  BEN_TRACE_LINE(91);
  int64_t sc = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(92);
  auto s1 = ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String(""));
  BEN_TRACE_LINE(93);
  auto s2 = ben::or_else(ben::env_get(ben::String("SHEAF_SCREENSHOT")), ben::String(""));
  BEN_TRACE_LINE(94);
  if ((s1.empty() && s2.empty())) {
    {
      auto wl_p = ben::ffi_global_get(static_cast<int64_t>(0LL));
      if ((wl_p != static_cast<int64_t>(0LL))) {
        sc = ben::ffi_read_i64(wl_p, (static_cast<int64_t>(33LL) * static_cast<int64_t>(8LL)));
      }
    }
    if (((sc < static_cast<int64_t>(1LL)) || (sc > static_cast<int64_t>(4LL)))) {
      sc = static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(101);
  int64_t id = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(102);
  while ((id < static_cast<int64_t>(32LL))) {
    auto c = ui_canvas__canvas_slot(id);
    if ((ui_canvas__r64(c, static_cast<int64_t>(9LL)) == static_cast<int64_t>(0LL))) {
      ui_canvas__canvas_resize(id, w, h, sc);
      return id;
    }
    id += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(108);
  return static_cast<int64_t>(0LL);
}

int64_t ui_canvas__canvas_clip_stack() {
  BEN_TRACE_FN("ui_canvas__canvas_clip_stack", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 110);
  BEN_TRACE_LINE(111);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(112);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(9LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc(static_cast<int64_t>(1032LL));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), static_cast<int64_t>(1032LL));
      ben::ffi_global_set(static_cast<int64_t>(9LL), p);
    }
  }
  BEN_TRACE_LINE(119);
  return p;
}

void ui_canvas__canvas_clip_push(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_push", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 121);
  BEN_TRACE_LINE(122);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(123);
  if ((c == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(125);
  auto st = ui_canvas__canvas_clip_stack();
  BEN_TRACE_LINE(126);
  auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(127);
  auto pw = ui_canvas__r64(c, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(128);
  auto ph = ui_canvas__r64(c, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(129);
  auto cur_x0 = ui_canvas__r64(c, static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(130);
  auto cur_y0 = ui_canvas__r64(c, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(131);
  auto cur_x1 = ui_canvas__r64(c, static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(132);
  auto cur_y1 = ui_canvas__r64(c, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(133);
  {
    auto depth = ben::ffi_read_i64(st, static_cast<int64_t>(0LL));
    if ((depth < static_cast<int64_t>(32LL))) {
      auto base = (static_cast<int64_t>(8LL) + (depth * static_cast<int64_t>(32LL)));
      ben::ffi_write_i64(st, base, cur_x0);
      ben::ffi_write_i64(st, (base + static_cast<int64_t>(8LL)), cur_y0);
      ben::ffi_write_i64(st, (base + static_cast<int64_t>(16LL)), cur_x1);
      ben::ffi_write_i64(st, (base + static_cast<int64_t>(24LL)), cur_y1);
      ben::ffi_write_i64(st, static_cast<int64_t>(0LL), (depth + static_cast<int64_t>(1LL)));
    }
  }
  BEN_TRACE_LINE(142);
  auto nx0 = (x * sc);
  BEN_TRACE_LINE(143);
  auto ny0 = (y * sc);
  BEN_TRACE_LINE(144);
  auto nx1 = ((x + w) * sc);
  BEN_TRACE_LINE(145);
  auto ny1 = ((y + h) * sc);
  BEN_TRACE_LINE(146);
  if ((nx0 < cur_x0)) {
    nx0 = ben::move(cur_x0);
  }
  BEN_TRACE_LINE(148);
  if ((ny0 < cur_y0)) {
    ny0 = ben::move(cur_y0);
  }
  BEN_TRACE_LINE(150);
  if ((nx1 > cur_x1)) {
    nx1 = ben::move(cur_x1);
  }
  BEN_TRACE_LINE(152);
  if ((ny1 > cur_y1)) {
    ny1 = ben::move(cur_y1);
  }
  BEN_TRACE_LINE(154);
  if ((nx0 < static_cast<int64_t>(0LL))) {
    nx0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(156);
  if ((ny0 < static_cast<int64_t>(0LL))) {
    ny0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(158);
  if ((nx1 > pw)) {
    nx1 = ben::move(pw);
  }
  BEN_TRACE_LINE(160);
  if ((ny1 > ph)) {
    ny1 = ben::move(ph);
  }
  BEN_TRACE_LINE(162);
  if ((nx1 < nx0)) {
    nx1 = nx0;
  }
  BEN_TRACE_LINE(164);
  if ((ny1 < ny0)) {
    ny1 = ny0;
  }
  BEN_TRACE_LINE(166);
  ui_canvas__w64(c, static_cast<int64_t>(5LL), nx0);
  BEN_TRACE_LINE(167);
  ui_canvas__w64(c, static_cast<int64_t>(6LL), ny0);
  BEN_TRACE_LINE(168);
  ui_canvas__w64(c, static_cast<int64_t>(7LL), nx1);
  BEN_TRACE_LINE(169);
  ui_canvas__w64(c, static_cast<int64_t>(8LL), ny1);
}

void ui_canvas__canvas_clip_pop(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_pop", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 171);
  BEN_TRACE_LINE(172);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(173);
  if ((c == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(175);
  auto st = ui_canvas__canvas_clip_stack();
  BEN_TRACE_LINE(176);
  {
    auto depth = ben::ffi_read_i64(st, static_cast<int64_t>(0LL));
    if ((depth > static_cast<int64_t>(0LL))) {
      auto nd = (depth - static_cast<int64_t>(1LL));
      auto base = (static_cast<int64_t>(8LL) + (nd * static_cast<int64_t>(32LL)));
      ui_canvas__w64(c, static_cast<int64_t>(5LL), ben::ffi_read_i64(st, base));
      ui_canvas__w64(c, static_cast<int64_t>(6LL), ben::ffi_read_i64(st, (base + static_cast<int64_t>(8LL))));
      ui_canvas__w64(c, static_cast<int64_t>(7LL), ben::ffi_read_i64(st, (base + static_cast<int64_t>(16LL))));
      ui_canvas__w64(c, static_cast<int64_t>(8LL), ben::ffi_read_i64(st, (base + static_cast<int64_t>(24LL))));
      ben::ffi_write_i64(st, static_cast<int64_t>(0LL), nd);
      return;
    }
  }
  BEN_TRACE_LINE(187);
  ui_canvas__w64(c, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(188);
  ui_canvas__w64(c, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(189);
  ui_canvas__w64(c, static_cast<int64_t>(7LL), ui_canvas__r64(c, static_cast<int64_t>(3LL)));
  BEN_TRACE_LINE(190);
  ui_canvas__w64(c, static_cast<int64_t>(8LL), ui_canvas__r64(c, static_cast<int64_t>(4LL)));
}

void ui_canvas__canvas_clip_reset(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_reset", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 192);
  BEN_TRACE_LINE(193);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(194);
  if ((c == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(196);
  auto st = ui_canvas__canvas_clip_stack();
  BEN_TRACE_LINE(197);
  {
    ben::ffi_write_i64(st, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(199);
  ui_canvas__w64(c, static_cast<int64_t>(5LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(200);
  ui_canvas__w64(c, static_cast<int64_t>(6LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(201);
  ui_canvas__w64(c, static_cast<int64_t>(7LL), ui_canvas__r64(c, static_cast<int64_t>(3LL)));
  BEN_TRACE_LINE(202);
  ui_canvas__w64(c, static_cast<int64_t>(8LL), ui_canvas__r64(c, static_cast<int64_t>(4LL)));
}

void ui_canvas__canvas_clip_set(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_set", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 204);
  BEN_TRACE_LINE(205);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(206);
  if ((c == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(208);
  auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(209);
  auto pw = ui_canvas__r64(c, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(210);
  auto ph = ui_canvas__r64(c, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(211);
  auto x0 = (x * sc);
  BEN_TRACE_LINE(212);
  auto y0 = (y * sc);
  BEN_TRACE_LINE(213);
  auto x1 = ((x + w) * sc);
  BEN_TRACE_LINE(214);
  auto y1 = ((y + h) * sc);
  BEN_TRACE_LINE(215);
  if ((x0 < static_cast<int64_t>(0LL))) {
    x0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(217);
  if ((x0 > pw)) {
    x0 = pw;
  }
  BEN_TRACE_LINE(219);
  if ((y0 < static_cast<int64_t>(0LL))) {
    y0 = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(221);
  if ((y0 > ph)) {
    y0 = ph;
  }
  BEN_TRACE_LINE(223);
  if ((x1 < x0)) {
    x1 = x0;
  }
  BEN_TRACE_LINE(225);
  if ((x1 > pw)) {
    x1 = ben::move(pw);
  }
  BEN_TRACE_LINE(227);
  if ((y1 < y0)) {
    y1 = y0;
  }
  BEN_TRACE_LINE(229);
  if ((y1 > ph)) {
    y1 = ben::move(ph);
  }
  BEN_TRACE_LINE(231);
  ui_canvas__w64(c, static_cast<int64_t>(5LL), x0);
  BEN_TRACE_LINE(232);
  ui_canvas__w64(c, static_cast<int64_t>(6LL), y0);
  BEN_TRACE_LINE(233);
  ui_canvas__w64(c, static_cast<int64_t>(7LL), x1);
  BEN_TRACE_LINE(234);
  ui_canvas__w64(c, static_cast<int64_t>(8LL), y1);
}

int64_t ui_canvas__canvas_pixels_ptr(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_pixels_ptr", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 236);
  BEN_TRACE_LINE(237);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(238);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(240);
  return ui_canvas__r64(c, static_cast<int64_t>(9LL));
}

int64_t ui_canvas__canvas_pixel_w(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_pixel_w", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 242);
  BEN_TRACE_LINE(243);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(244);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(246);
  return ui_canvas__r64(c, static_cast<int64_t>(3LL));
}

int64_t ui_canvas__canvas_pixel_h(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_pixel_h", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 248);
  BEN_TRACE_LINE(249);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(250);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(252);
  return ui_canvas__r64(c, static_cast<int64_t>(4LL));
}

int64_t ui_canvas__canvas_scale(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_scale", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 254);
  BEN_TRACE_LINE(255);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(256);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(258);
  return ui_canvas__r64(c, static_cast<int64_t>(2LL));
}

int64_t ui_canvas__canvas_logical_w(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_logical_w", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 260);
  BEN_TRACE_LINE(261);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(262);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(264);
  return ui_canvas__r64(c, static_cast<int64_t>(0LL));
}

int64_t ui_canvas__canvas_logical_h(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_logical_h", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 266);
  BEN_TRACE_LINE(267);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(268);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(270);
  return ui_canvas__r64(c, static_cast<int64_t>(1LL));
}

int64_t ui_canvas__canvas_clip_x0(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_x0", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 272);
  BEN_TRACE_LINE(273);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(274);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(276);
  return ui_canvas__r64(c, static_cast<int64_t>(5LL));
}

int64_t ui_canvas__canvas_clip_y0(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_y0", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 278);
  BEN_TRACE_LINE(279);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(280);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(282);
  return ui_canvas__r64(c, static_cast<int64_t>(6LL));
}

int64_t ui_canvas__canvas_clip_x1(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_x1", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 284);
  BEN_TRACE_LINE(285);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(286);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(288);
  return ui_canvas__r64(c, static_cast<int64_t>(7LL));
}

int64_t ui_canvas__canvas_clip_y1(int64_t id) {
  BEN_TRACE_FN("ui_canvas__canvas_clip_y1", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 290);
  BEN_TRACE_LINE(291);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(292);
  if ((c == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(294);
  return ui_canvas__r64(c, static_cast<int64_t>(8LL));
}

int64_t ui_canvas__pack_argb(int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui_canvas__pack_argb", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 299);
  BEN_TRACE_LINE(300);
  return (((((a % static_cast<int64_t>(256LL)) * static_cast<int64_t>(16777216LL)) + ((r % static_cast<int64_t>(256LL)) * static_cast<int64_t>(65536LL))) + ((g % static_cast<int64_t>(256LL)) * static_cast<int64_t>(256LL))) + (b % static_cast<int64_t>(256LL)));
}

void ui_canvas__blend_pixel(int64_t c, int64_t x, int64_t y, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui_canvas__blend_pixel", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 302);
  BEN_TRACE_LINE(303);
  if ((((((x < ui_canvas__r64(c, static_cast<int64_t>(5LL))) || (y < ui_canvas__r64(c, static_cast<int64_t>(6LL)))) || (x >= ui_canvas__r64(c, static_cast<int64_t>(7LL)))) || (y >= ui_canvas__r64(c, static_cast<int64_t>(8LL)))) || (a <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(305);
  auto px = ui_canvas__r64(c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(306);
  auto off = (((y * ui_canvas__r64(c, static_cast<int64_t>(3LL))) + x) * static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(307);
  {
    if ((a >= static_cast<int64_t>(255LL))) {
      ben::ffi_write_i32(px, off, ui_canvas__pack_argb(r, g, b, static_cast<int64_t>(255LL)));
    } else {
      auto dst = ben::ffi_read_u32(px, off);
      auto dr = ((dst / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(256LL));
      auto dg = ((dst / static_cast<int64_t>(256LL)) % static_cast<int64_t>(256LL));
      auto db = (dst % static_cast<int64_t>(256LL));
      auto inv = (static_cast<int64_t>(255LL) - a);
      auto nr = ((((r * a) + (dr * inv)) + static_cast<int64_t>(127LL)) / static_cast<int64_t>(255LL));
      auto ng = ((((g * a) + (dg * inv)) + static_cast<int64_t>(127LL)) / static_cast<int64_t>(255LL));
      auto nb = ((((b * a) + (db * inv)) + static_cast<int64_t>(127LL)) / static_cast<int64_t>(255LL));
      ben::ffi_write_i32(px, off, ui_canvas__pack_argb(nr, ng, nb, static_cast<int64_t>(255LL)));
    }
  }
}

void ui_canvas__fill_rounded_rect(int64_t id, int64_t lrx, int64_t lry, int64_t lrw, int64_t lrh, int64_t lrad, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui_canvas__fill_rounded_rect", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 321);
  BEN_TRACE_LINE(322);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(323);
  if (((((c == static_cast<int64_t>(0LL)) || (lrw <= static_cast<int64_t>(0LL))) || (lrh <= static_cast<int64_t>(0LL))) || (a <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(325);
  auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(326);
  auto rx = (lrx * sc);
  BEN_TRACE_LINE(327);
  auto ry = (lry * sc);
  BEN_TRACE_LINE(328);
  auto rw = (lrw * sc);
  BEN_TRACE_LINE(329);
  auto rh = (lrh * sc);
  BEN_TRACE_LINE(330);
  auto x0 = rx;
  BEN_TRACE_LINE(331);
  auto y0 = ry;
  BEN_TRACE_LINE(332);
  auto x1 = (rx + rw);
  BEN_TRACE_LINE(333);
  auto y1 = (ry + rh);
  BEN_TRACE_LINE(334);
  auto cx0 = ui_canvas__r64(c, static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(335);
  auto cy0 = ui_canvas__r64(c, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(336);
  auto cx1 = ui_canvas__r64(c, static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(337);
  auto cy1 = ui_canvas__r64(c, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(338);
  if ((x0 < cx0)) {
    x0 = ben::move(cx0);
  }
  BEN_TRACE_LINE(340);
  if ((y0 < cy0)) {
    y0 = ben::move(cy0);
  }
  BEN_TRACE_LINE(342);
  if ((x1 > cx1)) {
    x1 = ben::move(cx1);
  }
  BEN_TRACE_LINE(344);
  if ((y1 > cy1)) {
    y1 = ben::move(cy1);
  }
  BEN_TRACE_LINE(346);
  if (((x0 >= x1) || (y0 >= y1))) {
    return;
  }
  BEN_TRACE_LINE(348);
  auto px = ui_canvas__r64(c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(349);
  auto pw = ui_canvas__r64(c, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(350);
  auto rad = (lrad * sc);
  BEN_TRACE_LINE(351);
  if ((rad > (rw / static_cast<int64_t>(2LL)))) {
    rad = (rw / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(353);
  if ((rad > (rh / static_cast<int64_t>(2LL)))) {
    rad = (rh / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(355);
  if ((rad < static_cast<int64_t>(0LL))) {
    rad = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(357);
  auto packed = ui_canvas__pack_argb(r, g, b, static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(358);
  auto y = ben::move(y0);
  BEN_TRACE_LINE(359);
  while ((y < y1)) {
    auto x = x0;
    while ((x < x1)) {
      int64_t cov = static_cast<int64_t>(255LL);
      if ((rad > static_cast<int64_t>(0LL))) {
        int64_t dx = static_cast<int64_t>(0LL);
        int64_t dy = static_cast<int64_t>(0LL);
        if ((x < (rx + rad))) {
          dx = ((rx + rad) - x);
        } else {
          if ((x >= ((rx + rw) - rad))) {
            dx = ((x - ((rx + rw) - rad)) + static_cast<int64_t>(1LL));
          }
        }
        if ((y < (ry + rad))) {
          dy = ((ry + rad) - y);
        } else {
          if ((y >= ((ry + rh) - rad))) {
            dy = ((y - ((ry + rh) - rad)) + static_cast<int64_t>(1LL));
          }
        }
        if (((dx > static_cast<int64_t>(0LL)) && (dy > static_cast<int64_t>(0LL)))) {
          auto d2 = ((dx * dx) + (dy * dy));
          auto r2 = (rad * rad);
          auto ro = ((rad + static_cast<int64_t>(1LL)) * (rad + static_cast<int64_t>(1LL)));
          if ((d2 >= ro)) {
            cov = static_cast<int64_t>(0LL);
          } else {
            if ((d2 > r2)) {
              cov = (((ro - d2) * static_cast<int64_t>(255LL)) / (ro - r2));
            }
          }
        }
      }
      if ((cov > static_cast<int64_t>(0LL))) {
        auto eff_a = ((a * cov) / static_cast<int64_t>(255LL));
        if ((eff_a >= static_cast<int64_t>(255LL))) {
          {
            ben::ffi_write_i32(px, (((y * pw) + x) * static_cast<int64_t>(4LL)), packed);
          }
        } else {
          if ((eff_a > static_cast<int64_t>(0LL))) {
            ui_canvas__blend_pixel(c, x, y, r, g, b, eff_a);
          }
        }
      }
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
}

void ui_canvas__stroke_rounded_rect_w(int64_t id, int64_t lrx, int64_t lry, int64_t lrw, int64_t lrh, int64_t lrad, int64_t lbw, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui_canvas__stroke_rounded_rect_w", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 392);
  BEN_TRACE_LINE(393);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(394);
  if ((((((c == static_cast<int64_t>(0LL)) || (lrw <= static_cast<int64_t>(0LL))) || (lrh <= static_cast<int64_t>(0LL))) || (a <= static_cast<int64_t>(0LL))) || (lbw <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(396);
  auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(397);
  auto rx = (lrx * sc);
  BEN_TRACE_LINE(398);
  auto ry = (lry * sc);
  BEN_TRACE_LINE(399);
  auto rw = (lrw * sc);
  BEN_TRACE_LINE(400);
  auto rh = (lrh * sc);
  BEN_TRACE_LINE(401);
  auto rad = (lrad * sc);
  BEN_TRACE_LINE(402);
  if ((rad > (rw / static_cast<int64_t>(2LL)))) {
    rad = (rw / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(404);
  if ((rad > (rh / static_cast<int64_t>(2LL)))) {
    rad = (rh / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(406);
  if ((rad < static_cast<int64_t>(0LL))) {
    rad = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(408);
  auto x0 = rx;
  BEN_TRACE_LINE(409);
  auto y0 = ry;
  BEN_TRACE_LINE(410);
  auto x1 = (rx + rw);
  BEN_TRACE_LINE(411);
  auto y1 = (ry + rh);
  BEN_TRACE_LINE(412);
  auto cx0 = ui_canvas__r64(c, static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(413);
  auto cy0 = ui_canvas__r64(c, static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(414);
  auto cx1 = ui_canvas__r64(c, static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(415);
  auto cy1 = ui_canvas__r64(c, static_cast<int64_t>(8LL));
  BEN_TRACE_LINE(416);
  if ((x0 < cx0)) {
    x0 = ben::move(cx0);
  }
  BEN_TRACE_LINE(418);
  if ((y0 < cy0)) {
    y0 = ben::move(cy0);
  }
  BEN_TRACE_LINE(420);
  if ((x1 > cx1)) {
    x1 = ben::move(cx1);
  }
  BEN_TRACE_LINE(422);
  if ((y1 > cy1)) {
    y1 = ben::move(cy1);
  }
  BEN_TRACE_LINE(424);
  if (((x0 >= x1) || (y0 >= y1))) {
    return;
  }
  BEN_TRACE_LINE(426);
  auto bw = (lbw * sc);
  BEN_TRACE_LINE(427);
  if ((bw < static_cast<int64_t>(1LL))) {
    bw = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(429);
  auto y = ben::move(y0);
  BEN_TRACE_LINE(430);
  while ((y < y1)) {
    auto x = x0;
    while ((x < x1)) {
      auto on_edge = false;
      if ((rad == static_cast<int64_t>(0LL))) {
        on_edge = ((((x < (rx + bw)) || (x >= ((rx + rw) - bw))) || (y < (ry + bw))) || (y >= ((ry + rh) - bw)));
      } else {
        int64_t dx = static_cast<int64_t>(0LL);
        int64_t dy = static_cast<int64_t>(0LL);
        if ((x < (rx + rad))) {
          dx = ((rx + rad) - x);
        } else {
          if ((x >= ((rx + rw) - rad))) {
            dx = ((x - ((rx + rw) - rad)) + static_cast<int64_t>(1LL));
          }
        }
        if ((y < (ry + rad))) {
          dy = ((ry + rad) - y);
        } else {
          if ((y >= ((ry + rh) - rad))) {
            dy = ((y - ((ry + rh) - rad)) + static_cast<int64_t>(1LL));
          }
        }
        if (((dx > static_cast<int64_t>(0LL)) && (dy > static_cast<int64_t>(0LL)))) {
          auto d2 = ((dx * dx) + (dy * dy));
          auto ri = (rad - bw);
          if ((ri < static_cast<int64_t>(0LL))) {
            ri = static_cast<int64_t>(0LL);
          }
          on_edge = ((d2 <= (rad * rad)) && (d2 >= (ri * ri)));
        } else {
          on_edge = ((((x < (rx + bw)) || (x >= ((rx + rw) - bw))) || (y < (ry + bw))) || (y >= ((ry + rh) - bw)));
        }
      }
      if (on_edge) {
        ui_canvas__blend_pixel(c, x, y, r, g, b, a);
      }
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
}

void ui_canvas__stroke_rounded_rect(int64_t id, int64_t lrx, int64_t lry, int64_t lrw, int64_t lrh, int64_t lrad, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui_canvas__stroke_rounded_rect", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 460);
  BEN_TRACE_LINE(461);
  ui_canvas__stroke_rounded_rect_w(id, lrx, lry, lrw, lrh, lrad, static_cast<int64_t>(1LL), r, g, b, a);
}

void ui_canvas__fill_shadow(int64_t id, int64_t rx, int64_t ry, int64_t rw, int64_t rh, int64_t radius, int64_t spread, int64_t max_alpha) {
  BEN_TRACE_FN("ui_canvas__fill_shadow", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 463);
  BEN_TRACE_LINE(464);
  auto s = spread;
  BEN_TRACE_LINE(465);
  while ((s >= static_cast<int64_t>(1LL))) {
    auto a = ((max_alpha * ((spread - s) + static_cast<int64_t>(1LL))) / ((spread * spread) + static_cast<int64_t>(1LL)));
    if ((a > static_cast<int64_t>(0LL))) {
      ui_canvas__fill_rounded_rect(id, (rx - s), ((ry - s) + static_cast<int64_t>(1LL)), (rw + (static_cast<int64_t>(2LL) * s)), (rh + (static_cast<int64_t>(2LL) * s)), (radius + s), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), a);
    }
    s -= static_cast<int64_t>(1LL);
  }
}

void ui_canvas__draw_image_ppm(int64_t id, const ben::String& path, int64_t lx, int64_t ly, int64_t lw, int64_t lh) {
  BEN_TRACE_FN("ui_canvas__draw_image_ppm", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 472);
  BEN_TRACE_LINE(473);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(474);
  if (((((c == static_cast<int64_t>(0LL)) || path.empty()) || (lw <= static_cast<int64_t>(0LL))) || (lh <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(477);
  int64_t cp = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(478);
  int64_t n = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(479);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(h, ben::String("open"));
    auto fn_lseek = ben::ffi_dlsym(h, ben::String("lseek"));
    auto fn_read = ben::ffi_dlsym(h, ben::String("read"));
    auto fn_close = ben::ffi_dlsym(h, ben::String("close"));
    if (((((fn_open != static_cast<int64_t>(0LL)) && (fn_lseek != static_cast<int64_t>(0LL))) && (fn_read != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL)))) {
      auto fd = ben::ffi_call2(fn_open, ben::ffi_cstr(path), static_cast<int64_t>(0LL));
      if ((fd >= static_cast<int64_t>(0LL))) {
        auto fsize = ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
        (void)(ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
        if (((fsize >= static_cast<int64_t>(12LL)) && (fsize <= static_cast<int64_t>(67108864LL)))) {
          auto buf = ben::ffi_alloc(fsize);
          if ((buf != static_cast<int64_t>(0LL))) {
            int64_t off = static_cast<int64_t>(0LL);
            while ((off < fsize)) {
              auto got = ben::ffi_call3(fn_read, fd, (buf + off), (fsize - off));
              if ((got <= static_cast<int64_t>(0LL))) {
                break;
              }
              off += got;
            }
            cp = buf;
            n = off;
          }
        }
        (void)(ben::ffi_call1(fn_close, fd));
      }
    }
  }
  BEN_TRACE_LINE(502);
  if (((cp == static_cast<int64_t>(0LL)) || (n < static_cast<int64_t>(12LL)))) {
    if ((cp != static_cast<int64_t>(0LL))) {
      {
        ben::ffi_free(cp);
      }
    }
    return;
  }
  BEN_TRACE_LINE(507);
  auto is_rgb = false;
  BEN_TRACE_LINE(508);
  auto is_gray = false;
  BEN_TRACE_LINE(509);
  {
    auto b0 = ben::ffi_read_u8(cp, static_cast<int64_t>(0LL));
    auto b1 = ben::ffi_read_u8(cp, static_cast<int64_t>(1LL));
    is_rgb = ((b0 == static_cast<int64_t>(80LL)) && (b1 == static_cast<int64_t>(54LL)));
    is_gray = ((b0 == static_cast<int64_t>(80LL)) && (b1 == static_cast<int64_t>(53LL)));
  }
  BEN_TRACE_LINE(514);
  if (((!is_rgb) && (!is_gray))) {
    {
      ben::ffi_free(cp);
    }
    return;
  }
  BEN_TRACE_LINE(519);
  int64_t pos = static_cast<int64_t>(2LL);
  BEN_TRACE_LINE(520);
  ben::Array<int64_t> nums;
  BEN_TRACE_LINE(521);
  {
    while (((pos < n) && (__ben_field_or_len(nums) < static_cast<int64_t>(3LL)))) {
      auto ch = ben::ffi_read_u8(cp, pos);
      if ((ch == static_cast<int64_t>(35LL))) {
        while (((pos < n) && (ben::ffi_read_u8(cp, pos) != static_cast<int64_t>(10LL)))) {
          pos += static_cast<int64_t>(1LL);
        }
      } else {
        if (((((ch == static_cast<int64_t>(32LL)) || (ch == static_cast<int64_t>(9LL))) || (ch == static_cast<int64_t>(10LL))) || (ch == static_cast<int64_t>(13LL)))) {
          pos += static_cast<int64_t>(1LL);
        } else {
          if (((ch >= static_cast<int64_t>(48LL)) && (ch <= static_cast<int64_t>(57LL)))) {
            int64_t val = static_cast<int64_t>(0LL);
            while ((pos < n)) {
              auto d = ben::ffi_read_u8(cp, pos);
              if (((d >= static_cast<int64_t>(48LL)) && (d <= static_cast<int64_t>(57LL)))) {
                val = ((val * static_cast<int64_t>(10LL)) + (d - static_cast<int64_t>(48LL)));
                pos += static_cast<int64_t>(1LL);
              } else {
                break;
              }
            }
            nums.push_back(val);
          } else {
            pos += static_cast<int64_t>(1LL);
          }
        }
      }
    }
    if ((__ben_field_or_len(nums) >= static_cast<int64_t>(3LL))) {
      pos += static_cast<int64_t>(1LL);
      auto iw = ben::get_idx<0>(nums);
      auto ih = ben::get_idx<1>(nums);
      int64_t bpp = static_cast<int64_t>(1LL);
      if (is_rgb) {
        bpp = static_cast<int64_t>(3LL);
      }
      if ((((iw > static_cast<int64_t>(0LL)) && (ih > static_cast<int64_t>(0LL))) && ((pos + ((iw * ih) * bpp)) <= n))) {
        auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
        auto dx0 = (lx * sc);
        auto dy0 = (ly * sc);
        auto dw = (lw * sc);
        auto dh = (lh * sc);
        auto x0 = dx0;
        auto y0 = dy0;
        auto x1 = (dx0 + dw);
        auto y1 = (dy0 + dh);
        if ((x0 < ui_canvas__r64(c, static_cast<int64_t>(5LL)))) {
          x0 = ui_canvas__r64(c, static_cast<int64_t>(5LL));
        }
        if ((y0 < ui_canvas__r64(c, static_cast<int64_t>(6LL)))) {
          y0 = ui_canvas__r64(c, static_cast<int64_t>(6LL));
        }
        if ((x1 > ui_canvas__r64(c, static_cast<int64_t>(7LL)))) {
          x1 = ui_canvas__r64(c, static_cast<int64_t>(7LL));
        }
        if ((y1 > ui_canvas__r64(c, static_cast<int64_t>(8LL)))) {
          y1 = ui_canvas__r64(c, static_cast<int64_t>(8LL));
        }
        auto px = ui_canvas__r64(c, static_cast<int64_t>(9LL));
        auto pw = ui_canvas__r64(c, static_cast<int64_t>(3LL));
        auto y = y0;
        while ((y < y1)) {
          auto sy = (((y - dy0) * ih) / dh);
          if ((sy < static_cast<int64_t>(0LL))) {
            sy = static_cast<int64_t>(0LL);
          }
          if ((sy >= ih)) {
            sy = (ih - static_cast<int64_t>(1LL));
          }
          auto x = x0;
          while ((x < x1)) {
            auto sx = (((x - dx0) * iw) / dw);
            if ((sx < static_cast<int64_t>(0LL))) {
              sx = static_cast<int64_t>(0LL);
            }
            if ((sx >= iw)) {
              sx = (iw - static_cast<int64_t>(1LL));
            }
            auto soff = (pos + (((sy * iw) + sx) * bpp));
            auto r = ben::ffi_read_u8(cp, soff);
            auto g = r;
            auto b = r;
            if (is_rgb) {
              g = ben::ffi_read_u8(cp, (soff + static_cast<int64_t>(1LL)));
              b = ben::ffi_read_u8(cp, (soff + static_cast<int64_t>(2LL)));
            }
            ben::ffi_write_i32(px, (((y * pw) + x) * static_cast<int64_t>(4LL)), ui_canvas__pack_argb(r, g, b, static_cast<int64_t>(255LL)));
            x += static_cast<int64_t>(1LL);
          }
          y += static_cast<int64_t>(1LL);
        }
      }
    }
    ben::ffi_free(cp);
  }
}

void ui_canvas__draw_line(int64_t id, int64_t lx0, int64_t ly0, int64_t lx1, int64_t ly1, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui_canvas__draw_line", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 594);
  BEN_TRACE_LINE(595);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(596);
  if (((c == static_cast<int64_t>(0LL)) || (a <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(598);
  auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(599);
  auto x0 = (lx0 * sc);
  BEN_TRACE_LINE(600);
  auto y0 = (ly0 * sc);
  BEN_TRACE_LINE(601);
  auto x1 = (lx1 * sc);
  BEN_TRACE_LINE(602);
  auto y1 = (ly1 * sc);
  BEN_TRACE_LINE(603);
  auto dx = (x1 - x0);
  BEN_TRACE_LINE(604);
  if ((dx < static_cast<int64_t>(0LL))) {
    dx = (-dx);
  }
  BEN_TRACE_LINE(606);
  auto dy = (y1 - y0);
  BEN_TRACE_LINE(607);
  if ((dy < static_cast<int64_t>(0LL))) {
    dy = (-dy);
  }
  BEN_TRACE_LINE(609);
  int64_t sx = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(610);
  if ((x0 > x1)) {
    sx = (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(612);
  int64_t sy = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(613);
  if ((y0 > y1)) {
    sy = (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(615);
  auto err = (dx - dy);
  BEN_TRACE_LINE(616);
  int64_t steps = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(617);
  while ((steps < static_cast<int64_t>(8192LL))) {
    ui_canvas__blend_pixel(c, x0, y0, r, g, b, a);
    if (((x0 == x1) && (y0 == y1))) {
      break;
    }
    auto e2 = (err * static_cast<int64_t>(2LL));
    if ((e2 > (-dy))) {
      err -= dy;
      x0 += sx;
    }
    if ((e2 < dx)) {
      err += dx;
      y0 += sy;
    }
    steps += static_cast<int64_t>(1LL);
  }
}

bool ui_canvas__save_ppm(int64_t id, const ben::String& path) {
  BEN_TRACE_FN("ui_canvas__save_ppm", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 630);
  BEN_TRACE_LINE(631);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(632);
  if (((c == static_cast<int64_t>(0LL)) || path.empty())) {
    return false;
  }
  BEN_TRACE_LINE(634);
  auto w = ui_canvas__r64(c, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(635);
  auto h = ui_canvas__r64(c, static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(636);
  auto px = ui_canvas__r64(c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(637);
  if ((((w <= static_cast<int64_t>(0LL)) || (h <= static_cast<int64_t>(0LL))) || (px == static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(639);
  auto ok = false;
  BEN_TRACE_LINE(640);
  {
    auto rgb = ben::ffi_alloc(((w * h) * static_cast<int64_t>(3LL)));
    int64_t i = static_cast<int64_t>(0LL);
    auto total = (w * h);
    while ((i < total)) {
      auto v = ben::ffi_read_u32(px, (i * static_cast<int64_t>(4LL)));
      ben::ffi_write_u8(rgb, (i * static_cast<int64_t>(3LL)), ((v / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(256LL)));
      ben::ffi_write_u8(rgb, ((i * static_cast<int64_t>(3LL)) + static_cast<int64_t>(1LL)), ((v / static_cast<int64_t>(256LL)) % static_cast<int64_t>(256LL)));
      ben::ffi_write_u8(rgb, ((i * static_cast<int64_t>(3LL)) + static_cast<int64_t>(2LL)), (v % static_cast<int64_t>(256LL)));
      i += static_cast<int64_t>(1LL);
    }
    ok = ffi__write_ppm(path, w, h, rgb, ((w * h) * static_cast<int64_t>(3LL)), static_cast<int64_t>(1LL), (w * static_cast<int64_t>(3LL)));
    ben::ffi_free(rgb);
  }
  BEN_TRACE_LINE(652);
  return ok;
}

ben::String ui_canvas__fc_resolve(const ben::String& pattern_str) {
  BEN_TRACE_FN("ui_canvas__fc_resolve", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 661);
  BEN_TRACE_LINE(662);
  auto out = ben::String("");
  BEN_TRACE_LINE(663);
  {
    auto fc = ben::ffi_dlopen(ben::String("libfontconfig.so.1"));
    if ((fc != static_cast<int64_t>(0LL))) {
      auto fn_init = ben::ffi_dlsym(fc, ben::String("FcInit"));
      auto fn_parse = ben::ffi_dlsym(fc, ben::String("FcNameParse"));
      auto fn_csub = ben::ffi_dlsym(fc, ben::String("FcConfigSubstitute"));
      auto fn_dsub = ben::ffi_dlsym(fc, ben::String("FcDefaultSubstitute"));
      auto fn_match = ben::ffi_dlsym(fc, ben::String("FcFontMatch"));
      auto fn_getstr = ben::ffi_dlsym(fc, ben::String("FcPatternGetString"));
      auto fn_destroy = ben::ffi_dlsym(fc, ben::String("FcPatternDestroy"));
      if (((((fn_init != static_cast<int64_t>(0LL)) && (fn_parse != static_cast<int64_t>(0LL))) && (fn_match != static_cast<int64_t>(0LL))) && (fn_getstr != static_cast<int64_t>(0LL)))) {
        (void)(ben::ffi_call0(fn_init));
        auto pat = ben::ffi_call1(fn_parse, ben::ffi_cstr(pattern_str));
        if ((pat != static_cast<int64_t>(0LL))) {
          (void)(ben::ffi_call3(fn_csub, static_cast<int64_t>(0LL), pat, static_cast<int64_t>(0LL)));
          (void)(ben::ffi_call1(fn_dsub, pat));
          auto res_box = ben::ffi_alloc(static_cast<int64_t>(8LL));
          auto matched = ben::ffi_call3(fn_match, static_cast<int64_t>(0LL), pat, res_box);
          ben::ffi_free(res_box);
          (void)(ben::ffi_call1(fn_destroy, pat));
          if ((matched != static_cast<int64_t>(0LL))) {
            auto fbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
            ben::ffi_write_i64(fbox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
            if ((ben::ffi_call4(fn_getstr, matched, ben::ffi_cstr(ben::String("file")), static_cast<int64_t>(0LL), fbox) == static_cast<int64_t>(0LL))) {
              auto fptr = ben::ffi_read_ptr(fbox, static_cast<int64_t>(0LL));
              if ((fptr != static_cast<int64_t>(0LL))) {
                out = ben::ffi_read_cstr(fptr);
              }
            }
            ben::ffi_free(fbox);
            (void)(ben::ffi_call1(fn_destroy, matched));
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(692);
  return out;
}

int64_t ui_canvas__ft_new_face_path(int64_t st, const ben::String& path, int64_t idx) {
  BEN_TRACE_FN("ui_canvas__ft_new_face_path", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 694);
  BEN_TRACE_LINE(695);
  if (path.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(697);
  int64_t face = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(698);
  {
    auto fbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
    ben::ffi_write_i64(fbox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    auto rc = ben::ffi_call4(ui_canvas__r64(st, static_cast<int64_t>(8LL)), ui_canvas__r64(st, static_cast<int64_t>(2LL)), ben::ffi_cstr(path), idx, fbox);
    if ((rc == static_cast<int64_t>(0LL))) {
      face = ben::ffi_read_ptr(fbox, static_cast<int64_t>(0LL));
    }
    ben::ffi_free(fbox);
  }
  BEN_TRACE_LINE(705);
  return face;
}

ben::String ui_canvas__kde_font_family(const ben::String& key, const ben::String& fallback) {
  BEN_TRACE_FN("ui_canvas__kde_font_family", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 707);
  BEN_TRACE_LINE(708);
  auto home = env__get_env_or(ben::String("HOME"), ben::String(""));
  BEN_TRACE_LINE(709);
  if (home.empty()) {
    return fallback;
  }
  BEN_TRACE_LINE(711);
  auto raw = ben::or_else(fs__read_text((ben::to_str(home) + ben::String("/.config/kdeglobals"))), ben::String(""));
  BEN_TRACE_LINE(712);
  if (raw.empty()) {
    return fallback;
  }
  BEN_TRACE_LINE(714);
  auto in_gen = false;
  BEN_TRACE_LINE(715);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& line : __ben_iter) {
    auto t = line.trim();
    if (ben::str_starts_with(t, ben::String("["))) {
      in_gen = (t == ben::String("[General]"));
    } else {
      if ((in_gen && ben::str_starts_with(t, (ben::to_str(key) + ben::String("="))))) {
        auto val = ben::ben_slice(t, (__ben_field_or_len(key) + static_cast<int64_t>(1LL)), static_cast<int64_t>(t.size())).trim();
        auto parts = ben::str_split(val, ben::String(","));
        if (((!parts.empty()) && (!ben::get_idx<0>(parts).trim().empty()))) {
          return ben::get_idx<0>(parts).trim();
        }
      }
    }
  } }
  BEN_TRACE_LINE(724);
  return fallback;
}

int64_t ui_canvas__ft_state() {
  BEN_TRACE_FN("ui_canvas__ft_state", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 726);
  BEN_TRACE_LINE(727);
  int64_t st = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(728);
  {
    st = ben::ffi_global_get(static_cast<int64_t>(2LL));
    if ((st == static_cast<int64_t>(0LL))) {
      st = ben::ffi_alloc(static_cast<int64_t>(128LL));
      ben::ffi_memset(st, static_cast<int64_t>(0LL), static_cast<int64_t>(128LL));
      auto cache = ben::ffi_alloc((static_cast<int64_t>(8192LL) * static_cast<int64_t>(64LL)));
      ben::ffi_memset(cache, static_cast<int64_t>(0LL), (static_cast<int64_t>(8192LL) * static_cast<int64_t>(64LL)));
      ui_canvas__w64(st, static_cast<int64_t>(12LL), cache);
      ben::ffi_global_set(static_cast<int64_t>(2LL), st);
    }
  }
  BEN_TRACE_LINE(737);
  if ((ui_canvas__r64(st, static_cast<int64_t>(0LL)) != static_cast<int64_t>(0LL))) {
    return st;
  }
  BEN_TRACE_LINE(739);
  ui_canvas__w64(st, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(740);
  {
    auto ft = ben::ffi_dlopen(ben::String("libfreetype.so.6"));
    if ((ft != static_cast<int64_t>(0LL))) {
      auto fn_init = ben::ffi_dlsym(ft, ben::String("FT_Init_FreeType"));
      auto fn_nf = ben::ffi_dlsym(ft, ben::String("FT_New_Face"));
      auto fn_sp = ben::ffi_dlsym(ft, ben::String("FT_Set_Pixel_Sizes"));
      auto fn_lc = ben::ffi_dlsym(ft, ben::String("FT_Load_Char"));
      auto fn_ci = ben::ffi_dlsym(ft, ben::String("FT_Get_Char_Index"));
      ui_canvas__w64(st, static_cast<int64_t>(7LL), fn_init);
      ui_canvas__w64(st, static_cast<int64_t>(8LL), fn_nf);
      ui_canvas__w64(st, static_cast<int64_t>(9LL), fn_sp);
      ui_canvas__w64(st, static_cast<int64_t>(10LL), fn_lc);
      ui_canvas__w64(st, static_cast<int64_t>(11LL), fn_ci);
      if (((((fn_init != static_cast<int64_t>(0LL)) && (fn_nf != static_cast<int64_t>(0LL))) && (fn_sp != static_cast<int64_t>(0LL))) && (fn_lc != static_cast<int64_t>(0LL)))) {
        auto lbox = ben::ffi_alloc(static_cast<int64_t>(8LL));
        ben::ffi_write_i64(lbox, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
        if ((ben::ffi_call1(fn_init, lbox) == static_cast<int64_t>(0LL))) {
          ui_canvas__w64(st, static_cast<int64_t>(2LL), ben::ffi_read_ptr(lbox, static_cast<int64_t>(0LL)));
        }
        ben::ffi_free(lbox);
      }
    }
  }
  BEN_TRACE_LINE(759);
  if ((ui_canvas__r64(st, static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL))) {
    return st;
  }
  BEN_TRACE_LINE(762);
  auto mp = ui_canvas__fc_resolve(ben::String("monospace"));
  BEN_TRACE_LINE(763);
  auto f_mono = ui_canvas__ft_new_face_path(st, mp, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(764);
  auto mbp = ui_canvas__fc_resolve(ben::String("monospace:bold"));
  BEN_TRACE_LINE(765);
  auto f_mbold = ui_canvas__ft_new_face_path(st, mbp, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(766);
  if ((f_mbold == static_cast<int64_t>(0LL))) {
    f_mbold = f_mono;
  }
  BEN_TRACE_LINE(768);
  ui_canvas__w64(st, static_cast<int64_t>(5LL), f_mono);
  BEN_TRACE_LINE(769);
  ui_canvas__w64(st, static_cast<int64_t>(6LL), f_mbold);
  BEN_TRACE_LINE(771);
  int64_t f_reg = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(772);
  int64_t f_bold = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(773);
  auto kde_fam = ui_canvas__kde_font_family(ben::String("font"), ben::String("Inter"));
  BEN_TRACE_LINE(774);
  auto kfp = ui_canvas__fc_resolve(kde_fam);
  BEN_TRACE_LINE(775);
  if ((!kfp.empty())) {
    f_reg = ui_canvas__ft_new_face_path(st, kfp, static_cast<int64_t>(0LL));
    if ((f_reg != static_cast<int64_t>(0LL))) {
      if (ben::str_ends_with(kfp, ben::String("Inter.ttc"))) {
        f_bold = ui_canvas__ft_new_face_path(st, kfp, static_cast<int64_t>(12LL));
      }
      if ((f_bold == static_cast<int64_t>(0LL))) {
        auto kbp = ui_canvas__fc_resolve((ben::to_str(kde_fam) + ben::String(":bold")));
        if ((!kbp.empty())) {
          f_bold = ui_canvas__ft_new_face_path(st, kbp, static_cast<int64_t>(0LL));
        }
      }
    }
  }
  BEN_TRACE_LINE(785);
  if ((f_reg == static_cast<int64_t>(0LL))) {
    f_reg = ui_canvas__ft_new_face_path(st, ben::String("/run/current-system/sw/share/X11/fonts/Inter.ttc"), static_cast<int64_t>(0LL));
    if ((f_reg != static_cast<int64_t>(0LL))) {
      f_bold = ui_canvas__ft_new_face_path(st, ben::String("/run/current-system/sw/share/X11/fonts/Inter.ttc"), static_cast<int64_t>(12LL));
    }
  }
  BEN_TRACE_LINE(789);
  if ((f_reg == static_cast<int64_t>(0LL))) {
    auto sp = ui_canvas__fc_resolve(ben::String("sans-serif"));
    f_reg = ui_canvas__ft_new_face_path(st, sp, static_cast<int64_t>(0LL));
    auto sbp = ui_canvas__fc_resolve(ben::String("sans-serif:bold"));
    f_bold = ui_canvas__ft_new_face_path(st, sbp, static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(794);
  if ((f_reg == static_cast<int64_t>(0LL))) {
    f_reg = ben::move(f_mono);
  }
  BEN_TRACE_LINE(796);
  if ((f_bold == static_cast<int64_t>(0LL))) {
    f_bold = f_reg;
  }
  BEN_TRACE_LINE(798);
  ui_canvas__w64(st, static_cast<int64_t>(3LL), f_reg);
  BEN_TRACE_LINE(799);
  ui_canvas__w64(st, static_cast<int64_t>(4LL), f_bold);
  BEN_TRACE_LINE(800);
  if ((f_reg != static_cast<int64_t>(0LL))) {
    ui_canvas__w64(st, static_cast<int64_t>(1LL), static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(802);
  return st;
}

int64_t ui_canvas__next_utf8_packed(int64_t cp, int64_t n, int64_t idx) {
  BEN_TRACE_FN("ui_canvas__next_utf8_packed", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 805);
  BEN_TRACE_LINE(806);
  int64_t res = ((static_cast<int64_t>(63LL) * static_cast<int64_t>(16LL)) + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(807);
  {
    auto b0 = ben::ffi_read_u8(cp, idx);
    if ((b0 < static_cast<int64_t>(128LL))) {
      res = ((b0 * static_cast<int64_t>(16LL)) + static_cast<int64_t>(1LL));
    } else {
      if ((((b0 / static_cast<int64_t>(32LL)) == static_cast<int64_t>(6LL)) && ((idx + static_cast<int64_t>(1LL)) < n))) {
        auto b1 = ben::ffi_read_u8(cp, (idx + static_cast<int64_t>(1LL)));
        auto code = (((b0 % static_cast<int64_t>(32LL)) * static_cast<int64_t>(64LL)) + (b1 % static_cast<int64_t>(64LL)));
        res = ((code * static_cast<int64_t>(16LL)) + static_cast<int64_t>(2LL));
      } else {
        if ((((b0 / static_cast<int64_t>(16LL)) == static_cast<int64_t>(14LL)) && ((idx + static_cast<int64_t>(2LL)) < n))) {
          auto b1 = ben::ffi_read_u8(cp, (idx + static_cast<int64_t>(1LL)));
          auto b2 = ben::ffi_read_u8(cp, (idx + static_cast<int64_t>(2LL)));
          auto code = ((((b0 % static_cast<int64_t>(16LL)) * static_cast<int64_t>(4096LL)) + ((b1 % static_cast<int64_t>(64LL)) * static_cast<int64_t>(64LL))) + (b2 % static_cast<int64_t>(64LL)));
          res = ((code * static_cast<int64_t>(16LL)) + static_cast<int64_t>(3LL));
        } else {
          if ((((b0 / static_cast<int64_t>(8LL)) == static_cast<int64_t>(30LL)) && ((idx + static_cast<int64_t>(3LL)) < n))) {
            auto b1 = ben::ffi_read_u8(cp, (idx + static_cast<int64_t>(1LL)));
            auto b2 = ben::ffi_read_u8(cp, (idx + static_cast<int64_t>(2LL)));
            auto b3 = ben::ffi_read_u8(cp, (idx + static_cast<int64_t>(3LL)));
            auto code = (((((b0 % static_cast<int64_t>(8LL)) * static_cast<int64_t>(262144LL)) + ((b1 % static_cast<int64_t>(64LL)) * static_cast<int64_t>(4096LL))) + ((b2 % static_cast<int64_t>(64LL)) * static_cast<int64_t>(64LL))) + (b3 % static_cast<int64_t>(64LL)));
            res = ((code * static_cast<int64_t>(16LL)) + static_cast<int64_t>(4LL));
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(826);
  return res;
}

int64_t ui_canvas__ft_get_glyph(int64_t st, int64_t cp, int64_t px_size, bool bold, bool mono) {
  BEN_TRACE_FN("ui_canvas__ft_get_glyph", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 828);
  BEN_TRACE_LINE(829);
  if ((ui_canvas__r64(st, static_cast<int64_t>(1LL)) == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(831);
  int64_t flags = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(832);
  if (mono) {
    flags += static_cast<int64_t>(2LL);
  }
  BEN_TRACE_LINE(834);
  if (bold) {
    flags += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(836);
  auto key = (((cp * static_cast<int64_t>(131072LL)) + ((px_size % static_cast<int64_t>(32768LL)) * static_cast<int64_t>(4LL))) + flags);
  BEN_TRACE_LINE(837);
  if ((key == static_cast<int64_t>(0LL))) {
    key = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(839);
  auto base_idx = (((key * static_cast<int64_t>(2654435761LL)) / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(8192LL));
  BEN_TRACE_LINE(840);
  if ((base_idx < static_cast<int64_t>(0LL))) {
    base_idx = (-base_idx);
  }
  BEN_TRACE_LINE(842);
  auto cg = (ui_canvas__r64(st, static_cast<int64_t>(12LL)) + (base_idx * static_cast<int64_t>(64LL)));
  BEN_TRACE_LINE(843);
  int64_t probe = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(844);
  while ((probe < static_cast<int64_t>(8LL))) {
    auto cand = (ui_canvas__r64(st, static_cast<int64_t>(12LL)) + (((base_idx + probe) % static_cast<int64_t>(8192LL)) * static_cast<int64_t>(64LL)));
    auto ck = ui_canvas__r64(cand, static_cast<int64_t>(0LL));
    if ((ck == key)) {
      return cand;
    }
    if ((ck == static_cast<int64_t>(0LL))) {
      cg = cand;
      break;
    }
    probe += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(853);
  auto face = ui_canvas__r64(st, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(854);
  if (mono) {
    if ((bold && (ui_canvas__r64(st, static_cast<int64_t>(6LL)) != static_cast<int64_t>(0LL)))) {
      face = ui_canvas__r64(st, static_cast<int64_t>(6LL));
    } else {
      if ((ui_canvas__r64(st, static_cast<int64_t>(5LL)) != static_cast<int64_t>(0LL))) {
        face = ui_canvas__r64(st, static_cast<int64_t>(5LL));
      }
    }
  } else {
    if ((bold && (ui_canvas__r64(st, static_cast<int64_t>(4LL)) != static_cast<int64_t>(0LL)))) {
      face = ui_canvas__r64(st, static_cast<int64_t>(4LL));
    }
  }
  BEN_TRACE_LINE(861);
  auto fn_ci = ui_canvas__r64(st, static_cast<int64_t>(11LL));
  BEN_TRACE_LINE(862);
  if ((fn_ci != static_cast<int64_t>(0LL))) {
    {
      if ((ben::ffi_call2(fn_ci, face, cp) == static_cast<int64_t>(0LL))) {
        if ((((!mono) && (ui_canvas__r64(st, static_cast<int64_t>(5LL)) != static_cast<int64_t>(0LL))) && (ben::ffi_call2(fn_ci, ui_canvas__r64(st, static_cast<int64_t>(5LL)), cp) != static_cast<int64_t>(0LL)))) {
          if ((bold && (ui_canvas__r64(st, static_cast<int64_t>(6LL)) != static_cast<int64_t>(0LL)))) {
            face = ui_canvas__r64(st, static_cast<int64_t>(6LL));
          } else {
            face = ui_canvas__r64(st, static_cast<int64_t>(5LL));
          }
        } else {
          if (((mono && (ui_canvas__r64(st, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL))) && (ben::ffi_call2(fn_ci, ui_canvas__r64(st, static_cast<int64_t>(3LL)), cp) != static_cast<int64_t>(0LL)))) {
            if ((bold && (ui_canvas__r64(st, static_cast<int64_t>(4LL)) != static_cast<int64_t>(0LL)))) {
              face = ui_canvas__r64(st, static_cast<int64_t>(4LL));
            } else {
              face = ui_canvas__r64(st, static_cast<int64_t>(3LL));
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(875);
  auto ok = false;
  BEN_TRACE_LINE(876);
  {
    (void)(ben::ffi_call3(ui_canvas__r64(st, static_cast<int64_t>(9LL)), face, static_cast<int64_t>(0LL), px_size));
    if ((ben::ffi_call3(ui_canvas__r64(st, static_cast<int64_t>(10LL)), face, cp, static_cast<int64_t>(65540LL)) == static_cast<int64_t>(0LL))) {
      auto slot = ben::ffi_read_ptr(face, static_cast<int64_t>(152LL));
      auto adv_x = ben::ffi_read_i64(slot, static_cast<int64_t>(128LL));
      auto rows = ben::ffi_read_u32(slot, static_cast<int64_t>(152LL));
      auto bw = ben::ffi_read_u32(slot, static_cast<int64_t>(156LL));
      auto pitch = ben::ffi_read_i32(slot, static_cast<int64_t>(160LL));
      auto buf = ben::ffi_read_ptr(slot, static_cast<int64_t>(168LL));
      auto bleft = ben::ffi_read_i32(slot, static_cast<int64_t>(192LL));
      auto btop = ben::ffi_read_i32(slot, static_cast<int64_t>(196LL));
      auto old_a = ui_canvas__r64(cg, static_cast<int64_t>(6LL));
      if ((old_a != static_cast<int64_t>(0LL))) {
        ben::ffi_free(old_a);
      }
      int64_t alpha_ptr = static_cast<int64_t>(0LL);
      if ((((bw > static_cast<int64_t>(0LL)) && (rows > static_cast<int64_t>(0LL))) && (buf != static_cast<int64_t>(0LL)))) {
        alpha_ptr = ben::ffi_alloc((bw * rows));
        int64_t row = static_cast<int64_t>(0LL);
        while ((row < rows)) {
          int64_t col = static_cast<int64_t>(0LL);
          while ((col < bw)) {
            auto v = ben::ffi_read_u8(buf, ((row * pitch) + col));
            if (((v > static_cast<int64_t>(0LL)) && (v < static_cast<int64_t>(255LL)))) {
              v = (v + ((v * (static_cast<int64_t>(255LL) - v)) / static_cast<int64_t>(480LL)));
              if ((v > static_cast<int64_t>(255LL))) {
                v = static_cast<int64_t>(255LL);
              }
            }
            ben::ffi_write_u8(alpha_ptr, ((row * bw) + col), v);
            col += static_cast<int64_t>(1LL);
          }
          row += static_cast<int64_t>(1LL);
        }
      }
      ui_canvas__w64(cg, static_cast<int64_t>(0LL), key);
      ui_canvas__w64(cg, static_cast<int64_t>(1LL), adv_x);
      ui_canvas__w64(cg, static_cast<int64_t>(2LL), bw);
      ui_canvas__w64(cg, static_cast<int64_t>(3LL), rows);
      ui_canvas__w64(cg, static_cast<int64_t>(4LL), bleft);
      ui_canvas__w64(cg, static_cast<int64_t>(5LL), btop);
      ui_canvas__w64(cg, static_cast<int64_t>(6LL), alpha_ptr);
      ui_canvas__w64(cg, static_cast<int64_t>(7LL), (-static_cast<int64_t>(1LL)));
      ok = true;
    }
  }
  BEN_TRACE_LINE(916);
  if ((!ok)) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(918);
  return cg;
}

int64_t ui_canvas__default_scale() {
  BEN_TRACE_FN("ui_canvas__default_scale", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 920);
  BEN_TRACE_LINE(921);
  int64_t sc = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(922);
  auto c = ui_canvas__canvas_slot(static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(923);
  if (((c != static_cast<int64_t>(0LL)) && (ui_canvas__r64(c, static_cast<int64_t>(9LL)) != static_cast<int64_t>(0LL)))) {
    sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  } else {
    auto s1 = ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String(""));
    auto s2 = ben::or_else(ben::env_get(ben::String("SHEAF_SCREENSHOT")), ben::String(""));
    if ((s1.empty() && s2.empty())) {
      {
        auto wl_p = ben::ffi_global_get(static_cast<int64_t>(0LL));
        if ((wl_p != static_cast<int64_t>(0LL))) {
          sc = ben::ffi_read_i64(wl_p, (static_cast<int64_t>(33LL) * static_cast<int64_t>(8LL)));
        }
      }
    }
  }
  BEN_TRACE_LINE(933);
  if (((sc < static_cast<int64_t>(1LL)) || (sc > static_cast<int64_t>(4LL)))) {
    sc = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(935);
  return sc;
}

int64_t ui_canvas__measure_text_px_scaled(const ben::String& text, int64_t px_size, int64_t sc, bool bold, bool mono) {
  BEN_TRACE_FN("ui_canvas__measure_text_px_scaled", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 937);
  BEN_TRACE_LINE(938);
  auto ps = px_size;
  BEN_TRACE_LINE(939);
  if ((ps < static_cast<int64_t>(6LL))) {
    ps = static_cast<int64_t>(13LL);
  }
  BEN_TRACE_LINE(941);
  auto scale = sc;
  BEN_TRACE_LINE(942);
  if ((scale < static_cast<int64_t>(1LL))) {
    scale = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(944);
  auto st = ui_canvas__ft_state();
  BEN_TRACE_LINE(945);
  if ((ui_canvas__r64(st, static_cast<int64_t>(1LL)) == static_cast<int64_t>(0LL))) {
    return (__ben_field_or_len(text) * ((ps * static_cast<int64_t>(6LL)) / static_cast<int64_t>(10LL)));
  }
  BEN_TRACE_LINE(947);
  auto px = (ps * scale);
  BEN_TRACE_LINE(948);
  int64_t pen = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(949);
  auto n = __ben_field_or_len(text);
  BEN_TRACE_LINE(950);
  {
    auto cp_str = ben::ffi_cstr(text);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto pk = ui_canvas__next_utf8_packed(cp_str, n, i);
      auto code = (pk / static_cast<int64_t>(16LL));
      auto step = (pk % static_cast<int64_t>(16LL));
      i += step;
      auto cg = ui_canvas__ft_get_glyph(st, code, px, bold, mono);
      if ((cg != static_cast<int64_t>(0LL))) {
        pen += ui_canvas__r64(cg, static_cast<int64_t>(1LL));
      }
    }
  }
  BEN_TRACE_LINE(961);
  return ((pen + (static_cast<int64_t>(32LL) * scale)) / (static_cast<int64_t>(64LL) * scale));
}

int64_t ui_canvas__measure_text_px(const ben::String& text, int64_t px_size, bool bold, bool mono) {
  BEN_TRACE_FN("ui_canvas__measure_text_px", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 963);
  BEN_TRACE_LINE(964);
  return ui_canvas__measure_text_px_scaled(text, px_size, ui_canvas__default_scale(), bold, mono);
}

int64_t ui_canvas__measure_text_ink_packed(const ben::String& text, int64_t px_size, int64_t sc, bool bold, bool mono) {
  BEN_TRACE_FN("ui_canvas__measure_text_ink_packed", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 967);
  BEN_TRACE_LINE(968);
  auto ps = px_size;
  BEN_TRACE_LINE(969);
  if ((ps < static_cast<int64_t>(6LL))) {
    ps = static_cast<int64_t>(13LL);
  }
  BEN_TRACE_LINE(971);
  auto scale = sc;
  BEN_TRACE_LINE(972);
  if ((scale < static_cast<int64_t>(1LL))) {
    scale = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(974);
  auto st = ui_canvas__ft_state();
  BEN_TRACE_LINE(975);
  if (((ui_canvas__r64(st, static_cast<int64_t>(1LL)) == static_cast<int64_t>(0LL)) || text.empty())) {
    auto w = ui_canvas__measure_text_px_scaled(text, ps, scale, bold, mono);
    return ((w * static_cast<int64_t>(65536LL)) + static_cast<int64_t>(32768LL));
  }
  BEN_TRACE_LINE(978);
  auto px = (ps * scale);
  BEN_TRACE_LINE(979);
  int64_t pen = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(980);
  int64_t min_x = static_cast<int64_t>(1000000LL);
  BEN_TRACE_LINE(981);
  int64_t max_x = (-static_cast<int64_t>(1000000LL));
  BEN_TRACE_LINE(982);
  auto n = __ben_field_or_len(text);
  BEN_TRACE_LINE(983);
  {
    auto cp_str = ben::ffi_cstr(text);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto pk = ui_canvas__next_utf8_packed(cp_str, n, i);
      auto code = (pk / static_cast<int64_t>(16LL));
      auto step = (pk % static_cast<int64_t>(16LL));
      i += step;
      auto cg = ui_canvas__ft_get_glyph(st, code, px, bold, mono);
      if ((cg != static_cast<int64_t>(0LL))) {
        auto bw = ui_canvas__r64(cg, static_cast<int64_t>(2LL));
        auto bleft = ui_canvas__r64(cg, static_cast<int64_t>(4LL));
        if ((bw > static_cast<int64_t>(0LL))) {
          auto gx0 = (((pen + static_cast<int64_t>(32LL)) / static_cast<int64_t>(64LL)) + bleft);
          auto gx1 = (gx0 + bw);
          if ((gx0 < min_x)) {
            min_x = gx0;
          }
          if ((gx1 > max_x)) {
            max_x = gx1;
          }
        }
        pen += ui_canvas__r64(cg, static_cast<int64_t>(1LL));
      }
    }
  }
  BEN_TRACE_LINE(1003);
  if ((min_x >= max_x)) {
    auto w = ((pen + (static_cast<int64_t>(32LL) * scale)) / (static_cast<int64_t>(64LL) * scale));
    return ((w * static_cast<int64_t>(65536LL)) + static_cast<int64_t>(32768LL));
  }
  BEN_TRACE_LINE(1006);
  auto ink_min_l = ((min_x + (scale / static_cast<int64_t>(2LL))) / scale);
  BEN_TRACE_LINE(1007);
  auto ink_w_l = (((max_x - min_x) + (scale / static_cast<int64_t>(2LL))) / scale);
  BEN_TRACE_LINE(1008);
  return ((ink_w_l * static_cast<int64_t>(65536LL)) + (ink_min_l + static_cast<int64_t>(32768LL)));
}

void ui_canvas__draw_text_ttf(int64_t id, int64_t lx, int64_t ly, const ben::String& text, int64_t lpx, bool bold, int64_t r, int64_t g, int64_t b, int64_t a, bool mono) {
  BEN_TRACE_FN("ui_canvas__draw_text_ttf", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1010);
  BEN_TRACE_LINE(1011);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(1012);
  if (((c == static_cast<int64_t>(0LL)) || text.empty())) {
    return;
  }
  BEN_TRACE_LINE(1014);
  auto ps = lpx;
  BEN_TRACE_LINE(1015);
  if ((ps < static_cast<int64_t>(6LL))) {
    ps = static_cast<int64_t>(13LL);
  }
  BEN_TRACE_LINE(1017);
  auto st = ui_canvas__ft_state();
  BEN_TRACE_LINE(1018);
  if ((ui_canvas__r64(st, static_cast<int64_t>(1LL)) == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(1020);
  auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1021);
  auto px_size = (ps * sc);
  BEN_TRACE_LINE(1022);
  auto baseline = ((ly * sc) + ((px_size * static_cast<int64_t>(84LL)) / static_cast<int64_t>(100LL)));
  BEN_TRACE_LINE(1023);
  auto pen = ((lx * sc) * static_cast<int64_t>(64LL));
  BEN_TRACE_LINE(1024);
  auto n = __ben_field_or_len(text);
  BEN_TRACE_LINE(1025);
  {
    auto cp_str = ben::ffi_cstr(text);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto pk = ui_canvas__next_utf8_packed(cp_str, n, i);
      auto code = (pk / static_cast<int64_t>(16LL));
      auto step = (pk % static_cast<int64_t>(16LL));
      i += step;
      auto cg = ui_canvas__ft_get_glyph(st, code, px_size, bold, mono);
      if ((cg != static_cast<int64_t>(0LL))) {
        auto bw = ui_canvas__r64(cg, static_cast<int64_t>(2LL));
        auto rows = ui_canvas__r64(cg, static_cast<int64_t>(3LL));
        auto bleft = ui_canvas__r64(cg, static_cast<int64_t>(4LL));
        auto btop = ui_canvas__r64(cg, static_cast<int64_t>(5LL));
        auto ap = ui_canvas__r64(cg, static_cast<int64_t>(6LL));
        if ((((bw > static_cast<int64_t>(0LL)) && (rows > static_cast<int64_t>(0LL))) && (ap != static_cast<int64_t>(0LL)))) {
          auto gx0 = (((pen + static_cast<int64_t>(32LL)) / static_cast<int64_t>(64LL)) + bleft);
          auto gy0 = (baseline - btop);
          int64_t ry = static_cast<int64_t>(0LL);
          while ((ry < rows)) {
            int64_t rx = static_cast<int64_t>(0LL);
            while ((rx < bw)) {
              auto ga = ben::ffi_read_u8(ap, ((ry * bw) + rx));
              if ((ga > static_cast<int64_t>(0LL))) {
                ui_canvas__blend_pixel(c, (gx0 + rx), (gy0 + ry), r, g, b, ((ga * a) / static_cast<int64_t>(255LL)));
              }
              rx += static_cast<int64_t>(1LL);
            }
            ry += static_cast<int64_t>(1LL);
          }
        }
        pen += ui_canvas__r64(cg, static_cast<int64_t>(1LL));
      }
    }
  }
}

SvgLoader ui_canvas__load_svg() {
  BEN_TRACE_FN("ui_canvas__load_svg", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1069);
  BEN_TRACE_LINE(1070);
  auto rsvg = ffi__open(ben::String("librsvg-2.so.2"));
  auto cairo = ffi__open(ben::String("libcairo.so.2"));
  return SvgLoader{rsvg, cairo, Lib__sym(rsvg, ben::String("rsvg_handle_new_from_file")), Lib__sym(rsvg, ben::String("rsvg_handle_render_document")), Lib__sym(rsvg, ben::String("g_object_unref")), Lib__sym(cairo, ben::String("cairo_image_surface_create_for_data")), Lib__sym(cairo, ben::String("cairo_surface_flush")), Lib__sym(cairo, ben::String("cairo_surface_destroy")), Lib__sym(cairo, ben::String("cairo_create")), Lib__sym(cairo, ben::String("cairo_destroy"))};
}

FontLoader ui_canvas__load_fonts() {
  BEN_TRACE_FN("ui_canvas__load_fonts", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1124);
  BEN_TRACE_LINE(1125);
  auto ft = ffi__open(ben::String("libfreetype.so.6"));
  auto fc = ffi__open(ben::String("libfontconfig.so.1"));
  return FontLoader{ft, fc, Lib__sym(ft, ben::String("FT_Init_FreeType")), Lib__sym(ft, ben::String("FT_Done_FreeType")), Lib__sym(ft, ben::String("FT_New_Face")), Lib__sym(fc, ben::String("FcInitLoadConfigAndFonts"))};
}

ben::String ui_canvas__resolve_icon_svg(const ben::String& names_spec, int64_t px) {
  BEN_TRACE_FN("ui_canvas__resolve_icon_svg", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1140);
  BEN_TRACE_LINE(1141);
  auto themes = ben::make_arr_or_tup(ben::String("/run/current-system/sw/share/icons/breeze-dark"), ben::String("/run/current-system/sw/share/icons/Adwaita"), ben::String("/run/current-system/sw/share/icons/breeze"), ben::String("/usr/share/icons/breeze-dark"));
  BEN_TRACE_LINE(1147);
  auto dirs = ben::make_arr_or_tup(ben::String("actions/16"), ben::String("actions/22"), ben::String("actions/24"), ben::String("actions/32"), ben::String("devices/22"), ben::String("devices/24"), ben::String("devices/32"), ben::String("devices/64"), ben::String("status/16"), ben::String("status/22"), ben::String("status/24"), ben::String("places/16"), ben::String("places/22"), ben::String("places/24"), ben::String("scalable/actions"), ben::String("scalable/devices"), ben::String("scalable/status"), ben::String("scalable/places"));
  BEN_TRACE_LINE(1154);
  if ((px >= static_cast<int64_t>(36LL))) {
    dirs = ben::make_arr_or_tup(ben::String("devices/64"), ben::String("devices/48"), ben::String("devices/32"), ben::String("devices/24"), ben::String("actions/32"), ben::String("actions/24"), ben::String("actions/22"), ben::String("actions/16"), ben::String("status/24"), ben::String("status/22"), ben::String("places/32"), ben::String("places/24"), ben::String("scalable/devices"), ben::String("scalable/actions"), ben::String("scalable/status"), ben::String("scalable/places"));
  }
  BEN_TRACE_LINE(1161);
  { auto __ben_iter = ben::str_split(names_spec, ben::String("|"));
  for (const auto& raw_nm : __ben_iter) {
    auto nm = raw_nm.trim();
    if (nm.empty()) {
      continue;
    }
    { auto __ben_iter = themes;
    for (const auto& th : __ben_iter) {
      { auto __ben_iter = dirs;
      for (const auto& d : __ben_iter) {
        auto cand = (ben::to_str(th) + ben::String("/") + ben::to_str(d) + ben::String("/") + ben::to_str(nm) + ben::String(".svg"));
        if (fs__path_exists(cand)) {
          return cand;
        }
      } }
    } }
  } }
  BEN_TRACE_LINE(1170);
  return ben::String("");
}

int64_t ui_canvas__svg_cache() {
  BEN_TRACE_FN("ui_canvas__svg_cache", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1173);
  BEN_TRACE_LINE(1174);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1175);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(3LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc((static_cast<int64_t>(512LL) * static_cast<int64_t>(40LL)));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), (static_cast<int64_t>(512LL) * static_cast<int64_t>(40LL)));
      ben::ffi_global_set(static_cast<int64_t>(3LL), p);
    }
  }
  BEN_TRACE_LINE(1181);
  return p;
}

int64_t ui_canvas__str_hash64(const ben::String& s, int64_t salt) {
  BEN_TRACE_FN("ui_canvas__str_hash64", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1183);
  BEN_TRACE_LINE(1184);
  int64_t h = (static_cast<int64_t>(1469598103934665603LL) + salt);
  BEN_TRACE_LINE(1185);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(1186);
  {
    auto cp = ben::ffi_cstr(s);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto b = ben::ffi_read_u8(cp, i);
      h = ((h * static_cast<int64_t>(1099511628211LL)) + b);
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(1193);
  if ((h == static_cast<int64_t>(0LL))) {
    h = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1195);
  return h;
}

int64_t ui_canvas__svg_get_slot(const ben::String& names_spec, int64_t px) {
  BEN_TRACE_FN("ui_canvas__svg_get_slot", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1197);
  BEN_TRACE_LINE(1198);
  if ((names_spec.empty() || (px <= static_cast<int64_t>(0LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1200);
  auto key = ui_canvas__str_hash64(names_spec, (px * static_cast<int64_t>(131LL)));
  BEN_TRACE_LINE(1201);
  auto base_idx = (key % static_cast<int64_t>(512LL));
  BEN_TRACE_LINE(1202);
  if ((base_idx < static_cast<int64_t>(0LL))) {
    base_idx = (-base_idx);
  }
  BEN_TRACE_LINE(1204);
  auto slot = (ui_canvas__svg_cache() + (base_idx * static_cast<int64_t>(40LL)));
  BEN_TRACE_LINE(1205);
  int64_t buf = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1206);
  auto hit = false;
  BEN_TRACE_LINE(1207);
  int64_t probe = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1208);
  while ((probe < static_cast<int64_t>(4LL))) {
    auto pi = ((base_idx + probe) % static_cast<int64_t>(512LL));
    auto cand_slot = (ui_canvas__svg_cache() + (pi * static_cast<int64_t>(40LL)));
    if ((((ui_canvas__r64(cand_slot, static_cast<int64_t>(0LL)) == key) && (ui_canvas__r64(cand_slot, static_cast<int64_t>(1LL)) == px)) && (ui_canvas__r64(cand_slot, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL)))) {
      slot = cand_slot;
      buf = ui_canvas__r64(cand_slot, static_cast<int64_t>(3LL));
      hit = true;
      break;
    }
    if ((ui_canvas__r64(cand_slot, static_cast<int64_t>(3LL)) == static_cast<int64_t>(0LL))) {
      slot = cand_slot;
      break;
    }
    probe += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1220);
  if (hit) {
    if ((buf == (-static_cast<int64_t>(1LL)))) {
      return static_cast<int64_t>(0LL);
    }
    return slot;
  }
  BEN_TRACE_LINE(1224);
  auto path = ui_canvas__resolve_icon_svg(names_spec, px);
  BEN_TRACE_LINE(1225);
  if (path.empty()) {
    ui_canvas__w64(slot, static_cast<int64_t>(0LL), key);
    ui_canvas__w64(slot, static_cast<int64_t>(1LL), px);
    ui_canvas__w64(slot, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL));
    ui_canvas__w64(slot, static_cast<int64_t>(3LL), (-static_cast<int64_t>(1LL)));
    ui_canvas__w64(slot, static_cast<int64_t>(4LL), (-static_cast<int64_t>(1LL)));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1232);
  auto svg = ui_canvas__load_svg();
  BEN_TRACE_LINE(1233);
  buf = SvgLoader__rasterize_file(svg, path, px);
  BEN_TRACE_LINE(1234);
  if ((buf == static_cast<int64_t>(0LL))) {
    ui_canvas__w64(slot, static_cast<int64_t>(0LL), key);
    ui_canvas__w64(slot, static_cast<int64_t>(1LL), px);
    ui_canvas__w64(slot, static_cast<int64_t>(2LL), static_cast<int64_t>(0LL));
    ui_canvas__w64(slot, static_cast<int64_t>(3LL), (-static_cast<int64_t>(1LL)));
    ui_canvas__w64(slot, static_cast<int64_t>(4LL), (-static_cast<int64_t>(1LL)));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1241);
  auto is_sym = (ben::contains_any(names_spec, ben::String("-symbolic")) || ben::contains_any(path, ben::String("/actions/")));
  BEN_TRACE_LINE(1242);
  auto old_b = ui_canvas__r64(slot, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1243);
  if (((old_b != static_cast<int64_t>(0LL)) && (old_b != (-static_cast<int64_t>(1LL))))) {
    {
      ben::ffi_free(old_b);
    }
  }
  BEN_TRACE_LINE(1246);
  ui_canvas__w64(slot, static_cast<int64_t>(0LL), key);
  BEN_TRACE_LINE(1247);
  ui_canvas__w64(slot, static_cast<int64_t>(1LL), px);
  BEN_TRACE_LINE(1248);
  int64_t sym_v = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1249);
  if (is_sym) {
    sym_v = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1251);
  ui_canvas__w64(slot, static_cast<int64_t>(2LL), sym_v);
  BEN_TRACE_LINE(1252);
  ui_canvas__w64(slot, static_cast<int64_t>(3LL), buf);
  BEN_TRACE_LINE(1253);
  ui_canvas__w64(slot, static_cast<int64_t>(4LL), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(1254);
  return slot;
}

int64_t ui_canvas__img_cache() {
  BEN_TRACE_FN("ui_canvas__img_cache", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1257);
  BEN_TRACE_LINE(1258);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1259);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(8LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc((static_cast<int64_t>(512LL) * static_cast<int64_t>(48LL)));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), (static_cast<int64_t>(512LL) * static_cast<int64_t>(48LL)));
      ben::ffi_global_set(static_cast<int64_t>(8LL), p);
    }
  }
  BEN_TRACE_LINE(1265);
  return p;
}

int64_t ui_canvas__ppm_get_slot(const ben::String& path) {
  BEN_TRACE_FN("ui_canvas__ppm_get_slot", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1267);
  BEN_TRACE_LINE(1268);
  if (path.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1270);
  auto key = ui_canvas__str_hash64(path, static_cast<int64_t>(7919LL));
  BEN_TRACE_LINE(1271);
  auto base_idx = (key % static_cast<int64_t>(512LL));
  BEN_TRACE_LINE(1272);
  if ((base_idx < static_cast<int64_t>(0LL))) {
    base_idx = (-base_idx);
  }
  BEN_TRACE_LINE(1274);
  auto slot = (ui_canvas__img_cache() + (base_idx * static_cast<int64_t>(48LL)));
  BEN_TRACE_LINE(1275);
  int64_t buf = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1276);
  auto hit = false;
  BEN_TRACE_LINE(1277);
  int64_t probe = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1278);
  while ((probe < static_cast<int64_t>(8LL))) {
    auto pi = ((base_idx + probe) % static_cast<int64_t>(512LL));
    auto cand = (ui_canvas__img_cache() + (pi * static_cast<int64_t>(48LL)));
    if (((ui_canvas__r64(cand, static_cast<int64_t>(0LL)) == key) && (ui_canvas__r64(cand, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL)))) {
      slot = cand;
      buf = ui_canvas__r64(cand, static_cast<int64_t>(3LL));
      hit = true;
      break;
    }
    if ((ui_canvas__r64(cand, static_cast<int64_t>(3LL)) == static_cast<int64_t>(0LL))) {
      slot = cand;
      break;
    }
    probe += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1290);
  if (hit) {
    if ((buf == (-static_cast<int64_t>(1LL)))) {
      return static_cast<int64_t>(0LL);
    }
    return slot;
  }
  BEN_TRACE_LINE(1294);
  int64_t cp = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1295);
  int64_t n = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1296);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(h, ben::String("open"));
    auto fn_lseek = ben::ffi_dlsym(h, ben::String("lseek"));
    auto fn_read = ben::ffi_dlsym(h, ben::String("read"));
    auto fn_close = ben::ffi_dlsym(h, ben::String("close"));
    if (((((fn_open != static_cast<int64_t>(0LL)) && (fn_lseek != static_cast<int64_t>(0LL))) && (fn_read != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL)))) {
      auto fd = ben::ffi_call2(fn_open, ben::ffi_cstr(path), static_cast<int64_t>(0LL));
      if ((fd >= static_cast<int64_t>(0LL))) {
        auto fsize = ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
        (void)(ben::ffi_call3(fn_lseek, fd, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
        if (((fsize >= static_cast<int64_t>(12LL)) && (fsize <= static_cast<int64_t>(16777216LL)))) {
          auto rb = ben::ffi_alloc(fsize);
          if ((rb != static_cast<int64_t>(0LL))) {
            int64_t off = static_cast<int64_t>(0LL);
            while ((off < fsize)) {
              auto got = ben::ffi_call3(fn_read, fd, (rb + off), (fsize - off));
              if ((got <= static_cast<int64_t>(0LL))) {
                break;
              }
              off += got;
            }
            cp = rb;
            n = off;
          }
        }
        (void)(ben::ffi_call1(fn_close, fd));
      }
    }
  }
  BEN_TRACE_LINE(1319);
  if (((cp == static_cast<int64_t>(0LL)) || (n < static_cast<int64_t>(12LL)))) {
    if ((cp != static_cast<int64_t>(0LL))) {
      {
        ben::ffi_free(cp);
      }
    }
    ui_canvas__w64(slot, static_cast<int64_t>(0LL), key);
    ui_canvas__w64(slot, static_cast<int64_t>(3LL), (-static_cast<int64_t>(1LL)));
    ui_canvas__w64(slot, static_cast<int64_t>(4LL), (-static_cast<int64_t>(1LL)));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1327);
  auto is_rgb = false;
  BEN_TRACE_LINE(1328);
  auto is_gray = false;
  BEN_TRACE_LINE(1329);
  {
    auto b0 = ben::ffi_read_u8(cp, static_cast<int64_t>(0LL));
    auto b1 = ben::ffi_read_u8(cp, static_cast<int64_t>(1LL));
    is_rgb = ((b0 == static_cast<int64_t>(80LL)) && (b1 == static_cast<int64_t>(54LL)));
    is_gray = ((b0 == static_cast<int64_t>(80LL)) && (b1 == static_cast<int64_t>(53LL)));
  }
  BEN_TRACE_LINE(1334);
  if (((!is_rgb) && (!is_gray))) {
    {
      ben::ffi_free(cp);
    }
    ui_canvas__w64(slot, static_cast<int64_t>(0LL), key);
    ui_canvas__w64(slot, static_cast<int64_t>(3LL), (-static_cast<int64_t>(1LL)));
    ui_canvas__w64(slot, static_cast<int64_t>(4LL), (-static_cast<int64_t>(1LL)));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1341);
  int64_t pos = static_cast<int64_t>(2LL);
  BEN_TRACE_LINE(1342);
  ben::Array<int64_t> nums;
  BEN_TRACE_LINE(1343);
  int64_t out_buf = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1344);
  int64_t iw = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1345);
  int64_t ih = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1346);
  {
    while (((pos < n) && (__ben_field_or_len(nums) < static_cast<int64_t>(3LL)))) {
      auto ch = ben::ffi_read_u8(cp, pos);
      if ((ch == static_cast<int64_t>(35LL))) {
        while (((pos < n) && (ben::ffi_read_u8(cp, pos) != static_cast<int64_t>(10LL)))) {
          pos += static_cast<int64_t>(1LL);
        }
      } else {
        if (((((ch == static_cast<int64_t>(32LL)) || (ch == static_cast<int64_t>(9LL))) || (ch == static_cast<int64_t>(10LL))) || (ch == static_cast<int64_t>(13LL)))) {
          pos += static_cast<int64_t>(1LL);
        } else {
          if (((ch >= static_cast<int64_t>(48LL)) && (ch <= static_cast<int64_t>(57LL)))) {
            int64_t val = static_cast<int64_t>(0LL);
            while ((pos < n)) {
              auto d = ben::ffi_read_u8(cp, pos);
              if (((d >= static_cast<int64_t>(48LL)) && (d <= static_cast<int64_t>(57LL)))) {
                val = ((val * static_cast<int64_t>(10LL)) + (d - static_cast<int64_t>(48LL)));
                pos += static_cast<int64_t>(1LL);
              } else {
                break;
              }
            }
            nums.push_back(val);
          } else {
            pos += static_cast<int64_t>(1LL);
          }
        }
      }
    }
    if ((__ben_field_or_len(nums) >= static_cast<int64_t>(3LL))) {
      pos += static_cast<int64_t>(1LL);
      iw = ben::get_idx<0>(nums);
      ih = ben::get_idx<1>(nums);
      int64_t bpp = static_cast<int64_t>(1LL);
      if (is_rgb) {
        bpp = static_cast<int64_t>(3LL);
      }
      if ((((iw > static_cast<int64_t>(0LL)) && (ih > static_cast<int64_t>(0LL))) && ((pos + ((iw * ih) * bpp)) <= n))) {
        out_buf = ben::ffi_alloc(((iw * ih) * static_cast<int64_t>(4LL)));
        if ((out_buf != static_cast<int64_t>(0LL))) {
          auto total = (iw * ih);
          int64_t pi = static_cast<int64_t>(0LL);
          while ((pi < total)) {
            auto soff = (pos + (pi * bpp));
            auto r = ben::ffi_read_u8(cp, soff);
            auto g = r;
            auto b = r;
            if (is_rgb) {
              g = ben::ffi_read_u8(cp, (soff + static_cast<int64_t>(1LL)));
              b = ben::ffi_read_u8(cp, (soff + static_cast<int64_t>(2LL)));
            }
            ben::ffi_write_i32(out_buf, (pi * static_cast<int64_t>(4LL)), ui_canvas__pack_argb(r, g, b, static_cast<int64_t>(255LL)));
            pi += static_cast<int64_t>(1LL);
          }
        }
      }
    }
    ben::ffi_free(cp);
  }
  BEN_TRACE_LINE(1389);
  if ((out_buf == static_cast<int64_t>(0LL))) {
    ui_canvas__w64(slot, static_cast<int64_t>(0LL), key);
    ui_canvas__w64(slot, static_cast<int64_t>(3LL), (-static_cast<int64_t>(1LL)));
    ui_canvas__w64(slot, static_cast<int64_t>(4LL), (-static_cast<int64_t>(1LL)));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1394);
  auto old_b = ui_canvas__r64(slot, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1395);
  if (((old_b != static_cast<int64_t>(0LL)) && (old_b != (-static_cast<int64_t>(1LL))))) {
    {
      ben::ffi_free(old_b);
    }
  }
  BEN_TRACE_LINE(1398);
  ui_canvas__w64(slot, static_cast<int64_t>(0LL), key);
  BEN_TRACE_LINE(1399);
  ui_canvas__w64(slot, static_cast<int64_t>(1LL), iw);
  BEN_TRACE_LINE(1400);
  ui_canvas__w64(slot, static_cast<int64_t>(2LL), ih);
  BEN_TRACE_LINE(1401);
  ui_canvas__w64(slot, static_cast<int64_t>(3LL), out_buf);
  BEN_TRACE_LINE(1402);
  ui_canvas__w64(slot, static_cast<int64_t>(4LL), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(1403);
  return slot;
}

bool ui_canvas__draw_icon_svg(int64_t id, const ben::String& names_spec, int64_t lx, int64_t ly, int64_t lsize, int64_t tr, int64_t tg, int64_t tb, int64_t ta) {
  BEN_TRACE_FN("ui_canvas__draw_icon_svg", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1405);
  BEN_TRACE_LINE(1406);
  auto c = ui_canvas__canvas_slot(id);
  BEN_TRACE_LINE(1407);
  if ((((c == static_cast<int64_t>(0LL)) || names_spec.empty()) || (lsize <= static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(1409);
  auto sc = ui_canvas__r64(c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(1410);
  auto px = (lsize * sc);
  BEN_TRACE_LINE(1411);
  auto slot = ui_canvas__svg_get_slot(names_spec, px);
  BEN_TRACE_LINE(1412);
  if ((slot == static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(1414);
  auto buf = ui_canvas__r64(slot, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(1415);
  auto is_sym = (ui_canvas__r64(slot, static_cast<int64_t>(2LL)) != static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(1416);
  auto dx0 = (lx * sc);
  BEN_TRACE_LINE(1417);
  auto dy0 = (ly * sc);
  BEN_TRACE_LINE(1418);
  auto ua = ta;
  BEN_TRACE_LINE(1419);
  if (((ua <= static_cast<int64_t>(0LL)) || (ua > static_cast<int64_t>(255LL)))) {
    ua = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(1421);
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
            auto sr = tr;
            auto sg = tg;
            auto sb = tb;
            if ((!is_sym)) {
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
            ui_canvas__blend_pixel(c, (dx0 + x), (dy0 + y), sr, sg, sb, eff_a);
          }
        }
        x += static_cast<int64_t>(1LL);
      }
      y += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(1451);
  return true;
}

int64_t ui_canvas__kde_color_rgb(const ben::String& section, const ben::String& key, int64_t fallback_packed) {
  BEN_TRACE_FN("ui_canvas__kde_color_rgb", "/home/ben/src/benos/benlang/stdlib/ui_canvas.ben", 1454);
  BEN_TRACE_LINE(1455);
  auto home = ben::or_else(ben::env_get(ben::String("HOME")), ben::String(""));
  BEN_TRACE_LINE(1456);
  if (home.empty()) {
    return fallback_packed;
  }
  BEN_TRACE_LINE(1458);
  auto raw = ben::or_else(fs__read_text((ben::to_str(home) + ben::String("/.config/kdeglobals"))), ben::String(""));
  BEN_TRACE_LINE(1459);
  if (raw.empty()) {
    return fallback_packed;
  }
  BEN_TRACE_LINE(1461);
  auto hdr = (ben::String("[") + ben::to_str(section) + ben::String("]"));
  BEN_TRACE_LINE(1462);
  auto prefix = (ben::to_str(key) + ben::String("="));
  BEN_TRACE_LINE(1463);
  auto in_sec = false;
  BEN_TRACE_LINE(1464);
  { auto __ben_iter = ben::RsValue::field_or_lines(raw);
  for (const auto& ln : __ben_iter) {
    auto t = ln.trim();
    if ((t.empty() || ben::str_starts_with(t, ben::String("#")))) {
      continue;
    }
    if (ben::str_starts_with(t, ben::String("["))) {
      in_sec = (t == hdr);
      continue;
    }
    if ((in_sec && ben::str_starts_with(t, prefix))) {
      auto val = ben::ben_slice(t, __ben_field_or_len(prefix), static_cast<int64_t>(t.size())).trim();
      auto parts = ben::str_split(val, ben::String(","));
      if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
        auto r = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts).trim())), (-static_cast<int64_t>(1LL)));
        auto g = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(parts).trim())), (-static_cast<int64_t>(1LL)));
        auto b = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<2>(parts).trim())), (-static_cast<int64_t>(1LL)));
        if (((((((r >= static_cast<int64_t>(0LL)) && (r <= static_cast<int64_t>(255LL))) && (g >= static_cast<int64_t>(0LL))) && (g <= static_cast<int64_t>(255LL))) && (b >= static_cast<int64_t>(0LL))) && (b <= static_cast<int64_t>(255LL)))) {
          return (((r * static_cast<int64_t>(65536LL)) + (g * static_cast<int64_t>(256LL))) + b);
        }
      }
      break;
    }
  } }
  BEN_TRACE_LINE(1481);
  return fallback_packed;
}

