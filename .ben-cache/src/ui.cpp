#include "ben_common.hpp"

int64_t ui__ui_canvas_new(int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__ui_canvas_new", "/home/ben/src/benos/benlang/stdlib/ui.ben", 11);
  BEN_TRACE_LINE(12);
  return ui_canvas__canvas_new(w, h);
}

void ui__ui_canvas_resize(int64_t id, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__ui_canvas_resize", "/home/ben/src/benos/benlang/stdlib/ui.ben", 14);
  BEN_TRACE_LINE(15);
  ui_canvas__canvas_resize(id, w, h, static_cast<int64_t>(0LL));
}

void ui__ui_clip_push(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__ui_clip_push", "/home/ben/src/benos/benlang/stdlib/ui.ben", 17);
  BEN_TRACE_LINE(18);
  ui_canvas__canvas_clip_push(id, x, y, w, h);
}

void ui__ui_clip_pop(int64_t id) {
  BEN_TRACE_FN("ui__ui_clip_pop", "/home/ben/src/benos/benlang/stdlib/ui.ben", 20);
  BEN_TRACE_LINE(21);
  ui_canvas__canvas_clip_pop(id);
}

void ui__ui_clip_reset(int64_t id) {
  BEN_TRACE_FN("ui__ui_clip_reset", "/home/ben/src/benos/benlang/stdlib/ui.ben", 23);
  BEN_TRACE_LINE(24);
  ui_canvas__canvas_clip_reset(id);
}

void ui__ui_clip_set(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__ui_clip_set", "/home/ben/src/benos/benlang/stdlib/ui.ben", 26);
  BEN_TRACE_LINE(27);
  ui_canvas__canvas_clip_set(id, x, y, w, h);
}

void ui__ui_clip_clear(int64_t id) {
  BEN_TRACE_FN("ui__ui_clip_clear", "/home/ben/src/benos/benlang/stdlib/ui.ben", 29);
  BEN_TRACE_LINE(30);
  ui_canvas__canvas_clear_clip(id);
}

void ui__ui_fill_shadow(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t spread, int64_t max_a) {
  BEN_TRACE_FN("ui__ui_fill_shadow", "/home/ben/src/benos/benlang/stdlib/ui.ben", 32);
  BEN_TRACE_LINE(33);
  vulkan__batch_fill_shadow(id, x, y, w, h, rad, spread, max_a);
}

void ui__ui_fill_glass(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t r, int64_t g, int64_t b, int64_t a, bool dark) {
  BEN_TRACE_FN("ui__ui_fill_glass", "/home/ben/src/benos/benlang/stdlib/ui.ben", 35);
  BEN_TRACE_LINE(36);
  vulkan__batch_fill_glass(id, x, y, w, h, rad, r, g, b, a, dark);
}

void ui__ui_fill_rect(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__ui_fill_rect", "/home/ben/src/benos/benlang/stdlib/ui.ben", 38);
  BEN_TRACE_LINE(39);
  vulkan__batch_fill_rect(id, x, y, w, h, rad, r, g, b, a);
}

void ui__ui_stroke_rect(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__ui_stroke_rect", "/home/ben/src/benos/benlang/stdlib/ui.ben", 41);
  BEN_TRACE_LINE(42);
  vulkan__batch_stroke_rect(id, x, y, w, h, rad, r, g, b, a);
}

void ui__ui_stroke_rect_w(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h, int64_t rad, int64_t bw, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__ui_stroke_rect_w", "/home/ben/src/benos/benlang/stdlib/ui.ben", 44);
  BEN_TRACE_LINE(45);
  vulkan__batch_stroke_rect_w(id, x, y, w, h, rad, bw, r, g, b, a);
}

void ui__ui_draw_line(int64_t id, int64_t x0, int64_t y0, int64_t x1, int64_t y1, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__ui_draw_line", "/home/ben/src/benos/benlang/stdlib/ui.ben", 47);
  BEN_TRACE_LINE(48);
  vulkan__batch_draw_line(id, x0, y0, x1, y1, r, g, b, a);
}

void ui__ui_draw_image(int64_t id, const ben::String& path, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__ui_draw_image", "/home/ben/src/benos/benlang/stdlib/ui.ben", 50);
  BEN_TRACE_LINE(51);
  vulkan__batch_draw_image(id, path, x, y, w, h);
}

bool ui__ui_draw_icon(int64_t id, const ben::String& name, int64_t x, int64_t y, int64_t sz, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__ui_draw_icon", "/home/ben/src/benos/benlang/stdlib/ui.ben", 53);
  BEN_TRACE_LINE(54);
  return vulkan__batch_draw_icon(id, name, x, y, sz, r, g, b, a);
}

void ui__ui_draw_text(int64_t id, int64_t x, int64_t y, const ben::String& text, int64_t px, bool bold, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__ui_draw_text", "/home/ben/src/benos/benlang/stdlib/ui.ben", 56);
  BEN_TRACE_LINE(57);
  vulkan__batch_draw_text(id, x, y, text, px, bold, r, g, b, a, false);
}

void ui__ui_draw_text_mono(int64_t id, int64_t x, int64_t y, const ben::String& text, int64_t px, bool bold, int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__ui_draw_text_mono", "/home/ben/src/benos/benlang/stdlib/ui.ben", 59);
  BEN_TRACE_LINE(60);
  vulkan__batch_draw_text(id, x, y, text, px, bold, r, g, b, a, true);
}

int64_t ui__ui_measure_text(const ben::String& text, int64_t px) {
  BEN_TRACE_FN("ui__ui_measure_text", "/home/ben/src/benos/benlang/stdlib/ui.ben", 62);
  BEN_TRACE_LINE(63);
  return ui_canvas__measure_text_px(text, px, false, false);
}

int64_t ui__ui_measure_text_bold(const ben::String& text, int64_t px) {
  BEN_TRACE_FN("ui__ui_measure_text_bold", "/home/ben/src/benos/benlang/stdlib/ui.ben", 65);
  BEN_TRACE_LINE(66);
  return ui_canvas__measure_text_px(text, px, true, false);
}

int64_t ui__ui_measure_text_mono(const ben::String& text, int64_t px) {
  BEN_TRACE_FN("ui__ui_measure_text_mono", "/home/ben/src/benos/benlang/stdlib/ui.ben", 68);
  BEN_TRACE_LINE(69);
  return ui_canvas__measure_text_px(text, px, false, true);
}

int64_t ui__ui_measure_text_mono_bold(const ben::String& text, int64_t px) {
  BEN_TRACE_FN("ui__ui_measure_text_mono_bold", "/home/ben/src/benos/benlang/stdlib/ui.ben", 71);
  BEN_TRACE_LINE(72);
  return ui_canvas__measure_text_px(text, px, true, true);
}

int64_t ui__ui_measure_text_scaled(const ben::String& text, int64_t px, int64_t sc, bool bold, bool mono) {
  BEN_TRACE_FN("ui__ui_measure_text_scaled", "/home/ben/src/benos/benlang/stdlib/ui.ben", 74);
  BEN_TRACE_LINE(75);
  return ui_canvas__measure_text_px_scaled(text, px, sc, bold, mono);
}

int64_t ui__ui_kde_color_rgb(const ben::String& section, const ben::String& key, int64_t fallback_packed) {
  BEN_TRACE_FN("ui__ui_kde_color_rgb", "/home/ben/src/benos/benlang/stdlib/ui.ben", 77);
  BEN_TRACE_LINE(78);
  return ui_canvas__kde_color_rgb(section, key, fallback_packed);
}

ben::String ui__ui_gpu_name() {
  BEN_TRACE_FN("ui__ui_gpu_name", "/home/ben/src/benos/benlang/stdlib/ui.ben", 80);
  BEN_TRACE_LINE(81);
  return vulkan__gpu_device_name();
}

bool ui__ui_save_ppm(int64_t id, const ben::String& path) {
  BEN_TRACE_FN("ui__ui_save_ppm", "/home/ben/src/benos/benlang/stdlib/ui.ben", 83);
  BEN_TRACE_LINE(84);
  vulkan__batch_flush(id);
  BEN_TRACE_LINE(85);
  return ui_canvas__save_ppm(id, path);
}

bool ui__ui_present_window(int64_t id, const ben::String& title) {
  BEN_TRACE_FN("ui__ui_present_window", "/home/ben/src/benos/benlang/stdlib/ui.ben", 87);
  BEN_TRACE_LINE(88);
  auto shot = ui__ui_shot_path();
  BEN_TRACE_LINE(89);
  if ((!shot.empty())) {
    return ui__ui_save_ppm(id, shot);
  }
  BEN_TRACE_LINE(91);
  return true;
}

ben::String ui__ui_shot_path() {
  BEN_TRACE_FN("ui__ui_shot_path", "/home/ben/src/benos/benlang/stdlib/ui.ben", 93);
  BEN_TRACE_LINE(94);
  auto s1 = ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String(""));
  BEN_TRACE_LINE(95);
  if ((!s1.empty())) {
    return s1;
  }
  BEN_TRACE_LINE(97);
  return ben::or_else(ben::env_get(ben::String("SHEAF_SCREENSHOT")), ben::String(""));
}

bool ui__ui_window_open(const ben::String& title) {
  BEN_TRACE_FN("ui__ui_window_open", "/home/ben/src/benos/benlang/stdlib/ui.ben", 99);
  BEN_TRACE_LINE(100);
  if ((!ui__ui_shot_path().empty())) {
    return true;
  }
  BEN_TRACE_LINE(102);
  return wayland__window_open(title);
}

bool ui__ui_window_open_app(const ben::String& title, const ben::String& app_id, bool frameless) {
  BEN_TRACE_FN("ui__ui_window_open_app", "/home/ben/src/benos/benlang/stdlib/ui.ben", 104);
  BEN_TRACE_LINE(105);
  if ((!ui__ui_shot_path().empty())) {
    return true;
  }
  BEN_TRACE_LINE(107);
  return wayland__window_open_app(title, app_id, frameless);
}

void ui__ui_window_minimize() {
  BEN_TRACE_FN("ui__ui_window_minimize", "/home/ben/src/benos/benlang/stdlib/ui.ben", 109);
  BEN_TRACE_LINE(110);
  wayland__window_minimize();
}

void ui__ui_window_toggle_maximize() {
  BEN_TRACE_FN("ui__ui_window_toggle_maximize", "/home/ben/src/benos/benlang/stdlib/ui.ben", 112);
  BEN_TRACE_LINE(113);
  wayland__window_toggle_maximize();
}

void ui__ui_window_start_move() {
  BEN_TRACE_FN("ui__ui_window_start_move", "/home/ben/src/benos/benlang/stdlib/ui.ben", 115);
  BEN_TRACE_LINE(116);
  wayland__window_start_move();
}

void ui__ui_window_attach_global_menu(const ben::String& service, const ben::String& path) {
  BEN_TRACE_FN("ui__ui_window_attach_global_menu", "/home/ben/src/benos/benlang/stdlib/ui.ben", 118);
  BEN_TRACE_LINE(119);
  if ((!ui__ui_shot_path().empty())) {
    return;
  }
  BEN_TRACE_LINE(121);
  wayland__window_attach_global_menu(service, path);
}

bool ui__ui_window_present(int64_t canvas_id) {
  BEN_TRACE_FN("ui__ui_window_present", "/home/ben/src/benos/benlang/stdlib/ui.ben", 123);
  BEN_TRACE_LINE(124);
  auto shot = ui__ui_shot_path();
  BEN_TRACE_LINE(125);
  if ((!shot.empty())) {
    return ui__ui_save_ppm(canvas_id, shot);
  }
  BEN_TRACE_LINE(127);
  auto pw = ui_canvas__canvas_pixel_w(canvas_id);
  BEN_TRACE_LINE(128);
  auto ph = ui_canvas__canvas_pixel_h(canvas_id);
  BEN_TRACE_LINE(129);
  auto sc = ui_canvas__canvas_scale(canvas_id);
  BEN_TRACE_LINE(130);
  if (wayland__has_dmabuf()) {
    auto dslot = vulkan__batch_flush_dmabuf(canvas_id);
    if ((dslot >= static_cast<int64_t>(0LL))) {
      if (wayland__present_dmabuf(dslot, pw, ph, sc, vulkan__dmabuf_fd0(), vulkan__dmabuf_fd1(), vulkan__dmabuf_stride())) {
        return true;
      }
    }
  }
  BEN_TRACE_LINE(135);
  auto bb = wayland__acquire_backbuffer(pw, ph);
  BEN_TRACE_LINE(136);
  if (((bb != static_cast<int64_t>(0LL)) && vulkan__batch_flush_to(canvas_id, bb))) {
    return wayland__commit_backbuffer(pw, ph, sc);
  }
  BEN_TRACE_LINE(138);
  vulkan__batch_flush(canvas_id);
  BEN_TRACE_LINE(139);
  auto px = ui_canvas__canvas_pixels_ptr(canvas_id);
  BEN_TRACE_LINE(140);
  if ((px == static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(142);
  return wayland__present_pixels(px, pw, ph, sc);
}

int64_t ui__ui_scroll_state() {
  BEN_TRACE_FN("ui__ui_scroll_state", "/home/ben/src/benos/benlang/stdlib/ui.ben", 147);
  BEN_TRACE_LINE(148);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(149);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(7LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc(static_cast<int64_t>(48LL));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), static_cast<int64_t>(48LL));
      ben::ffi_global_set(static_cast<int64_t>(7LL), p);
    }
  }
  BEN_TRACE_LINE(155);
  return p;
}

void ui__ui_set_scrollbar_dragging(bool v) {
  BEN_TRACE_FN("ui__ui_set_scrollbar_dragging", "/home/ben/src/benos/benlang/stdlib/ui.ben", 157);
  BEN_TRACE_LINE(158);
  auto ss = ui__ui_scroll_state();
  BEN_TRACE_LINE(159);
  int64_t iv = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(160);
  if (v) {
    iv = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(162);
  {
    ben::ffi_write_i64(ss, static_cast<int64_t>(40LL), iv);
  }
}

bool ui__ui_scrollbar_is_dragging() {
  BEN_TRACE_FN("ui__ui_scrollbar_is_dragging", "/home/ben/src/benos/benlang/stdlib/ui.ben", 165);
  BEN_TRACE_LINE(166);
  auto ss = ui__ui_scroll_state();
  BEN_TRACE_LINE(167);
  int64_t iv = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(168);
  {
    iv = ben::ffi_read_i64(ss, static_cast<int64_t>(40LL));
  }
  BEN_TRACE_LINE(170);
  return (iv != static_cast<int64_t>(0LL));
}

void ui__ui_caret_reset() {
  BEN_TRACE_FN("ui__ui_caret_reset", "/home/ben/src/benos/benlang/stdlib/ui.ben", 172);
  BEN_TRACE_LINE(173);
  auto ss = ui__ui_scroll_state();
  BEN_TRACE_LINE(174);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(175);
  {
    ben::ffi_write_i64(ss, static_cast<int64_t>(32LL), now);
  }
}

bool ui__ui_caret_visible() {
  BEN_TRACE_FN("ui__ui_caret_visible", "/home/ben/src/benos/benlang/stdlib/ui.ben", 178);
  BEN_TRACE_LINE(179);
  if ((!ui__ui_shot_path().empty())) {
    return true;
  }
  BEN_TRACE_LINE(181);
  auto ss = ui__ui_scroll_state();
  BEN_TRACE_LINE(182);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(183);
  int64_t reset_ms = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(184);
  {
    reset_ms = ben::ffi_read_i64(ss, static_cast<int64_t>(32LL));
  }
  BEN_TRACE_LINE(186);
  auto elapsed = (now - reset_ms);
  BEN_TRACE_LINE(187);
  if ((elapsed < static_cast<int64_t>(0LL))) {
    return true;
  }
  BEN_TRACE_LINE(189);
  return (((elapsed / static_cast<int64_t>(530LL)) % static_cast<int64_t>(2LL)) == static_cast<int64_t>(0LL));
}

void ui__ui_scroll_step_tick(int64_t ss, int64_t add_raw) {
  BEN_TRACE_FN("ui__ui_scroll_step_tick", "/home/ben/src/benos/benlang/stdlib/ui.ben", 191);
  BEN_TRACE_LINE(192);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(193);
  {
    auto vel = ben::ffi_read_i64(ss, static_cast<int64_t>(0LL));
    auto last_ms = ben::ffi_read_i64(ss, static_cast<int64_t>(16LL));
    auto frac = ben::ffi_read_i64(ss, static_cast<int64_t>(24LL));
    auto dt = (((last_ms > static_cast<int64_t>(0LL)) && (vel != static_cast<int64_t>(0LL))) ? ((now - last_ms)) : (static_cast<int64_t>(6LL)));
    if ((dt < static_cast<int64_t>(1LL))) {
      dt = static_cast<int64_t>(1LL);
    }
    if ((dt > static_cast<int64_t>(32LL))) {
      dt = static_cast<int64_t>(6LL);
    }
    if ((add_raw != static_cast<int64_t>(0LL))) {
      if ((((vel > static_cast<int64_t>(0LL)) && (add_raw < static_cast<int64_t>(0LL))) || ((vel < static_cast<int64_t>(0LL)) && (add_raw > static_cast<int64_t>(0LL))))) {
        vel = static_cast<int64_t>(0LL);
        frac = static_cast<int64_t>(0LL);
      }
      vel = (vel + (add_raw * static_cast<int64_t>(36LL)));
      if ((vel > static_cast<int64_t>(8000LL))) {
        vel = static_cast<int64_t>(8000LL);
      }
      if ((vel < (-static_cast<int64_t>(8000LL)))) {
        vel = (-static_cast<int64_t>(8000LL));
      }
      if ((dt < static_cast<int64_t>(4LL))) {
        dt = static_cast<int64_t>(4LL);
      }
    }
    auto total_mpx = (frac + (vel * dt));
    auto step = (total_mpx / static_cast<int64_t>(1000LL));
    frac = (total_mpx - (step * static_cast<int64_t>(1000LL)));
    if ((((step == static_cast<int64_t>(0LL)) && (vel != static_cast<int64_t>(0LL))) && (add_raw != static_cast<int64_t>(0LL)))) {
      if ((vel > static_cast<int64_t>(0LL))) {
        step = static_cast<int64_t>(1LL);
      } else {
        step = (-static_cast<int64_t>(1LL));
      }
    }
    auto d_rem = dt;
    while ((d_rem > static_cast<int64_t>(0LL))) {
      vel = ((vel * static_cast<int64_t>(995LL)) / static_cast<int64_t>(1000LL));
      d_rem -= static_cast<int64_t>(1LL);
    }
    if (((vel > (-static_cast<int64_t>(20LL))) && (vel < static_cast<int64_t>(20LL)))) {
      vel = static_cast<int64_t>(0LL);
      frac = static_cast<int64_t>(0LL);
    }
    ben::ffi_write_i64(ss, static_cast<int64_t>(0LL), vel);
    ben::ffi_write_i64(ss, static_cast<int64_t>(8LL), step);
    ben::ffi_write_i64(ss, static_cast<int64_t>(16LL), now);
    ben::ffi_write_i64(ss, static_cast<int64_t>(24LL), frac);
  }
}

int64_t ui__ui_window_wait_event() {
  BEN_TRACE_FN("ui__ui_window_wait_event", "/home/ben/src/benos/benlang/stdlib/ui.ben", 237);
  BEN_TRACE_LINE(238);
  if ((!ui__ui_shot_path().empty())) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(240);
  auto ss = ui__ui_scroll_state();
  BEN_TRACE_LINE(241);
  int64_t vel = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(242);
  int64_t last_ms = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(243);
  {
    vel = ben::ffi_read_i64(ss, static_cast<int64_t>(0LL));
    last_ms = ben::ffi_read_i64(ss, static_cast<int64_t>(16LL));
  }
  BEN_TRACE_LINE(246);
  if ((vel != static_cast<int64_t>(0LL))) {
    int64_t wait_ms = static_cast<int64_t>(12LL);
    if ((!wayland__frame_pending())) {
      auto now = ben::os_monotonic_ms(ben::Unit{});
      wait_ms = (static_cast<int64_t>(3LL) - (now - last_ms));
      if ((wait_ms < static_cast<int64_t>(0LL))) {
        wait_ms = static_cast<int64_t>(0LL);
      }
      if ((wait_ms > static_cast<int64_t>(3LL))) {
        wait_ms = static_cast<int64_t>(3LL);
      }
    }
    auto ev = wayland__window_wait_event_timeout(wait_ms);
    if (((ev == static_cast<int64_t>(8LL)) || (ev == static_cast<int64_t>(0LL)))) {
      ui__ui_scroll_step_tick(ss, wayland__scroll_dy());
      return static_cast<int64_t>(3LL);
    }
    if ((ev == static_cast<int64_t>(5LL))) {
      if ((!wayland__frame_pending())) {
        ui__ui_scroll_step_tick(ss, static_cast<int64_t>(0LL));
        return static_cast<int64_t>(3LL);
      }
      return static_cast<int64_t>(5LL);
    }
    if ((ev == static_cast<int64_t>(3LL))) {
      ui__ui_scroll_step_tick(ss, wayland__scroll_dy());
      return static_cast<int64_t>(3LL);
    }
    if (((((ev == static_cast<int64_t>(1LL)) || (ev == static_cast<int64_t>(2LL))) || (ev == static_cast<int64_t>(4LL))) || (ev == static_cast<int64_t>(6LL)))) {
      {
        ben::ffi_write_i64(ss, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
        ben::ffi_write_i64(ss, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL));
        ben::ffi_write_i64(ss, static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
      }
    }
    return ev;
  }
  BEN_TRACE_LINE(275);
  if ((last_ms > static_cast<int64_t>(0LL))) {
    auto now_idle = ben::os_monotonic_ms(ben::Unit{});
    auto age = (now_idle - last_ms);
    if ((age < static_cast<int64_t>(1300LL))) {
      int64_t wait_fade = static_cast<int64_t>(12LL);
      if ((age < static_cast<int64_t>(850LL))) {
        wait_fade = (static_cast<int64_t>(850LL) - age);
      }
      auto ev_f = wayland__window_wait_event_timeout(wait_fade);
      if (((ev_f == static_cast<int64_t>(0LL)) || (ev_f == static_cast<int64_t>(8LL)))) {
        {
          ben::ffi_write_i64(ss, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL));
        }
        if (((ben::os_monotonic_ms(ben::Unit{}) - last_ms) >= static_cast<int64_t>(1300LL))) {
          {
            ben::ffi_write_i64(ss, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
          }
        }
        return static_cast<int64_t>(3LL);
      }
      if ((ev_f == static_cast<int64_t>(3LL))) {
        ui__ui_scroll_step_tick(ss, wayland__scroll_dy());
        return static_cast<int64_t>(3LL);
      }
      return ev_f;
    } else {
      {
        ben::ffi_write_i64(ss, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
      }
    }
  }
  BEN_TRACE_LINE(298);
  auto sched_ms = ui_anim__next_repaint_timeout_ms();
  BEN_TRACE_LINE(299);
  if ((sched_ms == static_cast<int64_t>(0LL))) {
    int64_t wait_anim = static_cast<int64_t>(12LL);
    if ((!wayland__frame_pending())) {
      wait_anim = static_cast<int64_t>(2LL);
    }
    auto ev_a = wayland__window_wait_event_timeout(wait_anim);
    if ((ev_a == static_cast<int64_t>(3LL))) {
      ui__ui_scroll_step_tick(ss, wayland__scroll_dy());
      return static_cast<int64_t>(3LL);
    }
    if ((ev_a == static_cast<int64_t>(8LL))) {
      return static_cast<int64_t>(0LL);
    }
    return ev_a;
  }
  BEN_TRACE_LINE(310);
  if ((sched_ms > static_cast<int64_t>(0LL))) {
    auto ev_t = wayland__window_wait_event_timeout(sched_ms);
    if ((ev_t == static_cast<int64_t>(3LL))) {
      ui__ui_scroll_step_tick(ss, wayland__scroll_dy());
      return static_cast<int64_t>(3LL);
    }
    if ((ev_t == static_cast<int64_t>(8LL))) {
      return static_cast<int64_t>(0LL);
    }
    return ev_t;
  }
  BEN_TRACE_LINE(318);
  auto ev = wayland__window_wait_event();
  BEN_TRACE_LINE(319);
  if ((ev == static_cast<int64_t>(3LL))) {
    ui__ui_scroll_step_tick(ss, wayland__scroll_dy());
    return static_cast<int64_t>(3LL);
  }
  BEN_TRACE_LINE(322);
  if ((ev == static_cast<int64_t>(8LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(324);
  return ev;
}

int64_t ui__ui_window_wait_event_timeout(int64_t timeout_ms) {
  BEN_TRACE_FN("ui__ui_window_wait_event_timeout", "/home/ben/src/benos/benlang/stdlib/ui.ben", 326);
  BEN_TRACE_LINE(327);
  if ((!ui__ui_shot_path().empty())) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(329);
  auto ss = ui__ui_scroll_state();
  BEN_TRACE_LINE(330);
  int64_t vel = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(331);
  int64_t last_ms = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(332);
  {
    vel = ben::ffi_read_i64(ss, static_cast<int64_t>(0LL));
    last_ms = ben::ffi_read_i64(ss, static_cast<int64_t>(16LL));
  }
  BEN_TRACE_LINE(335);
  auto tms = timeout_ms;
  BEN_TRACE_LINE(336);
  if ((vel != static_cast<int64_t>(0LL))) {
    auto now = ben::os_monotonic_ms(ben::Unit{});
    int64_t wait_ms = (static_cast<int64_t>(4LL) - (now - last_ms));
    if ((wait_ms < static_cast<int64_t>(0LL))) {
      wait_ms = static_cast<int64_t>(0LL);
    }
    if (((tms < static_cast<int64_t>(0LL)) || (tms > wait_ms))) {
      tms = wait_ms;
    }
  }
  BEN_TRACE_LINE(343);
  auto ev = wayland__window_wait_event_timeout(tms);
  BEN_TRACE_LINE(344);
  if ((((ev == static_cast<int64_t>(0LL)) || (ev == static_cast<int64_t>(5LL))) && (vel != static_cast<int64_t>(0LL)))) {
    ui__ui_scroll_step_tick(ss, static_cast<int64_t>(0LL));
    return static_cast<int64_t>(3LL);
  }
  BEN_TRACE_LINE(347);
  if ((ev == static_cast<int64_t>(3LL))) {
    ui__ui_scroll_step_tick(ss, wayland__scroll_dy());
    return static_cast<int64_t>(3LL);
  }
  BEN_TRACE_LINE(350);
  if (((((ev == static_cast<int64_t>(1LL)) || (ev == static_cast<int64_t>(2LL))) || (ev == static_cast<int64_t>(4LL))) || (ev == static_cast<int64_t>(6LL)))) {
    {
      ben::ffi_write_i64(ss, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      ben::ffi_write_i64(ss, static_cast<int64_t>(8LL), static_cast<int64_t>(0LL));
      ben::ffi_write_i64(ss, static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(355);
  return ev;
}

int64_t ui__ui_mouse_x() {
  BEN_TRACE_FN("ui__ui_mouse_x", "/home/ben/src/benos/benlang/stdlib/ui.ben", 357);
  BEN_TRACE_LINE(358);
  return wayland__mouse_x();
}

int64_t ui__ui_mouse_y() {
  BEN_TRACE_FN("ui__ui_mouse_y", "/home/ben/src/benos/benlang/stdlib/ui.ben", 360);
  BEN_TRACE_LINE(361);
  return wayland__mouse_y();
}

bool ui__ui_mouse_down() {
  BEN_TRACE_FN("ui__ui_mouse_down", "/home/ben/src/benos/benlang/stdlib/ui.ben", 363);
  BEN_TRACE_LINE(364);
  return wayland__mouse_down();
}

int64_t ui__ui_window_width() {
  BEN_TRACE_FN("ui__ui_window_width", "/home/ben/src/benos/benlang/stdlib/ui.ben", 366);
  BEN_TRACE_LINE(367);
  return wayland__window_width();
}

int64_t ui__ui_window_height() {
  BEN_TRACE_FN("ui__ui_window_height", "/home/ben/src/benos/benlang/stdlib/ui.ben", 369);
  BEN_TRACE_LINE(370);
  return wayland__window_height();
}

int64_t ui__ui_window_scale() {
  BEN_TRACE_FN("ui__ui_window_scale", "/home/ben/src/benos/benlang/stdlib/ui.ben", 372);
  BEN_TRACE_LINE(373);
  return wayland__window_scale();
}

int64_t ui__ui_scroll_dy() {
  BEN_TRACE_FN("ui__ui_scroll_dy", "/home/ben/src/benos/benlang/stdlib/ui.ben", 375);
  BEN_TRACE_LINE(376);
  auto ss = ui__ui_scroll_state();
  BEN_TRACE_LINE(377);
  int64_t step = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(378);
  {
    step = ben::ffi_read_i64(ss, static_cast<int64_t>(8LL));
  }
  BEN_TRACE_LINE(380);
  return step;
}

int64_t ui__ui_key_code() {
  BEN_TRACE_FN("ui__ui_key_code", "/home/ben/src/benos/benlang/stdlib/ui.ben", 382);
  BEN_TRACE_LINE(383);
  return wayland__key_code();
}

ben::String ui__ui_key_char() {
  BEN_TRACE_FN("ui__ui_key_char", "/home/ben/src/benos/benlang/stdlib/ui.ben", 385);
  BEN_TRACE_LINE(386);
  return wayland__key_char();
}

void ui__ui_wake_ui() {
  BEN_TRACE_FN("ui__ui_wake_ui", "/home/ben/src/benos/benlang/stdlib/ui.ben", 388);
  BEN_TRACE_LINE(389);
  wayland__wake_ui();
}

Color ui__color_from_packed(int64_t p) {
  BEN_TRACE_FN("ui__color_from_packed", "/home/ben/src/benos/benlang/stdlib/ui.ben", 414);
  BEN_TRACE_LINE(415);
  auto r = ((p / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(256LL));
  BEN_TRACE_LINE(416);
  auto g = ((p / static_cast<int64_t>(256LL)) % static_cast<int64_t>(256LL));
  BEN_TRACE_LINE(417);
  auto b = (p % static_cast<int64_t>(256LL));
  BEN_TRACE_LINE(418);
  return Color{ben::move(r), ben::move(g), ben::move(b), static_cast<int64_t>(255LL)};
}

Theme ui__breeze_theme() {
  BEN_TRACE_FN("ui__breeze_theme", "/home/ben/src/benos/benlang/stdlib/ui.ben", 421);
  BEN_TRACE_LINE(422);
  auto bg = ui__color_from_packed(ui__ui_kde_color_rgb(ben::String("Colors:Window"), ben::String("BackgroundNormal"), static_cast<int64_t>(2303529LL)));
  BEN_TRACE_LINE(423);
  auto surface = ui__color_from_packed(ui__ui_kde_color_rgb(ben::String("Colors:View"), ben::String("BackgroundNormal"), static_cast<int64_t>(1777184LL)));
  BEN_TRACE_LINE(424);
  auto panel = ui__color_from_packed(ui__ui_kde_color_rgb(ben::String("Colors:Button"), ben::String("BackgroundNormal"), static_cast<int64_t>(3225147LL)));
  BEN_TRACE_LINE(425);
  auto accent = ui__color_from_packed(ui__ui_kde_color_rgb(ben::String("Colors:Selection"), ben::String("BackgroundNormal"), static_cast<int64_t>(4042473LL)));
  BEN_TRACE_LINE(426);
  auto text = ui__color_from_packed(ui__ui_kde_color_rgb(ben::String("Colors:Window"), ben::String("ForegroundNormal"), static_cast<int64_t>(15724785LL)));
  BEN_TRACE_LINE(427);
  auto muted = ui__color_from_packed(ui__ui_kde_color_rgb(ben::String("Colors:Window"), ben::String("ForegroundInactive"), static_cast<int64_t>(10594737LL)));
  BEN_TRACE_LINE(428);
  auto border = ui__color_from_packed(ui__ui_kde_color_rgb(ben::String("Colors:Header"), ben::String("BackgroundNormal"), static_cast<int64_t>(5067351LL)));
  BEN_TRACE_LINE(429);
  return Theme{ben::String("breeze"), ben::move(bg), ben::move(surface), ben::move(panel), ben::move(accent), ben::move(text), ben::move(muted), ben::move(border), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(36LL), static_cast<int64_t>(26LL), static_cast<int64_t>(6LL)};
}

Theme ui__hearth_dark() {
  BEN_TRACE_FN("ui__hearth_dark", "/home/ben/src/benos/benlang/stdlib/ui.ben", 444);
  BEN_TRACE_LINE(445);
  return Theme{ben::String("hearth-dark"), Color{static_cast<int64_t>(32LL), static_cast<int64_t>(35LL), static_cast<int64_t>(38LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(41LL), static_cast<int64_t>(44LL), static_cast<int64_t>(48LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(49LL), static_cast<int64_t>(54LL), static_cast<int64_t>(59LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(252LL), static_cast<int64_t>(252LL), static_cast<int64_t>(252LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(161LL), static_cast<int64_t>(169LL), static_cast<int64_t>(177LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(63LL), static_cast<int64_t>(68LL), static_cast<int64_t>(74LL), static_cast<int64_t>(255LL)}, static_cast<int64_t>(6LL), static_cast<int64_t>(14LL), static_cast<int64_t>(44LL), static_cast<int64_t>(27LL), static_cast<int64_t>(6LL)};
}

Theme ui__hearth_light() {
  BEN_TRACE_FN("ui__hearth_light", "/home/ben/src/benos/benlang/stdlib/ui.ben", 447);
  BEN_TRACE_LINE(448);
  return Theme{ben::String("hearth-light"), Color{static_cast<int64_t>(239LL), static_cast<int64_t>(240LL), static_cast<int64_t>(241LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(252LL), static_cast<int64_t>(252LL), static_cast<int64_t>(252LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(122LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(35LL), static_cast<int64_t>(38LL), static_cast<int64_t>(41LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(110LL), static_cast<int64_t>(120LL), static_cast<int64_t>(130LL), static_cast<int64_t>(255LL)}, Color{static_cast<int64_t>(201LL), static_cast<int64_t>(206LL), static_cast<int64_t>(211LL), static_cast<int64_t>(255LL)}, static_cast<int64_t>(6LL), static_cast<int64_t>(14LL), static_cast<int64_t>(44LL), static_cast<int64_t>(27LL), static_cast<int64_t>(6LL)};
}

SignalI64 ui__signal_i64(int64_t init) {
  BEN_TRACE_FN("ui__signal_i64", "/home/ben/src/benos/benlang/stdlib/ui.ben", 455);
  BEN_TRACE_LINE(456);
  return SignalI64{init, static_cast<int64_t>(1LL)};
}

void ui__signal_set_i64(SignalI64& s, int64_t v) {
  BEN_TRACE_FN("ui__signal_set_i64", "/home/ben/src/benos/benlang/stdlib/ui.ben", 458);
  BEN_TRACE_LINE(459);
  if ((s.value != v)) {
    s.value = v;
    s.version = (s.version + static_cast<int64_t>(1LL));
  }
}

SignalStr ui__signal_str(const ben::String& init) {
  BEN_TRACE_FN("ui__signal_str", "/home/ben/src/benos/benlang/stdlib/ui.ben", 467);
  BEN_TRACE_LINE(468);
  return SignalStr{init, static_cast<int64_t>(1LL)};
}

void ui__signal_set_str(SignalStr& s, const ben::String& v) {
  BEN_TRACE_FN("ui__signal_set_str", "/home/ben/src/benos/benlang/stdlib/ui.ben", 470);
  BEN_TRACE_LINE(471);
  if ((s.value != v)) {
    s.value = v;
    s.version = (s.version + static_cast<int64_t>(1LL));
  }
}

SurfaceSpec ui__window_surface(const ben::String& title, int64_t width, int64_t height) {
  BEN_TRACE_FN("ui__window_surface", "/home/ben/src/benos/benlang/stdlib/ui.ben", 492);
  BEN_TRACE_LINE(493);
  return SurfaceSpec{ben::String("xdg-window"), title, width, height, ben::String("none"), ben::String("none"), static_cast<int64_t>(0LL)};
}

SurfaceSpec ui__layer_surface(const ben::String& name, int64_t width, int64_t height, const ben::String& layer, const ben::String& anchor, int64_t exclusive_zone) {
  BEN_TRACE_FN("ui__layer_surface", "/home/ben/src/benos/benlang/stdlib/ui.ben", 495);
  BEN_TRACE_LINE(496);
  return SurfaceSpec{ben::String("layer-shell"), name, width, height, layer, anchor, exclusive_zone};
}

Color ui__color_none() {
  BEN_TRACE_FN("ui__color_none", "/home/ben/src/benos/benlang/stdlib/ui.ben", 544);
  BEN_TRACE_LINE(545);
  return Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
}

Color ui__color_rgb(int64_t r, int64_t g, int64_t b) {
  BEN_TRACE_FN("ui__color_rgb", "/home/ben/src/benos/benlang/stdlib/ui.ben", 547);
  BEN_TRACE_LINE(548);
  return Color{r, g, b, static_cast<int64_t>(255LL)};
}

UiTree ui__ui_tree_new(const Theme& theme) {
  BEN_TRACE_FN("ui__ui_tree_new", "/home/ben/src/benos/benlang/stdlib/ui.ben", 550);
  BEN_TRACE_LINE(551);
  ben::Array<UiNode> ns;
  BEN_TRACE_LINE(552);
  return UiTree{ben::move(ns), theme, {}};
}

int64_t ui__ui_add_node(UiTree& tree, const ben::String& kind, const ben::String& text, int64_t fixed_w, int64_t fixed_h, int64_t flex, int64_t padding, int64_t spacing, int64_t radius) {
  BEN_TRACE_FN("ui__ui_add_node", "/home/ben/src/benos/benlang/stdlib/ui.ben", 554);
  BEN_TRACE_LINE(555);
  auto id = static_cast<int64_t>((tree.nodes).size());
  BEN_TRACE_LINE(556);
  ben::Array<int64_t> ch;
  BEN_TRACE_LINE(557);
  auto node = UiNode{id, kind, text, fixed_w, fixed_h, flex, padding, spacing, radius, ui__color_none(), tree.theme.text, ui__color_none(), static_cast<int64_t>(13LL), false, false, false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), ben::String(""), {}, {}, {}, {}, Rect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::move(ch)};
  BEN_TRACE_LINE(558);
  tree.nodes.push_back(ben::move(node));
  BEN_TRACE_LINE(559);
  return id;
}

void ui__ui_set_bg(UiTree& tree, int64_t id, const Color& c) {
  BEN_TRACE_FN("ui__ui_set_bg", "/home/ben/src/benos/benlang/stdlib/ui.ben", 561);
  BEN_TRACE_LINE(562);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(563);
  n.bg = c;
  BEN_TRACE_LINE(564);
  tree.nodes.set(id, n);
}

void ui__ui_set_fg(UiTree& tree, int64_t id, const Color& c) {
  BEN_TRACE_FN("ui__ui_set_fg", "/home/ben/src/benos/benlang/stdlib/ui.ben", 566);
  BEN_TRACE_LINE(567);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(568);
  n.fg = c;
  BEN_TRACE_LINE(569);
  tree.nodes.set(id, n);
}

void ui__ui_set_border(UiTree& tree, int64_t id, const Color& c) {
  BEN_TRACE_FN("ui__ui_set_border", "/home/ben/src/benos/benlang/stdlib/ui.ben", 571);
  BEN_TRACE_LINE(572);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(573);
  n.border = c;
  BEN_TRACE_LINE(574);
  tree.nodes.set(id, n);
}

void ui__ui_set_radius(UiTree& tree, int64_t id, int64_t r) {
  BEN_TRACE_FN("ui__ui_set_radius", "/home/ben/src/benos/benlang/stdlib/ui.ben", 576);
  BEN_TRACE_LINE(577);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(578);
  n.radius = r;
  BEN_TRACE_LINE(579);
  tree.nodes.set(id, n);
}

void ui__ui_set_font(UiTree& tree, int64_t id, int64_t px, bool bold) {
  BEN_TRACE_FN("ui__ui_set_font", "/home/ben/src/benos/benlang/stdlib/ui.ben", 581);
  BEN_TRACE_LINE(582);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(583);
  n.font_size = px;
  BEN_TRACE_LINE(584);
  n.bold = bold;
  BEN_TRACE_LINE(585);
  tree.nodes.set(id, n);
}

void ui__ui_set_align(UiTree& tree, int64_t id, int64_t align) {
  BEN_TRACE_FN("ui__ui_set_align", "/home/ben/src/benos/benlang/stdlib/ui.ben", 587);
  BEN_TRACE_LINE(588);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(589);
  n.align = align;
  BEN_TRACE_LINE(590);
  tree.nodes.set(id, n);
}

void ui__ui_set_action(UiTree& tree, int64_t id, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_set_action", "/home/ben/src/benos/benlang/stdlib/ui.ben", 592);
  BEN_TRACE_LINE(593);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(594);
  n.action = action;
  BEN_TRACE_LINE(595);
  tree.nodes.set(id, n);
}

void ui__ui_set_checked(UiTree& tree, int64_t id, bool checked) {
  BEN_TRACE_FN("ui__ui_set_checked", "/home/ben/src/benos/benlang/stdlib/ui.ben", 597);
  BEN_TRACE_LINE(598);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(599);
  n.checked = checked;
  BEN_TRACE_LINE(600);
  tree.nodes.set(id, n);
}

void ui__ui_set_value(UiTree& tree, int64_t id, int64_t val) {
  BEN_TRACE_FN("ui__ui_set_value", "/home/ben/src/benos/benlang/stdlib/ui.ben", 602);
  BEN_TRACE_LINE(603);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(604);
  n.value = val;
  BEN_TRACE_LINE(605);
  tree.nodes.set(id, n);
}

void ui__ui_append(UiTree& tree, int64_t parent, int64_t child) {
  BEN_TRACE_FN("ui__ui_append", "/home/ben/src/benos/benlang/stdlib/ui.ben", 607);
  BEN_TRACE_LINE(608);
  auto p = tree.nodes[parent];
  BEN_TRACE_LINE(609);
  p.children.push_back(child);
  BEN_TRACE_LINE(610);
  tree.nodes.set(parent, p);
}

int64_t ui__ui_row(UiTree& tree, int64_t spacing, int64_t padding, int64_t fixed_h, int64_t flex) {
  BEN_TRACE_FN("ui__ui_row", "/home/ben/src/benos/benlang/stdlib/ui.ben", 613);
  BEN_TRACE_LINE(614);
  return ui__ui_add_node(tree, ben::String("row"), ben::String(""), static_cast<int64_t>(0LL), fixed_h, flex, padding, spacing, static_cast<int64_t>(0LL));
}

int64_t ui__ui_column(UiTree& tree, int64_t spacing, int64_t padding, int64_t fixed_w, int64_t flex) {
  BEN_TRACE_FN("ui__ui_column", "/home/ben/src/benos/benlang/stdlib/ui.ben", 616);
  BEN_TRACE_LINE(617);
  return ui__ui_add_node(tree, ben::String("column"), ben::String(""), fixed_w, static_cast<int64_t>(0LL), flex, padding, spacing, static_cast<int64_t>(0LL));
}

int64_t ui__ui_center(UiTree& tree, int64_t flex) {
  BEN_TRACE_FN("ui__ui_center", "/home/ben/src/benos/benlang/stdlib/ui.ben", 619);
  BEN_TRACE_LINE(620);
  return ui__ui_add_node(tree, ben::String("center"), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), flex, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
}

int64_t ui__ui_card(UiTree& tree, int64_t padding, int64_t spacing, int64_t fixed_h, int64_t flex, int64_t radius) {
  BEN_TRACE_FN("ui__ui_card", "/home/ben/src/benos/benlang/stdlib/ui.ben", 622);
  BEN_TRACE_LINE(623);
  auto id = ui__ui_add_node(tree, ben::String("column"), ben::String(""), static_cast<int64_t>(0LL), fixed_h, flex, padding, spacing, radius);
  BEN_TRACE_LINE(624);
  ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(38LL), static_cast<int64_t>(38LL), static_cast<int64_t>(40LL)));
  BEN_TRACE_LINE(625);
  ui__ui_set_border(tree, id, ui__color_rgb(static_cast<int64_t>(58LL), static_cast<int64_t>(58LL), static_cast<int64_t>(62LL)));
  BEN_TRACE_LINE(626);
  return id;
}

int64_t ui__ui_label(UiTree& tree, const ben::String& text, int64_t fixed_w, int64_t fixed_h, int64_t flex) {
  BEN_TRACE_FN("ui__ui_label", "/home/ben/src/benos/benlang/stdlib/ui.ben", 628);
  BEN_TRACE_LINE(629);
  return ui__ui_add_node(tree, ben::String("label"), text, fixed_w, fixed_h, flex, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
}

int64_t ui__ui_button(UiTree& tree, const ben::String& label, int64_t fixed_w, int64_t fixed_h) {
  BEN_TRACE_FN("ui__ui_button", "/home/ben/src/benos/benlang/stdlib/ui.ben", 631);
  BEN_TRACE_LINE(632);
  auto id = ui__ui_add_node(tree, ben::String("button"), label, fixed_w, fixed_h, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), tree.theme.radius);
  BEN_TRACE_LINE(633);
  ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(56LL), static_cast<int64_t>(60LL)));
  BEN_TRACE_LINE(634);
  ui__ui_set_align(tree, id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(635);
  return id;
}

int64_t ui__ui_pill_button(UiTree& tree, const ben::String& label, int64_t fixed_w, int64_t fixed_h, bool primary, bool enabled, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_pill_button", "/home/ben/src/benos/benlang/stdlib/ui.ben", 637);
  BEN_TRACE_LINE(638);
  auto id = ui__ui_add_node(tree, ben::String("button"), label, fixed_w, fixed_h, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), (fixed_h / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(639);
  if ((primary && enabled)) {
    ui__ui_set_bg(tree, id, tree.theme.accent);
    ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)));
    ui__ui_set_font(tree, id, static_cast<int64_t>(13LL), true);
  } else {
    if ((primary && (!enabled))) {
      ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(23LL), static_cast<int64_t>(77LL), static_cast<int64_t>(128LL)));
      ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(120LL), static_cast<int64_t>(155LL), static_cast<int64_t>(190LL)));
      ui__ui_set_font(tree, id, static_cast<int64_t>(13LL), true);
    } else {
      if (enabled) {
        ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(56LL), static_cast<int64_t>(56LL), static_cast<int64_t>(60LL)));
        ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL)));
        ui__ui_set_font(tree, id, static_cast<int64_t>(13LL), true);
      } else {
        ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(37LL), static_cast<int64_t>(37LL), static_cast<int64_t>(39LL)));
        ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(115LL), static_cast<int64_t>(115LL), static_cast<int64_t>(120LL)));
        ui__ui_set_font(tree, id, static_cast<int64_t>(13LL), false);
      }
    }
  }
  BEN_TRACE_LINE(655);
  ui__ui_set_align(tree, id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(656);
  auto btn = tree.nodes[id];
  BEN_TRACE_LINE(657);
  btn.enabled = enabled;
  BEN_TRACE_LINE(658);
  tree.nodes.set(id, btn);
  BEN_TRACE_LINE(659);
  if (enabled) {
    ui__ui_set_action(tree, id, action);
  }
  BEN_TRACE_LINE(661);
  return id;
}

int64_t ui__ui_checkbox(UiTree& tree, const ben::String& label, bool checked, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_checkbox", "/home/ben/src/benos/benlang/stdlib/ui.ben", 663);
  BEN_TRACE_LINE(664);
  auto id = ui__ui_add_node(tree, ben::String("checkbox"), label, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(665);
  ui__ui_set_checked(tree, id, checked);
  BEN_TRACE_LINE(666);
  ui__ui_set_action(tree, id, action);
  BEN_TRACE_LINE(667);
  ui__ui_set_font(tree, id, static_cast<int64_t>(14LL), false);
  BEN_TRACE_LINE(668);
  return id;
}

int64_t ui__ui_switch(UiTree& tree, const ben::String& label, bool checked, int64_t fixed_w, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_switch", "/home/ben/src/benos/benlang/stdlib/ui.ben", 670);
  BEN_TRACE_LINE(671);
  auto id = ui__ui_add_node(tree, ben::String("switch"), label, fixed_w, static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(672);
  ui__ui_set_checked(tree, id, checked);
  BEN_TRACE_LINE(673);
  ui__ui_set_action(tree, id, action);
  BEN_TRACE_LINE(674);
  ui__ui_set_font(tree, id, static_cast<int64_t>(13LL), false);
  BEN_TRACE_LINE(675);
  return id;
}

int64_t ui__ui_progress(UiTree& tree, int64_t pct, int64_t fixed_h) {
  BEN_TRACE_FN("ui__ui_progress", "/home/ben/src/benos/benlang/stdlib/ui.ben", 677);
  BEN_TRACE_LINE(678);
  auto id = ui__ui_add_node(tree, ben::String("progress"), ben::String(""), static_cast<int64_t>(0LL), fixed_h, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), (fixed_h / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(679);
  ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(62LL), static_cast<int64_t>(62LL), static_cast<int64_t>(66LL)));
  BEN_TRACE_LINE(680);
  ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(209LL), static_cast<int64_t>(88LL)));
  BEN_TRACE_LINE(681);
  ui__ui_set_value(tree, id, pct);
  BEN_TRACE_LINE(682);
  return id;
}

int64_t ui__ui_divider(UiTree& tree, bool vertical) {
  BEN_TRACE_FN("ui__ui_divider", "/home/ben/src/benos/benlang/stdlib/ui.ben", 684);
  BEN_TRACE_LINE(685);
  int64_t id = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(686);
  if (vertical) {
    id = ui__ui_add_node(tree, ben::String("divider"), ben::String(""), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  } else {
    id = ui__ui_add_node(tree, ben::String("divider"), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(690);
  ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(60LL), static_cast<int64_t>(60LL), static_cast<int64_t>(64LL)));
  BEN_TRACE_LINE(691);
  return id;
}

int64_t ui__ui_chrome_buttons(UiTree& tree) {
  BEN_TRACE_FN("ui__ui_chrome_buttons", "/home/ben/src/benos/benlang/stdlib/ui.ben", 693);
  BEN_TRACE_LINE(694);
  auto id = ui__ui_add_node(tree, ben::String("chrome"), ben::String(""), static_cast<int64_t>(76LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(695);
  ui__ui_set_action(tree, id, ben::String("window:close"));
  BEN_TRACE_LINE(696);
  return id;
}

int64_t ui__ui_spacer(UiTree& tree, int64_t flex) {
  BEN_TRACE_FN("ui__ui_spacer", "/home/ben/src/benos/benlang/stdlib/ui.ben", 698);
  BEN_TRACE_LINE(699);
  return ui__ui_add_node(tree, ben::String("spacer"), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), flex, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
}

int64_t ui__ui_scroll(UiTree& tree, int64_t scroll_y, int64_t padding, int64_t spacing, int64_t flex) {
  BEN_TRACE_FN("ui__ui_scroll", "/home/ben/src/benos/benlang/stdlib/ui.ben", 702);
  BEN_TRACE_LINE(703);
  auto id = ui__ui_add_node(tree, ben::String("scroll"), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), flex, padding, spacing, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(704);
  ui__ui_set_value(tree, id, scroll_y);
  BEN_TRACE_LINE(705);
  return id;
}

int64_t ui__ui_flow(UiTree& tree, int64_t spacing, int64_t padding) {
  BEN_TRACE_FN("ui__ui_flow", "/home/ben/src/benos/benlang/stdlib/ui.ben", 708);
  BEN_TRACE_LINE(709);
  return ui__ui_add_node(tree, ben::String("flow"), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), padding, spacing, static_cast<int64_t>(0LL));
}

int64_t ui__ui_wrap_label(UiTree& tree, const ben::String& text, int64_t fixed_h, int64_t flex) {
  BEN_TRACE_FN("ui__ui_wrap_label", "/home/ben/src/benos/benlang/stdlib/ui.ben", 712);
  BEN_TRACE_LINE(713);
  return ui__ui_add_node(tree, ben::String("wrap_label"), text, static_cast<int64_t>(0LL), fixed_h, flex, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
}

int64_t ui__ui_textfield(UiTree& tree, const ben::String& text, const ben::String& placeholder, bool focused, const ben::String& action, const ben::String& icon) {
  BEN_TRACE_FN("ui__ui_textfield", "/home/ben/src/benos/benlang/stdlib/ui.ben", 716);
  BEN_TRACE_LINE(717);
  auto shown = text;
  BEN_TRACE_LINE(718);
  auto is_ph = false;
  BEN_TRACE_LINE(719);
  if ((shown.empty() && (!focused))) {
    shown = placeholder;
    is_ph = true;
  }
  BEN_TRACE_LINE(722);
  auto is_dark = (tree.theme.bg.r < static_cast<int64_t>(128LL));
  BEN_TRACE_LINE(723);
  auto id = ui__ui_add_node(tree, ben::String("textfield"), shown, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(724);
  if (is_dark) {
    ui__ui_set_bg(tree, id, Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(20LL)});
  } else {
    ui__ui_set_bg(tree, id, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(13LL)});
  }
  BEN_TRACE_LINE(728);
  if (focused) {
    ui__ui_set_border(tree, id, Color{tree.theme.accent.r, tree.theme.accent.g, tree.theme.accent.b, static_cast<int64_t>(179LL)});
  } else {
    ui__ui_set_border(tree, id, ui__color_none());
  }
  BEN_TRACE_LINE(732);
  if (is_ph) {
    if (is_dark) {
      ui__ui_set_fg(tree, id, Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(82LL)});
    } else {
      ui__ui_set_fg(tree, id, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(71LL)});
    }
  } else {
    if (is_dark) {
      ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(245LL), static_cast<int64_t>(245LL), static_cast<int64_t>(247LL)));
    } else {
      ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(29LL), static_cast<int64_t>(29LL), static_cast<int64_t>(31LL)));
    }
  }
  BEN_TRACE_LINE(742);
  ui__ui_set_checked(tree, id, focused);
  BEN_TRACE_LINE(743);
  ui__ui_set_action(tree, id, action);
  BEN_TRACE_LINE(744);
  if ((!icon.empty())) {
    auto n = tree.nodes[id];
    n.icon = icon;
    tree.nodes.set(id, n);
  }
  BEN_TRACE_LINE(748);
  return id;
}

int64_t ui__ui_sheet_backdrop(UiTree& tree) {
  BEN_TRACE_FN("ui__ui_sheet_backdrop", "/home/ben/src/benos/benlang/stdlib/ui.ben", 751);
  BEN_TRACE_LINE(752);
  auto id = ui__ui_add_node(tree, ben::String("sheet"), ben::String(""), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(753);
  ui__ui_set_bg(tree, id, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(150LL)});
  BEN_TRACE_LINE(754);
  return id;
}

int64_t ui__ui_toast(UiTree& tree, const ben::String& message) {
  BEN_TRACE_FN("ui__ui_toast", "/home/ben/src/benos/benlang/stdlib/ui.ben", 757);
  BEN_TRACE_LINE(758);
  auto id = ui__ui_add_node(tree, ben::String("button"), message, static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(17LL));
  BEN_TRACE_LINE(759);
  ui__ui_set_bg(tree, id, ui__color_rgb(static_cast<int64_t>(48LL), static_cast<int64_t>(50LL), static_cast<int64_t>(56LL)));
  BEN_TRACE_LINE(760);
  ui__ui_set_border(tree, id, ui__color_rgb(static_cast<int64_t>(82LL), static_cast<int64_t>(86LL), static_cast<int64_t>(94LL)));
  BEN_TRACE_LINE(761);
  ui__ui_set_fg(tree, id, ui__color_rgb(static_cast<int64_t>(245LL), static_cast<int64_t>(245LL), static_cast<int64_t>(250LL)));
  BEN_TRACE_LINE(762);
  ui__ui_set_align(tree, id, static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(763);
  return id;
}

ben::String ui__ui_key_edit(const ben::String& current, int64_t key_code, const ben::String& ch) {
  BEN_TRACE_FN("ui__ui_key_edit", "/home/ben/src/benos/benlang/stdlib/ui.ben", 766);
  BEN_TRACE_LINE(767);
  if ((ui__key_code() == static_cast<int64_t>(14LL))) {
    auto n = static_cast<int64_t>((current).size());
    if ((n > static_cast<int64_t>(0LL))) {
      return ben::ben_slice(current, static_cast<int64_t>(0LL), (n - static_cast<int64_t>(1LL)));
    }
    return current;
  }
  BEN_TRACE_LINE(773);
  if ((!ch.empty())) {
    return (ben::to_str(current) + ben::to_str(ch));
  }
  BEN_TRACE_LINE(775);
  return current;
}

int64_t ui___ui_measure_px(const ben::String& txt, int64_t px, bool bold) {
  BEN_TRACE_FN("ui___ui_measure_px", "/home/ben/src/benos/benlang/stdlib/ui.ben", 778);
  BEN_TRACE_LINE(779);
  if (bold) {
    return ui__ui_measure_text_bold(txt, px);
  }
  BEN_TRACE_LINE(781);
  return ui__ui_measure_text(txt, px);
}

ben::String ui___ui_break_long_word(ben::Array<ben::String>& lines, const ben::String& word, int64_t px, bool bold, int64_t max_w) {
  BEN_TRACE_FN("ui___ui_break_long_word", "/home/ben/src/benos/benlang/stdlib/ui.ben", 784);
  BEN_TRACE_LINE(785);
  auto rem = word;
  BEN_TRACE_LINE(786);
  while (((!rem.empty()) && (ui___ui_measure_px(rem, px, bold) > max_w))) {
    int64_t best = static_cast<int64_t>(1LL);
    int64_t break_sep = (-static_cast<int64_t>(1LL));
    auto rlen = __ben_field_or_len(rem);
    int64_t k = static_cast<int64_t>(1LL);
    while ((k < rlen)) {
      auto sub = ben::ben_slice(rem, static_cast<int64_t>(0LL), k);
      if ((ui___ui_measure_px(sub, px, bold) > max_w)) {
        break;
      }
      best = k;
      auto ch = ben::ben_slice(rem, (k - static_cast<int64_t>(1LL)), k);
      if (((((ch == ben::String("-")) || (ch == ben::String("_"))) || (ch == ben::String("/"))) || (ch == ben::String(".")))) {
        break_sep = k;
      }
      k += static_cast<int64_t>(1LL);
    }
    auto cut = best;
    if ((break_sep > static_cast<int64_t>(1LL))) {
      cut = break_sep;
    }
    lines.push_back(ben::ben_slice(rem, static_cast<int64_t>(0LL), cut));
    rem = ben::ben_slice(rem, cut, static_cast<int64_t>(rem.size()));
  }
  BEN_TRACE_LINE(805);
  return rem;
}

ben::Array<ben::String> ui__ui_wrap_lines(const ben::String& txt, int64_t px, bool bold, int64_t max_w) {
  BEN_TRACE_FN("ui__ui_wrap_lines", "/home/ben/src/benos/benlang/stdlib/ui.ben", 807);
  BEN_TRACE_LINE(808);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(809);
  if (((max_w <= static_cast<int64_t>(20LL)) || txt.empty())) {
    lines.push_back(txt);
    return lines;
  }
  BEN_TRACE_LINE(812);
  auto n = static_cast<int64_t>((txt).size());
  BEN_TRACE_LINE(813);
  auto cur = ben::String("");
  BEN_TRACE_LINE(814);
  auto word = ben::String("");
  BEN_TRACE_LINE(815);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(816);
  while ((i <= n)) {
    auto is_sp = true;
    if ((i < n)) {
      is_sp = (ben::ben_slice(txt, i, (i + static_cast<int64_t>(1LL))) == ben::String(" "));
    }
    if ((is_sp || (i == n))) {
      if ((!word.empty())) {
        auto cand = word;
        if ((!cur.empty())) {
          cand = (ben::to_str(cur) + ben::String(" ") + ben::to_str(word));
        }
        auto cw = ui___ui_measure_px(cand, px, bold);
        if ((cw <= max_w)) {
          cur = cand;
        } else {
          if ((!cur.empty())) {
            lines.push_back(cur);
            cur = ben::String("");
          }
          if ((ui___ui_measure_px(word, px, bold) <= max_w)) {
            cur = word;
          } else {
            cur = ui___ui_break_long_word(lines, word, px, bold, max_w);
          }
        }
        word = ben::String("");
      }
    } else {
      word = (ben::to_str(word) + ben::to_str(ben::ben_slice(txt, i, (i + static_cast<int64_t>(1LL)))));
    }
    i = (i + static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(840);
  if ((!cur.empty())) {
    lines.push_back(ben::move(cur));
  }
  BEN_TRACE_LINE(842);
  if ((static_cast<int64_t>((lines).size()) == static_cast<int64_t>(0LL))) {
    lines.push_back(txt);
  }
  BEN_TRACE_LINE(844);
  return lines;
}

int64_t ui__ui_scroll_clamp(const UiTree& tree, int64_t scroll_id, int64_t scroll_y) {
  BEN_TRACE_FN("ui__ui_scroll_clamp", "/home/ben/src/benos/benlang/stdlib/ui.ben", 847);
  BEN_TRACE_LINE(848);
  auto n = tree.nodes[scroll_id];
  BEN_TRACE_LINE(849);
  auto inner_h = (n.rect.h - (static_cast<int64_t>(2LL) * n.padding));
  BEN_TRACE_LINE(850);
  auto content_h = ui__ui_intrinsic_h_for_w(tree, scroll_id, n.rect.w);
  BEN_TRACE_LINE(851);
  auto max_scroll = (content_h - inner_h);
  BEN_TRACE_LINE(852);
  if ((max_scroll < static_cast<int64_t>(0LL))) {
    max_scroll = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(854);
  auto sy = scroll_y;
  BEN_TRACE_LINE(855);
  if ((sy < static_cast<int64_t>(0LL))) {
    sy = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(857);
  if ((sy > max_scroll)) {
    sy = ben::move(max_scroll);
  }
  BEN_TRACE_LINE(859);
  return sy;
}

int64_t ui__ui_intrinsic_w(const UiTree& tree, int64_t id) {
  BEN_TRACE_FN("ui__ui_intrinsic_w", "/home/ben/src/benos/benlang/stdlib/ui.ben", 862);
  BEN_TRACE_LINE(863);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(864);
  if ((n.fixed_w > static_cast<int64_t>(0LL))) {
    return n.fixed_w;
  }
  BEN_TRACE_LINE(866);
  if ((n.kind == ben::String("checkbox"))) {
    if (n.text.empty()) {
      return static_cast<int64_t>(20LL);
    }
    return (static_cast<int64_t>(28LL) + ui__ui_measure_text(n.text, n.font_size));
  }
  BEN_TRACE_LINE(870);
  if ((n.kind == ben::String("switch"))) {
    if (n.text.empty()) {
      return static_cast<int64_t>(38LL);
    }
    return (static_cast<int64_t>(48LL) + ui__ui_measure_text(n.text, n.font_size));
  }
  BEN_TRACE_LINE(874);
  if (((n.kind == ben::String("label")) || (n.kind == ben::String("button")))) {
    if (n.text.empty()) {
      return static_cast<int64_t>(0LL);
    }
    int64_t tw = static_cast<int64_t>(0LL);
    if (n.mono) {
      if (n.bold) {
        tw = ui__ui_measure_text_mono_bold(n.text, n.font_size);
      } else {
        tw = ui__ui_measure_text_mono(n.text, n.font_size);
      }
    } else {
      if (n.bold) {
        tw = ui__ui_measure_text_bold(n.text, n.font_size);
      } else {
        tw = ui__ui_measure_text(n.text, n.font_size);
      }
    }
    return (tw + (n.padding * static_cast<int64_t>(2LL)));
  }
  BEN_TRACE_LINE(889);
  auto nc = static_cast<int64_t>((n.children).size());
  BEN_TRACE_LINE(890);
  if ((nc == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(892);
  if ((n.kind == ben::String("row"))) {
    int64_t sum = ((n.padding * static_cast<int64_t>(2LL)) + (n.spacing * (nc - static_cast<int64_t>(1LL))));
    { auto __ben_iter = n.children;
    for (const auto& cid : __ben_iter) {
      sum = (sum + ui__ui_intrinsic_w(tree, cid));
    } }
    return sum;
  }
  BEN_TRACE_LINE(897);
  int64_t mx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(898);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    auto w = ui__ui_intrinsic_w(tree, cid);
    if ((w > mx)) {
      mx = w;
    }
  } }
  BEN_TRACE_LINE(902);
  return (mx + (n.padding * static_cast<int64_t>(2LL)));
}

bool ui___ui_has_flex_child(const UiTree& tree, int64_t id) {
  BEN_TRACE_FN("ui___ui_has_flex_child", "/home/ben/src/benos/benlang/stdlib/ui.ben", 904);
  BEN_TRACE_LINE(905);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(906);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    auto c = tree.nodes[cid];
    if ((((c.flex > static_cast<int64_t>(0LL)) || (c.kind == ben::String("scroll"))) || (c.kind == ben::String("spacer")))) {
      return true;
    }
  } }
  BEN_TRACE_LINE(910);
  return false;
}

int64_t ui__ui_intrinsic_h_for_w(const UiTree& tree, int64_t id, int64_t avail_w) {
  BEN_TRACE_FN("ui__ui_intrinsic_h_for_w", "/home/ben/src/benos/benlang/stdlib/ui.ben", 913);
  BEN_TRACE_LINE(914);
  auto n = tree.nodes[id];
  BEN_TRACE_LINE(915);
  if ((n.fixed_h > static_cast<int64_t>(0LL))) {
    return n.fixed_h;
  }
  BEN_TRACE_LINE(917);
  auto eff_w = avail_w;
  BEN_TRACE_LINE(918);
  if ((n.fixed_w > static_cast<int64_t>(0LL))) {
    eff_w = n.fixed_w;
  } else {
    if ((eff_w <= static_cast<int64_t>(0LL))) {
      eff_w = n.rect.w;
    }
  }
  BEN_TRACE_LINE(922);
  if ((n.kind == ben::String("wrap_label"))) {
    auto text_w = (eff_w - (n.padding * static_cast<int64_t>(2LL)));
    if ((text_w <= static_cast<int64_t>(0LL))) {
      text_w = static_cast<int64_t>(420LL);
    }
    auto lines = ui__ui_wrap_lines(n.text, n.font_size, n.bold, text_w);
    auto lcnt = static_cast<int64_t>((lines).size());
    if ((lcnt < static_cast<int64_t>(1LL))) {
      lcnt = static_cast<int64_t>(1LL);
    }
    return ((lcnt * (n.font_size + static_cast<int64_t>(5LL))) + (n.padding * static_cast<int64_t>(2LL)));
  }
  BEN_TRACE_LINE(931);
  auto nc = static_cast<int64_t>((n.children).size());
  BEN_TRACE_LINE(932);
  if ((nc == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(934);
  auto inner_w = (eff_w - (n.padding * static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(935);
  if ((inner_w < static_cast<int64_t>(0LL))) {
    inner_w = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(937);
  if ((((((n.kind == ben::String("column")) || (n.kind == ben::String("card"))) || (n.kind == ben::String("panel"))) || (n.kind == ben::String("group"))) || (n.kind == ben::String("scroll")))) {
    int64_t sum = (n.padding * static_cast<int64_t>(2LL));
    int64_t in_flow = static_cast<int64_t>(0LL);
    { auto __ben_iter = n.children;
    for (const auto& cid : __ben_iter) {
      auto c = tree.nodes[cid];
      if (((c.kind == ben::String("popup")) || (c.kind == ben::String("sheet")))) {
        continue;
      }
      auto child_w = inner_w;
      if (((c.fixed_w > static_cast<int64_t>(0LL)) && ((inner_w <= static_cast<int64_t>(0LL)) || (c.fixed_w < inner_w)))) {
        child_w = c.fixed_w;
      }
      sum = (sum + ui__ui_intrinsic_h_for_w(tree, cid, child_w));
      in_flow = (in_flow + static_cast<int64_t>(1LL));
    } }
    if ((in_flow > static_cast<int64_t>(1LL))) {
      sum = (sum + (n.spacing * (in_flow - static_cast<int64_t>(1LL))));
    }
    return sum;
  }
  BEN_TRACE_LINE(952);
  if ((n.kind == ben::String("row"))) {
    int64_t fixed_total = static_cast<int64_t>(0LL);
    int64_t flex_total = static_cast<int64_t>(0LL);
    { auto __ben_iter = n.children;
    for (const auto& cid : __ben_iter) {
      auto c = tree.nodes[cid];
      if ((c.flex > static_cast<int64_t>(0LL))) {
        flex_total = (flex_total + c.flex);
      } else {
        fixed_total = (fixed_total + ui__ui_intrinsic_w(tree, cid));
      }
    } }
    auto total_gaps = (n.spacing * (nc - static_cast<int64_t>(1LL)));
    auto row_avail = (inner_w - total_gaps);
    if ((row_avail < static_cast<int64_t>(0LL))) {
      row_avail = static_cast<int64_t>(0LL);
    }
    auto rem = (row_avail - fixed_total);
    if ((rem < static_cast<int64_t>(0LL))) {
      rem = static_cast<int64_t>(0LL);
    }
    auto need_shrink = (((inner_w > static_cast<int64_t>(0LL)) && (fixed_total > row_avail)) && (fixed_total > static_cast<int64_t>(0LL)));
    int64_t mx = static_cast<int64_t>(0LL);
    { auto __ben_iter = n.children;
    for (const auto& cid : __ben_iter) {
      auto c = tree.nodes[cid];
      auto cw = ui__ui_intrinsic_w(tree, cid);
      if ((((c.flex > static_cast<int64_t>(0LL)) && (flex_total > static_cast<int64_t>(0LL))) && (inner_w > static_cast<int64_t>(0LL)))) {
        cw = ((rem * c.flex) / flex_total);
      } else {
        if (need_shrink) {
          cw = ((cw * row_avail) / fixed_total);
        }
      }
      auto h = ui__ui_intrinsic_h_for_w(tree, cid, cw);
      if ((h > mx)) {
        mx = h;
      }
    } }
    return (mx + (n.padding * static_cast<int64_t>(2LL)));
  }
  BEN_TRACE_LINE(981);
  if ((n.kind == ben::String("flow"))) {
    auto f_avail = ben::move(inner_w);
    if ((f_avail <= static_cast<int64_t>(0LL))) {
      f_avail = static_cast<int64_t>(480LL);
    }
    auto row_gap = n.spacing;
    if ((row_gap <= static_cast<int64_t>(0LL))) {
      row_gap = static_cast<int64_t>(10LL);
    }
    int64_t cx = static_cast<int64_t>(0LL);
    int64_t row_h = static_cast<int64_t>(0LL);
    int64_t total_h = static_cast<int64_t>(0LL);
    { auto __ben_iter = n.children;
    for (const auto& cid : __ben_iter) {
      auto cw = ui__ui_intrinsic_w(tree, cid);
      if (((cw > f_avail) && (f_avail > static_cast<int64_t>(0LL)))) {
        cw = f_avail;
      }
      auto ch = ui__ui_intrinsic_h_for_w(tree, cid, cw);
      if (((cx > static_cast<int64_t>(0LL)) && ((cx + cw) > f_avail))) {
        total_h = ((total_h + row_h) + row_gap);
        cx = static_cast<int64_t>(0LL);
        row_h = static_cast<int64_t>(0LL);
      }
      if ((ch > row_h)) {
        row_h = ch;
      }
      cx = ((cx + cw) + n.spacing);
    } }
    return ((total_h + row_h) + (n.padding * static_cast<int64_t>(2LL)));
  }
  BEN_TRACE_LINE(1004);
  int64_t mx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1005);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    auto h = ui__ui_intrinsic_h_for_w(tree, cid, inner_w);
    if ((h > mx)) {
      mx = h;
    }
  } }
  BEN_TRACE_LINE(1009);
  return (mx + (n.padding * static_cast<int64_t>(2LL)));
}

int64_t ui__ui_intrinsic_h(const UiTree& tree, int64_t id) {
  BEN_TRACE_FN("ui__ui_intrinsic_h", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1012);
  BEN_TRACE_LINE(1013);
  return ui__ui_intrinsic_h_for_w(tree, id, static_cast<int64_t>(0LL));
}

ben::String ui__ui_elide_text(const ben::String& txt, int64_t px, bool bold, int64_t max_w, bool mono) {
  BEN_TRACE_FN("ui__ui_elide_text", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1016);
  BEN_TRACE_LINE(1017);
  if ((max_w <= static_cast<int64_t>(0LL))) {
    return txt;
  }
  BEN_TRACE_LINE(1020);
  if (((((__ben_field_or_len(txt) * px) * static_cast<int64_t>(68LL)) / static_cast<int64_t>(100LL)) < max_w)) {
    return txt;
  }
  BEN_TRACE_LINE(1022);
  int64_t tw = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(1023);
  if (mono) {
    if (bold) {
      tw = ui__ui_measure_text_mono_bold(txt, px);
    } else {
      tw = ui__ui_measure_text_mono(txt, px);
    }
  } else {
    if (bold) {
      tw = ui__ui_measure_text_bold(txt, px);
    } else {
      tw = ui__ui_measure_text(txt, px);
    }
  }
  BEN_TRACE_LINE(1033);
  if ((tw <= max_w)) {
    return txt;
  }
  BEN_TRACE_LINE(1035);
  auto n = __ben_field_or_len(txt);
  BEN_TRACE_LINE(1036);
  int64_t lo = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(1037);
  int64_t hi = ben::move(n);
  BEN_TRACE_LINE(1038);
  int64_t best = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(1039);
  while ((lo <= hi)) {
    auto mid = ((lo + hi) / static_cast<int64_t>(2LL));
    auto cand = (ben::to_str(ben::ben_slice(txt, static_cast<int64_t>(0LL), mid)) + ben::String("…"));
    int64_t cw = static_cast<int64_t>(0LL);
    if (mono) {
      if (bold) {
        cw = ui__ui_measure_text_mono_bold(cand, px);
      } else {
        cw = ui__ui_measure_text_mono(cand, px);
      }
    } else {
      if (bold) {
        cw = ui__ui_measure_text_bold(cand, px);
      } else {
        cw = ui__ui_measure_text(cand, px);
      }
    }
    if ((cw <= max_w)) {
      best = mid;
      lo = (mid + static_cast<int64_t>(1LL));
    } else {
      hi = (mid - static_cast<int64_t>(1LL));
    }
  }
  BEN_TRACE_LINE(1058);
  return (ben::to_str(ben::ben_slice(txt, static_cast<int64_t>(0LL), best)) + ben::String("…"));
}

void ui__ui_layout(UiTree& tree, int64_t node_id, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__ui_layout", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1061);
  BEN_TRACE_LINE(1062);
  auto node = tree.nodes[node_id];
  BEN_TRACE_LINE(1063);
  node.rect = Rect{x, y, w, h};
  BEN_TRACE_LINE(1064);
  tree.nodes.set(node_id, node);
  BEN_TRACE_LINE(1066);
  auto n = static_cast<int64_t>((node.children).size());
  BEN_TRACE_LINE(1067);
  if ((n == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(1070);
  auto pad = node.padding;
  BEN_TRACE_LINE(1071);
  auto sp = node.spacing;
  BEN_TRACE_LINE(1072);
  auto inner_x = (x + pad);
  BEN_TRACE_LINE(1073);
  auto inner_y = (y + pad);
  BEN_TRACE_LINE(1074);
  auto inner_w = (w - (static_cast<int64_t>(2LL) * pad));
  BEN_TRACE_LINE(1075);
  auto inner_h = (h - (static_cast<int64_t>(2LL) * pad));
  BEN_TRACE_LINE(1076);
  if ((inner_w < static_cast<int64_t>(0LL))) {
    inner_w = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1078);
  if ((inner_h < static_cast<int64_t>(0LL))) {
    inner_h = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1081);
  if ((node.kind == ben::String("row"))) {
    int64_t fixed_total = static_cast<int64_t>(0LL);
    int64_t flex_total = static_cast<int64_t>(0LL);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto cid = node.children[i];
      auto c = tree.nodes[cid];
      if ((c.flex > static_cast<int64_t>(0LL))) {
        flex_total = (flex_total + c.flex);
      } else {
        fixed_total = (fixed_total + ui__ui_intrinsic_w(tree, cid));
      }
      i = (i + static_cast<int64_t>(1LL));
    }
    auto total_gaps = (sp * (n - static_cast<int64_t>(1LL)));
    auto avail_w = (inner_w - total_gaps);
    if ((avail_w < static_cast<int64_t>(0LL))) {
      avail_w = static_cast<int64_t>(0LL);
    }
    auto rem = (avail_w - fixed_total);
    if ((rem < static_cast<int64_t>(0LL))) {
      rem = static_cast<int64_t>(0LL);
    }
    auto need_shrink = ((fixed_total > avail_w) && (fixed_total > static_cast<int64_t>(0LL)));
    auto cx = inner_x;
    auto max_x = (inner_x + inner_w);
    i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto cid = node.children[i];
      auto c = tree.nodes[cid];
      auto cw = ui__ui_intrinsic_w(tree, cid);
      if (((c.flex > static_cast<int64_t>(0LL)) && (flex_total > static_cast<int64_t>(0LL)))) {
        cw = ((rem * c.flex) / flex_total);
      } else {
        if (need_shrink) {
          cw = ((cw * avail_w) / fixed_total);
        }
      }
      if (((cx + cw) > max_x)) {
        cw = (max_x - cx);
      }
      if ((cw < static_cast<int64_t>(0LL))) {
        cw = static_cast<int64_t>(0LL);
      }
      auto ch = inner_h;
      auto is_stretch_pane = ((((c.kind == ben::String("scroll")) || (c.kind == ben::String("panel"))) || ((c.kind == ben::String("column")) && ((((c.bg.a > static_cast<int64_t>(0LL)) || (c.border.a > static_cast<int64_t>(0LL))) || (node.flex > static_cast<int64_t>(0LL))) || ui___ui_has_flex_child(tree, cid)))) || ((c.kind == ben::String("row")) && (((c.bg.a > static_cast<int64_t>(0LL)) || (c.border.a > static_cast<int64_t>(0LL))) || (node.flex > static_cast<int64_t>(0LL)))));
      if (((!is_stretch_pane) || (c.fixed_h > static_cast<int64_t>(0LL)))) {
        auto ih = ui__ui_intrinsic_h_for_w(tree, cid, cw);
        if (((ih > static_cast<int64_t>(0LL)) && (ih < inner_h))) {
          ch = ih;
        }
      }
      auto cy = (inner_y + ((inner_h - ch) / static_cast<int64_t>(2LL)));
      ui__ui_layout(tree, cid, cx, cy, cw, ch);
      cx = ((cx + cw) + sp);
      i = (i + static_cast<int64_t>(1LL));
    }
  } else {
    if (((((node.kind == ben::String("column")) || (node.kind == ben::String("card"))) || (node.kind == ben::String("panel"))) || (node.kind == ben::String("group")))) {
      int64_t fixed_total = static_cast<int64_t>(0LL);
      int64_t flex_total = static_cast<int64_t>(0LL);
      int64_t in_flow = static_cast<int64_t>(0LL);
      int64_t i = static_cast<int64_t>(0LL);
      while ((i < n)) {
        auto cid = node.children[i];
        auto c = tree.nodes[cid];
        if (((c.kind == ben::String("popup")) || (c.kind == ben::String("sheet")))) {
          i = (i + static_cast<int64_t>(1LL));
          continue;
        }
        in_flow = (in_flow + static_cast<int64_t>(1LL));
        if ((c.flex > static_cast<int64_t>(0LL))) {
          flex_total = (flex_total + c.flex);
        } else {
          auto child_w = inner_w;
          if (((c.fixed_w > static_cast<int64_t>(0LL)) && (c.fixed_w < inner_w))) {
            child_w = c.fixed_w;
          }
          fixed_total = (fixed_total + ui__ui_intrinsic_h_for_w(tree, cid, child_w));
        }
        i = (i + static_cast<int64_t>(1LL));
      }
      int64_t total_gaps = static_cast<int64_t>(0LL);
      if ((in_flow > static_cast<int64_t>(1LL))) {
        total_gaps = (sp * (in_flow - static_cast<int64_t>(1LL)));
      }
      auto rem = ((inner_h - fixed_total) - total_gaps);
      if ((rem < static_cast<int64_t>(0LL))) {
        rem = static_cast<int64_t>(0LL);
      }
      auto cy = inner_y;
      auto max_y = (inner_y + inner_h);
      i = static_cast<int64_t>(0LL);
      while ((i < n)) {
        auto cid = node.children[i];
        auto c = tree.nodes[cid];
        if (((c.kind == ben::String("popup")) || (c.kind == ben::String("sheet")))) {
          ui__ui_layout(tree, cid, x, y, w, h);
          i = (i + static_cast<int64_t>(1LL));
          continue;
        }
        auto cw = inner_w;
        if (((c.fixed_w > static_cast<int64_t>(0LL)) && (c.fixed_w < inner_w))) {
          cw = c.fixed_w;
        }
        auto ch = ui__ui_intrinsic_h_for_w(tree, cid, cw);
        if (((c.flex > static_cast<int64_t>(0LL)) && (flex_total > static_cast<int64_t>(0LL)))) {
          ch = ((rem * c.flex) / flex_total);
        }
        if (((cy + ch) > max_y)) {
          ch = (max_y - cy);
        }
        if ((ch < static_cast<int64_t>(0LL))) {
          ch = static_cast<int64_t>(0LL);
        }
        ui__ui_layout(tree, cid, inner_x, cy, cw, ch);
        cy = ((cy + ch) + sp);
        i = (i + static_cast<int64_t>(1LL));
      }
    } else {
      if ((node.kind == ben::String("scroll"))) {
        int64_t content_h = static_cast<int64_t>(0LL);
        int64_t i = static_cast<int64_t>(0LL);
        while ((i < n)) {
          auto cid = node.children[i];
          auto ch = ui__ui_intrinsic_h_for_w(tree, cid, inner_w);
          content_h = (content_h + ch);
          if (((i + static_cast<int64_t>(1LL)) < n)) {
            content_h = (content_h + sp);
          }
          i = (i + static_cast<int64_t>(1LL));
        }
        auto max_scroll = (content_h - inner_h);
        if ((max_scroll < static_cast<int64_t>(0LL))) {
          max_scroll = static_cast<int64_t>(0LL);
        }
        auto sy = node.value;
        if ((sy < static_cast<int64_t>(0LL))) {
          sy = static_cast<int64_t>(0LL);
        }
        if ((sy > max_scroll)) {
          sy = ben::move(max_scroll);
        }
        auto sn = tree.nodes[node_id];
        sn.value = sy;
        sn.align = content_h;
        tree.nodes.set(node_id, sn);
        auto cy = (inner_y - sy);
        i = static_cast<int64_t>(0LL);
        while ((i < n)) {
          auto cid = node.children[i];
          auto ch = ui__ui_intrinsic_h_for_w(tree, cid, inner_w);
          ui__ui_layout(tree, cid, inner_x, cy, inner_w, ch);
          cy = ((cy + ch) + sp);
          i = (i + static_cast<int64_t>(1LL));
        }
      } else {
        if ((node.kind == ben::String("flow"))) {
          auto row_gap = sp;
          if ((row_gap <= static_cast<int64_t>(0LL))) {
            row_gap = static_cast<int64_t>(10LL);
          }
          auto cy = ben::move(inner_y);
          int64_t row_start = static_cast<int64_t>(0LL);
          while ((row_start < n)) {
            auto cx = inner_x;
            int64_t row_h = static_cast<int64_t>(0LL);
            auto row_end = row_start;
            while ((row_end < n)) {
              auto cid = node.children[row_end];
              auto cw = ui__ui_intrinsic_w(tree, cid);
              if (((cw > inner_w) && (inner_w > static_cast<int64_t>(0LL)))) {
                cw = inner_w;
              }
              if (((row_end > row_start) && ((cx + cw) > (inner_x + inner_w)))) {
                break;
              }
              auto ch = ui__ui_intrinsic_h_for_w(tree, cid, cw);
              if ((ch > row_h)) {
                row_h = ch;
              }
              cx = ((cx + cw) + sp);
              row_end = (row_end + static_cast<int64_t>(1LL));
            }
            cx = inner_x;
            auto j = ben::move(row_start);
            while ((j < row_end)) {
              auto cid = node.children[j];
              auto c = tree.nodes[cid];
              auto cw = ui__ui_intrinsic_w(tree, cid);
              if (((cw > inner_w) && (inner_w > static_cast<int64_t>(0LL)))) {
                cw = inner_w;
              }
              auto ch = ui__ui_intrinsic_h_for_w(tree, cid, cw);
              if (((c.fixed_h == static_cast<int64_t>(0LL)) && ((((c.kind == ben::String("column")) || (c.kind == ben::String("card"))) || (c.kind == ben::String("panel"))) || (c.kind == ben::String("group"))))) {
                ch = row_h;
              }
              ui__ui_layout(tree, cid, cx, cy, cw, ch);
              cx = ((cx + cw) + sp);
              j = (j + static_cast<int64_t>(1LL));
            }
            cy = ((cy + row_h) + row_gap);
            row_start = row_end;
          }
        } else {
          if ((node.kind == ben::String("popup"))) {
            auto px = node.padding;
            auto py = node.spacing;
            auto pw = node.fixed_w;
            if ((pw <= static_cast<int64_t>(0LL))) {
              pw = static_cast<int64_t>(220LL);
            }
            if (((px + pw) > ((x + w) - static_cast<int64_t>(8LL)))) {
              px = (((x + w) - pw) - static_cast<int64_t>(8LL));
            }
            if ((px < static_cast<int64_t>(8LL))) {
              px = static_cast<int64_t>(8LL);
            }
            int64_t i = static_cast<int64_t>(0LL);
            while ((i < n)) {
              auto cid = node.children[i];
              auto ch = ui__ui_intrinsic_h_for_w(tree, cid, pw);
              ui__ui_layout(tree, cid, px, py, pw, ch);
              i = (i + static_cast<int64_t>(1LL));
            }
          } else {
            if ((node.kind == ben::String("center"))) {
              int64_t i = static_cast<int64_t>(0LL);
              while ((i < n)) {
                auto cid = node.children[i];
                auto c = tree.nodes[cid];
                auto cw = inner_w;
                if (((c.fixed_w > static_cast<int64_t>(0LL)) && (c.fixed_w < inner_w))) {
                  cw = c.fixed_w;
                }
                auto ch = inner_h;
                if (((c.fixed_h > static_cast<int64_t>(0LL)) && (c.fixed_h < inner_h))) {
                  ch = c.fixed_h;
                }
                auto cx = (inner_x + ((inner_w - cw) / static_cast<int64_t>(2LL)));
                auto cy = (inner_y + ((inner_h - ch) / static_cast<int64_t>(2LL)));
                ui__ui_layout(tree, cid, cx, cy, cw, ch);
                i = (i + static_cast<int64_t>(1LL));
              }
            } else {
              int64_t i = static_cast<int64_t>(0LL);
              while ((i < n)) {
                auto cid = node.children[i];
                ui__ui_layout(tree, cid, inner_x, inner_y, inner_w, inner_h);
                i = (i + static_cast<int64_t>(1LL));
              }
            }
          }
        }
      }
    }
  }
}

void ui__ui_render_node(int64_t c, const UiTree& tree, int64_t node_id) {
  BEN_TRACE_FN("ui__ui_render_node", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1285);
  BEN_TRACE_LINE(1286);
  auto n = tree.nodes[node_id];
  BEN_TRACE_LINE(1287);
  auto r = n.rect;
  BEN_TRACE_LINE(1288);
  if (((r.w <= static_cast<int64_t>(0LL)) || (r.h <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(1291);
  auto sc = ui_canvas__canvas_scale(c);
  BEN_TRACE_LINE(1292);
  if ((sc > static_cast<int64_t>(0LL))) {
    auto cx0 = (ui_canvas__canvas_clip_x0(c) / sc);
    auto cy0 = (ui_canvas__canvas_clip_y0(c) / sc);
    auto cx1 = (ui_canvas__canvas_clip_x1(c) / sc);
    auto cy1 = (ui_canvas__canvas_clip_y1(c) / sc);
    if (((cx1 > cx0) && (((r.x + r.w) <= cx0) || (r.x >= cx1)))) {
      return;
    }
    if (((cy1 > cy0) && (((r.y + r.h) <= cy0) || (r.y >= cy1)))) {
      return;
    }
  }
  BEN_TRACE_LINE(1303);
  auto is_glass_card = (((((n.kind == ben::String("card")) || (n.kind == ben::String("column"))) && (n.radius >= static_cast<int64_t>(10LL))) && (n.bg.a > static_cast<int64_t>(0LL))) && (n.bg.a < static_cast<int64_t>(250LL)));
  BEN_TRACE_LINE(1304);
  if (is_glass_card) {
    auto is_dark_glass = (tree.theme.bg.r < static_cast<int64_t>(128LL));
    ui__ui_fill_glass(c, r.x, r.y, r.w, r.h, n.radius, n.bg.r, n.bg.g, n.bg.b, n.bg.a, is_dark_glass);
  } else {
    if ((n.bg.a > static_cast<int64_t>(0LL))) {
      ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, n.radius, n.bg.r, n.bg.g, n.bg.b, n.bg.a);
    }
    if ((((n.border.a > static_cast<int64_t>(0LL)) && (n.kind != ben::String("sparkline"))) && (n.kind != ben::String("textfield")))) {
      ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, n.radius, n.border.r, n.border.g, n.border.b, n.border.a);
    }
  }
  BEN_TRACE_LINE(1314);
  if (((n.kind == ben::String("label")) || (n.kind == ben::String("button")))) {
    auto fg_a = n.fg.a;
    if ((!n.enabled)) {
      fg_a = ((fg_a * static_cast<int64_t>(35LL)) / static_cast<int64_t>(100LL));
    }
    auto icon_drawn = false;
    if (ben::str_starts_with(n.text, ben::String("@icon:"))) {
      auto raw_name = ben::ben_slice(n.text, static_cast<int64_t>(6LL), static_cast<int64_t>(n.text.size()));
      auto svg_spec = raw_name;
      if ((raw_name == ben::String("sidebar"))) {
        svg_spec = ben::String("sidebar-show-symbolic|view-left-pane|view-sidetree");
      } else {
        if ((raw_name == ben::String("menu"))) {
          svg_spec = ben::String("overflow-menu-symbolic|application-menu|open-menu-symbolic");
        } else {
          if ((raw_name == ben::String("refresh"))) {
            svg_spec = ben::String("view-refresh-symbolic|view-refresh");
          } else {
            if ((raw_name == ben::String("overview"))) {
              svg_spec = ben::String("zoom-fit-best-symbolic|view-preview|zoom-original-symbolic");
            } else {
              if ((raw_name == ben::String("scanner"))) {
                svg_spec = ben::String("scanner|document-scan|scanner-symbolic");
              } else {
                if ((raw_name == ben::String("network_scanner"))) {
                  svg_spec = ben::String("printer-network|scanner|network-server");
                } else {
                  if ((raw_name == ben::String("help"))) {
                    svg_spec = ben::String("help-about-symbolic|help-about|help-contents");
                  }
                }
              }
            }
          }
        }
      }
      auto isz = r.w;
      if ((r.h < isz)) {
        isz = r.h;
      }
      if (((n.padding > static_cast<int64_t>(0LL)) && (isz > ((n.padding * static_cast<int64_t>(2LL)) + static_cast<int64_t>(8LL))))) {
        isz = (isz - (n.padding * static_cast<int64_t>(2LL)));
      }
      if ((isz > static_cast<int64_t>(64LL))) {
        isz = static_cast<int64_t>(64LL);
      }
      if ((isz < static_cast<int64_t>(12LL))) {
        isz = static_cast<int64_t>(12LL);
      }
      auto ix = (r.x + ((r.w - isz) / static_cast<int64_t>(2LL)));
      auto iy = (r.y + ((r.h - isz) / static_cast<int64_t>(2LL)));
      if (((raw_name != ben::String("graft_app")) && (raw_name != ben::String("combo_arrows")))) {
        icon_drawn = ui__ui_draw_icon(c, svg_spec, ix, iy, isz, n.fg.r, n.fg.g, n.fg.b, fg_a);
      }
    }
    if (icon_drawn) {
      auto _noop = static_cast<int64_t>(0LL);
    } else {
      if ((n.text == ben::String("@icon:sidebar"))) {
        auto ix = (r.x + ((r.w - static_cast<int64_t>(16LL)) / static_cast<int64_t>(2LL)));
        auto iy = (r.y + ((r.h - static_cast<int64_t>(14LL)) / static_cast<int64_t>(2LL)));
        ui__ui_stroke_rect(c, ix, iy, static_cast<int64_t>(16LL), static_cast<int64_t>(14LL), static_cast<int64_t>(2LL), static_cast<int64_t>(220LL), static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(220LL));
        ui__ui_draw_line(c, (ix + static_cast<int64_t>(5LL)), (iy + static_cast<int64_t>(1LL)), (ix + static_cast<int64_t>(5LL)), (iy + static_cast<int64_t>(13LL)), static_cast<int64_t>(220LL), static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(220LL));
        ui__ui_draw_line(c, (ix + static_cast<int64_t>(9LL)), (iy + static_cast<int64_t>(5LL)), (ix + static_cast<int64_t>(12LL)), (iy + static_cast<int64_t>(7LL)), static_cast<int64_t>(220LL), static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(220LL));
        ui__ui_draw_line(c, (ix + static_cast<int64_t>(12LL)), (iy + static_cast<int64_t>(7LL)), (ix + static_cast<int64_t>(9LL)), (iy + static_cast<int64_t>(9LL)), static_cast<int64_t>(220LL), static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(220LL));
      } else {
        if ((n.text == ben::String("@icon:menu"))) {
          auto mx = (r.x + (r.w / static_cast<int64_t>(2LL)));
          auto my = (r.y + (r.h / static_cast<int64_t>(2LL)));
          ui__ui_fill_rect(c, (mx - static_cast<int64_t>(1LL)), (my - static_cast<int64_t>(7LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(220LL), static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(220LL));
          ui__ui_fill_rect(c, (mx - static_cast<int64_t>(1LL)), (my - static_cast<int64_t>(1LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(220LL), static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(220LL));
          ui__ui_fill_rect(c, (mx - static_cast<int64_t>(1LL)), (my + static_cast<int64_t>(5LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(220LL), static_cast<int64_t>(220LL), static_cast<int64_t>(225LL), static_cast<int64_t>(220LL));
        } else {
          if ((n.text == ben::String("@icon:help"))) {
            auto hx = (r.x + ((r.w - static_cast<int64_t>(28LL)) / static_cast<int64_t>(2LL)));
            auto hy = (r.y + ((r.h - static_cast<int64_t>(28LL)) / static_cast<int64_t>(2LL)));
            ui__ui_fill_rect(c, hx, hy, static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(14LL), static_cast<int64_t>(48LL), static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(255LL));
            auto tw = ui__ui_measure_text(ben::String("?"), static_cast<int64_t>(14LL));
            ui__ui_draw_text(c, (hx + ((static_cast<int64_t>(28LL) - tw) / static_cast<int64_t>(2LL))), (hy + static_cast<int64_t>(6LL)), ben::String("?"), static_cast<int64_t>(14LL), false, static_cast<int64_t>(225LL), static_cast<int64_t>(225LL), static_cast<int64_t>(230LL), static_cast<int64_t>(245LL));
          } else {
            if ((n.text == ben::String("@icon:graft_app"))) {
              ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(11LL), static_cast<int64_t>(46LL), static_cast<int64_t>(160LL), static_cast<int64_t>(67LL), static_cast<int64_t>(255LL));
              auto pw = ((r.w * static_cast<int64_t>(42LL)) / static_cast<int64_t>(100LL));
              auto ph = ((r.h * static_cast<int64_t>(64LL)) / static_cast<int64_t>(100LL));
              auto px = (r.x + ((r.w - pw) / static_cast<int64_t>(2LL)));
              auto py = (r.y + ((r.h - ph) / static_cast<int64_t>(2LL)));
              ui__ui_fill_rect(c, px, py, pw, ph, static_cast<int64_t>(4LL), static_cast<int64_t>(248LL), static_cast<int64_t>(250LL), static_cast<int64_t>(248LL), static_cast<int64_t>(255LL));
              auto sx = (r.x + (r.w / static_cast<int64_t>(2LL)));
              auto sy0 = (py + ((ph * static_cast<int64_t>(42LL)) / static_cast<int64_t>(100LL)));
              auto sy1 = (py + ((ph * static_cast<int64_t>(82LL)) / static_cast<int64_t>(100LL)));
              ui__ui_draw_line(c, sx, sy0, sx, sy1, static_cast<int64_t>(46LL), static_cast<int64_t>(160LL), static_cast<int64_t>(67LL), static_cast<int64_t>(255LL));
              ui__ui_draw_line(c, (sx + static_cast<int64_t>(1LL)), sy0, (sx + static_cast<int64_t>(1LL)), sy1, static_cast<int64_t>(46LL), static_cast<int64_t>(160LL), static_cast<int64_t>(67LL), static_cast<int64_t>(255LL));
              ui__ui_fill_rect(c, (sx - static_cast<int64_t>(6LL)), (sy0 - static_cast<int64_t>(3LL)), static_cast<int64_t>(6LL), static_cast<int64_t>(5LL), static_cast<int64_t>(3LL), static_cast<int64_t>(46LL), static_cast<int64_t>(160LL), static_cast<int64_t>(67LL), static_cast<int64_t>(255LL));
              ui__ui_fill_rect(c, (sx + static_cast<int64_t>(1LL)), (sy0 - static_cast<int64_t>(5LL)), static_cast<int64_t>(6LL), static_cast<int64_t>(5LL), static_cast<int64_t>(3LL), static_cast<int64_t>(46LL), static_cast<int64_t>(160LL), static_cast<int64_t>(67LL), static_cast<int64_t>(255LL));
            } else {
              if ((n.text == ben::String("@icon:phone"))) {
                auto px = (r.x + ((r.w - static_cast<int64_t>(14LL)) / static_cast<int64_t>(2LL)));
                auto py = (r.y + ((r.h - static_cast<int64_t>(22LL)) / static_cast<int64_t>(2LL)));
                ui__ui_fill_rect(c, px, py, static_cast<int64_t>(14LL), static_cast<int64_t>(22LL), static_cast<int64_t>(3LL), static_cast<int64_t>(152LL), static_cast<int64_t>(152LL), static_cast<int64_t>(158LL), static_cast<int64_t>(255LL));
                ui__ui_fill_rect(c, (px + static_cast<int64_t>(2LL)), (py + static_cast<int64_t>(3LL)), static_cast<int64_t>(10LL), static_cast<int64_t>(15LL), static_cast<int64_t>(1LL), static_cast<int64_t>(168LL), static_cast<int64_t>(168LL), static_cast<int64_t>(174LL), static_cast<int64_t>(255LL));
              } else {
                if ((n.text == ben::String("@icon:undo"))) {
                  auto ux = (r.x + (r.w / static_cast<int64_t>(2LL)));
                  auto uy = (r.y + (r.h / static_cast<int64_t>(2LL)));
                  ui__ui_draw_line(c, (ux - static_cast<int64_t>(5LL)), (uy - static_cast<int64_t>(2LL)), (ux + static_cast<int64_t>(3LL)), (uy - static_cast<int64_t>(2LL)), n.fg.r, n.fg.g, n.fg.b, n.fg.a);
                  ui__ui_draw_line(c, (ux + static_cast<int64_t>(3LL)), (uy - static_cast<int64_t>(2LL)), (ux + static_cast<int64_t>(5LL)), (uy + static_cast<int64_t>(1LL)), n.fg.r, n.fg.g, n.fg.b, n.fg.a);
                  ui__ui_draw_line(c, (ux + static_cast<int64_t>(5LL)), (uy + static_cast<int64_t>(1LL)), (ux + static_cast<int64_t>(3LL)), (uy + static_cast<int64_t>(4LL)), n.fg.r, n.fg.g, n.fg.b, n.fg.a);
                  ui__ui_draw_line(c, (ux + static_cast<int64_t>(3LL)), (uy + static_cast<int64_t>(4LL)), (ux - static_cast<int64_t>(2LL)), (uy + static_cast<int64_t>(4LL)), n.fg.r, n.fg.g, n.fg.b, n.fg.a);
                  ui__ui_draw_line(c, (ux - static_cast<int64_t>(5LL)), (uy - static_cast<int64_t>(2LL)), (ux - static_cast<int64_t>(2LL)), (uy - static_cast<int64_t>(5LL)), n.fg.r, n.fg.g, n.fg.b, n.fg.a);
                  ui__ui_draw_line(c, (ux - static_cast<int64_t>(5LL)), (uy - static_cast<int64_t>(2LL)), (ux - static_cast<int64_t>(2LL)), (uy + static_cast<int64_t>(1LL)), n.fg.r, n.fg.g, n.fg.b, n.fg.a);
                } else {
                  if ((n.text == ben::String("@icon:combo_arrows"))) {
                    auto ax = (r.x + ((r.w - static_cast<int64_t>(18LL)) / static_cast<int64_t>(2LL)));
                    auto ay = (r.y + ((r.h - static_cast<int64_t>(18LL)) / static_cast<int64_t>(2LL)));
                    ui__ui_fill_rect(c, ax, ay, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(5LL), static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
                    auto cx = (ax + static_cast<int64_t>(9LL));
                    ui__ui_draw_line(c, (cx - static_cast<int64_t>(3LL)), (ay + static_cast<int64_t>(7LL)), cx, (ay + static_cast<int64_t>(4LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
                    ui__ui_draw_line(c, cx, (ay + static_cast<int64_t>(4LL)), (cx + static_cast<int64_t>(3LL)), (ay + static_cast<int64_t>(7LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
                    ui__ui_draw_line(c, (cx - static_cast<int64_t>(3LL)), (ay + static_cast<int64_t>(11LL)), cx, (ay + static_cast<int64_t>(14LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
                    ui__ui_draw_line(c, cx, (ay + static_cast<int64_t>(14LL)), (cx + static_cast<int64_t>(3LL)), (ay + static_cast<int64_t>(11LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
                  } else {
                    if (((n.text == ben::String("@icon:scanner")) || (n.text == ben::String("@icon:network_scanner")))) {
                      auto sz = r.w;
                      if ((r.h < sz)) {
                        sz = r.h;
                      }
                      auto ix = (r.x + ((r.w - sz) / static_cast<int64_t>(2LL)));
                      auto iy = (r.y + ((r.h - sz) / static_cast<int64_t>(2LL)));
                      auto bw = ((sz * static_cast<int64_t>(78LL)) / static_cast<int64_t>(100LL));
                      auto bh = ((sz * static_cast<int64_t>(56LL)) / static_cast<int64_t>(100LL));
                      auto bx = (ix + ((sz - bw) / static_cast<int64_t>(2LL)));
                      auto by = (iy + ((sz - bh) / static_cast<int64_t>(2LL)));
                      ui__ui_fill_rect(c, bx, by, bw, bh, static_cast<int64_t>(4LL), static_cast<int64_t>(72LL), static_cast<int64_t>(78LL), static_cast<int64_t>(90LL), static_cast<int64_t>(255LL));
                      ui__ui_stroke_rect(c, bx, by, bw, bh, static_cast<int64_t>(4LL), static_cast<int64_t>(170LL), static_cast<int64_t>(180LL), static_cast<int64_t>(198LL), static_cast<int64_t>(220LL));
                      ui__ui_fill_rect(c, (bx + static_cast<int64_t>(4LL)), (by + static_cast<int64_t>(4LL)), (bw - static_cast<int64_t>(8LL)), (bh - static_cast<int64_t>(12LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(220LL), static_cast<int64_t>(228LL), static_cast<int64_t>(238LL), static_cast<int64_t>(240LL));
                      auto bar_y = ((by + static_cast<int64_t>(4LL)) + (((bh - static_cast<int64_t>(12LL)) * static_cast<int64_t>(55LL)) / static_cast<int64_t>(100LL)));
                      ui__ui_fill_rect(c, (bx + static_cast<int64_t>(4LL)), bar_y, (bw - static_cast<int64_t>(8LL)), static_cast<int64_t>(3LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
                      ui__ui_fill_rect(c, ((bx + bw) - static_cast<int64_t>(9LL)), ((by + bh) - static_cast<int64_t>(6LL)), static_cast<int64_t>(4LL), static_cast<int64_t>(3LL), static_cast<int64_t>(1LL), static_cast<int64_t>(48LL), static_cast<int64_t>(209LL), static_cast<int64_t>(88LL), static_cast<int64_t>(255LL));
                    } else {
                      if ((n.text == ben::String("@icon:refresh"))) {
                        auto cx = (r.x + (r.w / static_cast<int64_t>(2LL)));
                        auto cy = (r.y + (r.h / static_cast<int64_t>(2LL)));
                        ui__ui_stroke_rect(c, (cx - static_cast<int64_t>(5LL)), (cy - static_cast<int64_t>(5LL)), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(5LL), static_cast<int64_t>(180LL), static_cast<int64_t>(184LL), static_cast<int64_t>(192LL), static_cast<int64_t>(220LL));
                        ui__ui_fill_rect(c, (cx + static_cast<int64_t>(2LL)), (cy - static_cast<int64_t>(6LL)), static_cast<int64_t>(4LL), static_cast<int64_t>(4LL), static_cast<int64_t>(1LL), static_cast<int64_t>(180LL), static_cast<int64_t>(184LL), static_cast<int64_t>(192LL), static_cast<int64_t>(240LL));
                      } else {
                        if ((n.text == ben::String("@icon:overview"))) {
                          auto cx = (r.x + (r.w / static_cast<int64_t>(2LL)));
                          auto cy = (r.y + (r.h / static_cast<int64_t>(2LL)));
                          ui__ui_stroke_rect(c, (cx - static_cast<int64_t>(6LL)), (cy - static_cast<int64_t>(6LL)), static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(5LL), static_cast<int64_t>(180LL), static_cast<int64_t>(184LL), static_cast<int64_t>(192LL), static_cast<int64_t>(220LL));
                          ui__ui_draw_line(c, (cx + static_cast<int64_t>(2LL)), (cy + static_cast<int64_t>(2LL)), (cx + static_cast<int64_t>(6LL)), (cy + static_cast<int64_t>(6LL)), static_cast<int64_t>(180LL), static_cast<int64_t>(184LL), static_cast<int64_t>(192LL), static_cast<int64_t>(230LL));
                        } else {
                          if ((!n.text.empty())) {
                            auto max_tw = (r.w - (n.padding * static_cast<int64_t>(2LL)));
                            auto shown = ui__ui_elide_text(n.text, n.font_size, n.bold, max_tw, n.mono);
                            auto tx = (r.x + n.padding);
                            if ((n.align == static_cast<int64_t>(1LL))) {
                              auto ipk = ui_canvas__measure_text_ink_packed(shown, n.font_size, sc, n.bold, n.mono);
                              auto ink_w = (ipk / static_cast<int64_t>(65536LL));
                              auto ink_min = ((ipk % static_cast<int64_t>(65536LL)) - static_cast<int64_t>(32768LL));
                              tx = ((r.x + ((r.w - ink_w) / static_cast<int64_t>(2LL))) - ink_min);
                            } else {
                              if ((n.align == static_cast<int64_t>(2LL))) {
                                auto tw = ui__ui_measure_text_scaled(shown, n.font_size, sc, n.bold, n.mono);
                                tx = (((r.x + r.w) - tw) - n.padding);
                              }
                            }
                            auto ty = (r.y + ((((r.h * static_cast<int64_t>(100LL)) - (n.font_size * static_cast<int64_t>(96LL))) + static_cast<int64_t>(100LL)) / static_cast<int64_t>(200LL)));
                            if (n.mono) {
                              ui__ui_draw_text_mono(c, tx, ty, shown, n.font_size, n.bold, n.fg.r, n.fg.g, n.fg.b, fg_a);
                            } else {
                              ui__ui_draw_text(c, tx, ty, shown, n.font_size, n.bold, n.fg.r, n.fg.g, n.fg.b, fg_a);
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } else {
    if ((n.kind == ben::String("wrap_label"))) {
      auto wrap_w = (r.w - (n.padding * static_cast<int64_t>(2LL)));
      ben::Array<ben::String> lines = n.cached_lines;
      if (((n.cached_lines_w != wrap_w) || lines.empty())) {
        lines = ui__ui_wrap_lines(n.text, n.font_size, n.bold, wrap_w);
      }
      auto ly = r.y;
      auto line_h = (n.font_size + static_cast<int64_t>(5LL));
      { auto __ben_iter = lines;
      for (const auto& ln : __ben_iter) {
        ui__ui_draw_text(c, (r.x + n.padding), ly, ln, n.font_size, n.bold, n.fg.r, n.fg.g, n.fg.b, n.fg.a);
        ly = (ly + line_h);
      } }
    } else {
      if ((n.kind == ben::String("textfield"))) {
        if ((((n.checked && (n.border.a > static_cast<int64_t>(0LL))) && (r.w > static_cast<int64_t>(4LL))) && (r.h > static_cast<int64_t>(4LL)))) {
          ui__ui_stroke_rect_w(c, r.x, r.y, r.w, r.h, n.radius, static_cast<int64_t>(2LL), n.border.r, n.border.g, n.border.b, n.border.a);
        }
        auto text_x = (r.x + n.padding);
        if ((!n.icon.empty())) {
          auto iy = (r.y + ((r.h - static_cast<int64_t>(14LL)) / static_cast<int64_t>(2LL)));
          if ((tree.theme.bg.r < static_cast<int64_t>(128LL))) {
            ui__ui_draw_icon(c, n.icon, (r.x + static_cast<int64_t>(9LL)), iy, static_cast<int64_t>(14LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(98LL));
          } else {
            ui__ui_draw_icon(c, n.icon, (r.x + static_cast<int64_t>(9LL)), iy, static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(89LL));
          }
          text_x = (r.x + static_cast<int64_t>(28LL));
        }
        auto max_tw = ((r.w - (text_x - r.x)) - static_cast<int64_t>(10LL));
        auto shown = ui__ui_elide_text(n.text, n.font_size, false, max_tw, false);
        auto ty = (r.y + ((r.h - n.font_size) / static_cast<int64_t>(2LL)));
        if ((!shown.empty())) {
          ui__ui_draw_text(c, text_x, ty, shown, n.font_size, false, n.fg.r, n.fg.g, n.fg.b, n.fg.a);
        }
        if ((n.checked && ui__ui_caret_visible())) {
          auto cx = text_x;
          if ((!shown.empty())) {
            cx = ((text_x + ui__ui_measure_text_scaled(shown, n.font_size, sc, false, false)) + static_cast<int64_t>(1LL));
          }
          auto ch = (n.font_size + static_cast<int64_t>(3LL));
          auto cy = (r.y + ((r.h - ch) / static_cast<int64_t>(2LL)));
          ui__ui_fill_rect(c, cx, cy, static_cast<int64_t>(1LL), ch, static_cast<int64_t>(0LL), n.fg.r, n.fg.g, n.fg.b, static_cast<int64_t>(235LL));
        }
      } else {
        if ((n.kind == ben::String("checkbox"))) {
          auto by = (r.y + ((r.h - static_cast<int64_t>(18LL)) / static_cast<int64_t>(2LL)));
          if (n.checked) {
            ui__ui_fill_rect(c, r.x, by, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(5LL), tree.theme.accent.r, tree.theme.accent.g, tree.theme.accent.b, static_cast<int64_t>(255LL));
            auto chk_ok = ui__ui_draw_icon(c, ben::String("checkmark-symbolic|dialog-ok-apply-symbolic|checkmark"), (r.x + static_cast<int64_t>(2LL)), (by + static_cast<int64_t>(2LL)), static_cast<int64_t>(14LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
            if ((!chk_ok)) {
              ui__ui_draw_line(c, (r.x + static_cast<int64_t>(4LL)), (by + static_cast<int64_t>(9LL)), (r.x + static_cast<int64_t>(8LL)), (by + static_cast<int64_t>(13LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
              ui__ui_draw_line(c, (r.x + static_cast<int64_t>(8LL)), (by + static_cast<int64_t>(13LL)), (r.x + static_cast<int64_t>(14LL)), (by + static_cast<int64_t>(5LL)), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
            }
          } else {
            ui__ui_fill_rect(c, r.x, by, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(5LL), static_cast<int64_t>(46LL), static_cast<int64_t>(48LL), static_cast<int64_t>(52LL), static_cast<int64_t>(255LL));
            ui__ui_stroke_rect(c, r.x, by, static_cast<int64_t>(18LL), static_cast<int64_t>(18LL), static_cast<int64_t>(5LL), static_cast<int64_t>(90LL), static_cast<int64_t>(92LL), static_cast<int64_t>(98LL), static_cast<int64_t>(200LL));
          }
          if ((!n.text.empty())) {
            auto ty = (r.y + ((r.h - n.font_size) / static_cast<int64_t>(2LL)));
            ui__ui_draw_text(c, (r.x + static_cast<int64_t>(26LL)), ty, n.text, n.font_size, n.bold, n.fg.r, n.fg.g, n.fg.b, n.fg.a);
          }
        } else {
          if ((n.kind == ben::String("switch"))) {
            auto sy = (r.y + ((r.h - static_cast<int64_t>(20LL)) / static_cast<int64_t>(2LL)));
            if (n.checked) {
              ui__ui_fill_rect(c, r.x, sy, static_cast<int64_t>(36LL), static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), tree.theme.accent.r, tree.theme.accent.g, tree.theme.accent.b, static_cast<int64_t>(255LL));
              ui__ui_fill_shadow(c, (r.x + static_cast<int64_t>(18LL)), (sy + static_cast<int64_t>(2LL)), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(60LL));
              ui__ui_fill_rect(c, (r.x + static_cast<int64_t>(18LL)), (sy + static_cast<int64_t>(2LL)), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
            } else {
              ui__ui_fill_rect(c, r.x, sy, static_cast<int64_t>(36LL), static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(58LL), static_cast<int64_t>(58LL), static_cast<int64_t>(62LL), static_cast<int64_t>(255LL));
              ui__ui_stroke_rect(c, r.x, sy, static_cast<int64_t>(36LL), static_cast<int64_t>(20LL), static_cast<int64_t>(10LL), static_cast<int64_t>(78LL), static_cast<int64_t>(78LL), static_cast<int64_t>(84LL), static_cast<int64_t>(255LL));
              ui__ui_fill_shadow(c, (r.x + static_cast<int64_t>(2LL)), (sy + static_cast<int64_t>(2LL)), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(60LL));
              ui__ui_fill_rect(c, (r.x + static_cast<int64_t>(2LL)), (sy + static_cast<int64_t>(2LL)), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(8LL), static_cast<int64_t>(250LL), static_cast<int64_t>(250LL), static_cast<int64_t>(252LL), static_cast<int64_t>(255LL));
            }
            if ((!n.text.empty())) {
              auto ty = (r.y + ((r.h - n.font_size) / static_cast<int64_t>(2LL)));
              ui__ui_draw_text(c, (r.x + static_cast<int64_t>(44LL)), ty, n.text, n.font_size, n.bold, n.fg.r, n.fg.g, n.fg.b, n.fg.a);
            }
          } else {
            if ((n.kind == ben::String("progress"))) {
              auto pct = n.value;
              if ((pct < static_cast<int64_t>(0LL))) {
                pct = static_cast<int64_t>(0LL);
              }
              if ((pct > static_cast<int64_t>(100LL))) {
                pct = static_cast<int64_t>(100LL);
              }
              auto fw = ((r.w * pct) / static_cast<int64_t>(100LL));
              if ((fw > static_cast<int64_t>(0LL))) {
                ui__ui_fill_rect(c, r.x, r.y, fw, r.h, n.radius, n.fg.r, n.fg.g, n.fg.b, n.fg.a);
              }
            } else {
              if ((n.kind == ben::String("meter"))) {
                auto parts = ben::str_split(n.text, ben::String("|"));
                auto segs_raw = ben::get_idx<0>(parts);
                auto overlay = ben::String("");
                if ((__ben_field_or_len(parts) > static_cast<int64_t>(1LL))) {
                  overlay = ben::get_idx<1>(parts);
                }
                ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, n.radius, n.bg.r, n.bg.g, n.bg.b, n.bg.a);
                auto cur_x = r.x;
                if ((!segs_raw.empty())) {
                  auto segs = ben::str_split(segs_raw, ben::String(";"));
                  { auto __ben_iter = segs;
                  for (const auto& sg : __ben_iter) {
                    if (sg.empty()) {
                      continue;
                    }
                    auto kv = ben::str_split(sg, ben::String(":"));
                    if ((__ben_field_or_len(kv) >= static_cast<int64_t>(2LL))) {
                      auto pct = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(kv))), static_cast<int64_t>(0LL));
                      auto rgb = ben::str_split(ben::get_idx<1>(kv), ben::String(","));
                      if (((pct > static_cast<int64_t>(0LL)) && (__ben_field_or_len(rgb) >= static_cast<int64_t>(3LL)))) {
                        auto sr = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(rgb))), static_cast<int64_t>(80LL));
                        auto sgc = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(rgb))), static_cast<int64_t>(180LL));
                        auto sb = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<2>(rgb))), static_cast<int64_t>(100LL));
                        auto sw = ((r.w * pct) / static_cast<int64_t>(100LL));
                        if ((sw < static_cast<int64_t>(1LL))) {
                          sw = static_cast<int64_t>(1LL);
                        }
                        if (((cur_x + sw) > (r.x + r.w))) {
                          sw = ((r.x + r.w) - cur_x);
                        }
                        if ((sw > static_cast<int64_t>(0LL))) {
                          ui__ui_fill_rect(c, cur_x, r.y, sw, r.h, static_cast<int64_t>(2LL), sr, sgc, sb, static_cast<int64_t>(235LL));
                          cur_x += sw;
                        }
                      }
                    }
                  } }
                }
                if ((!overlay.empty())) {
                  auto tw = ui__ui_measure_text_mono(overlay, n.font_size);
                  auto tx = (((r.x + r.w) - tw) - static_cast<int64_t>(4LL));
                  if ((tx < (r.x + static_cast<int64_t>(4LL)))) {
                    tx = (r.x + static_cast<int64_t>(4LL));
                  }
                  auto ty = ((r.y + ((r.h - n.font_size) / static_cast<int64_t>(2LL))) + static_cast<int64_t>(1LL));
                  if ((cur_x > (tx - static_cast<int64_t>(4LL)))) {
                    ui__ui_fill_rect(c, (tx - static_cast<int64_t>(3LL)), (r.y + static_cast<int64_t>(1LL)), (tw + static_cast<int64_t>(6LL)), (r.h - static_cast<int64_t>(2LL)), static_cast<int64_t>(2LL), static_cast<int64_t>(24LL), static_cast<int64_t>(27LL), static_cast<int64_t>(32LL), static_cast<int64_t>(165LL));
                  }
                  ui__ui_draw_text_mono(c, tx, ty, overlay, n.font_size, false, n.fg.r, n.fg.g, n.fg.b, n.fg.a);
                }
              } else {
                if ((n.kind == ben::String("sparkline"))) {
                  auto mirrored = n.checked;
                  auto mid_y = ((r.y + r.h) - static_cast<int64_t>(1LL));
                  if (mirrored) {
                    mid_y = (r.y + (r.h / static_cast<int64_t>(2LL)));
                  }
                  ui__ui_draw_line(c, r.x, mid_y, (r.x + r.w), mid_y, static_cast<int64_t>(128LL), static_cast<int64_t>(128LL), static_cast<int64_t>(128LL), static_cast<int64_t>(70LL));
                  auto series = ben::str_split(n.text, ben::String("|"));
                  auto max_v = n.value;
                  if ((max_v <= static_cast<int64_t>(0LL))) {
                    max_v = static_cast<int64_t>(1LL);
                    { auto __ben_iter = series;
                    for (const auto& ser : __ben_iter) {
                      if (ser.empty()) {
                        continue;
                      }
                      { auto __ben_iter = ben::str_split(ser, ben::String(","));
                      for (const auto& tok : __ben_iter) {
                        auto v = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(tok)), static_cast<int64_t>(0LL));
                        if ((v > max_v)) {
                          max_v = v;
                        }
                      } }
                    } }
                    max_v = ((max_v * static_cast<int64_t>(115LL)) / static_cast<int64_t>(100LL));
                    if ((max_v < static_cast<int64_t>(1LL))) {
                      max_v = static_cast<int64_t>(1LL);
                    }
                  }
                  auto span = (r.h - static_cast<int64_t>(2LL));
                  if (mirrored) {
                    span = ((r.h / static_cast<int64_t>(2LL)) - static_cast<int64_t>(2LL));
                  }
                  if ((span < static_cast<int64_t>(2LL))) {
                    span = static_cast<int64_t>(2LL);
                  }
                  int64_t si = static_cast<int64_t>(0LL);
                  while ((si < __ben_field_or_len(series))) {
                    auto ser = series[si];
                    if ((!ser.empty())) {
                      auto toks = ben::str_split(ser, ben::String(","));
                      if ((__ben_field_or_len(toks) >= static_cast<int64_t>(2LL))) {
                        auto lr = n.fg.r;
                        auto lg = n.fg.g;
                        auto lb = n.fg.b;
                        if ((si == static_cast<int64_t>(1LL))) {
                          lr = n.border.r;
                          lg = n.border.g;
                          lb = n.border.b;
                        }
                        auto down = (mirrored && (si == static_cast<int64_t>(1LL)));
                        int64_t prev_x = r.x;
                        int64_t prev_y = mid_y;
                        int64_t i = static_cast<int64_t>(0LL);
                        while ((i < __ben_field_or_len(toks))) {
                          auto v = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(toks[i])), static_cast<int64_t>(0LL));
                          if ((v < static_cast<int64_t>(0LL))) {
                            v = static_cast<int64_t>(0LL);
                          }
                          if ((v > max_v)) {
                            v = max_v;
                          }
                          auto px = (r.x + ((i * (r.w - static_cast<int64_t>(1LL))) / (__ben_field_or_len(toks) - static_cast<int64_t>(1LL))));
                          auto dy = ((v * span) / max_v);
                          auto py = (mid_y - dy);
                          if (down) {
                            py = (mid_y + dy);
                          }
                          if ((dy > static_cast<int64_t>(0LL))) {
                            auto bw = (r.w / __ben_field_or_len(toks));
                            if ((bw < static_cast<int64_t>(2LL))) {
                              bw = static_cast<int64_t>(2LL);
                            }
                            if (((px + bw) > (r.x + r.w))) {
                              bw = ((r.x + r.w) - px);
                            }
                            if ((bw > static_cast<int64_t>(0LL))) {
                              if (down) {
                                ui__ui_fill_rect(c, px, mid_y, bw, dy, static_cast<int64_t>(0LL), lr, lg, lb, static_cast<int64_t>(64LL));
                              } else {
                                ui__ui_fill_rect(c, px, py, bw, dy, static_cast<int64_t>(0LL), lr, lg, lb, static_cast<int64_t>(64LL));
                              }
                            }
                          }
                          if ((i > static_cast<int64_t>(0LL))) {
                            ui__ui_draw_line(c, prev_x, prev_y, px, py, lr, lg, lb, static_cast<int64_t>(240LL));
                            ui__ui_draw_line(c, prev_x, (prev_y + static_cast<int64_t>(1LL)), px, (py + static_cast<int64_t>(1LL)), lr, lg, lb, static_cast<int64_t>(180LL));
                          }
                          prev_x = px;
                          prev_y = py;
                          i += static_cast<int64_t>(1LL);
                        }
                      }
                    }
                    si += static_cast<int64_t>(1LL);
                  }
                } else {
                  if ((n.kind == ben::String("image"))) {
                    if ((!n.text.empty())) {
                      ui__ui_draw_image(c, n.text, r.x, r.y, r.w, r.h);
                    }
                  } else {
                    if ((n.kind == ben::String("chrome"))) {
                      auto cy = (r.y + (r.h / static_cast<int64_t>(2LL)));
                      auto mx = (r.x + static_cast<int64_t>(14LL));
                      ui__ui_draw_line(c, (mx - static_cast<int64_t>(5LL)), (cy - static_cast<int64_t>(2LL)), mx, (cy + static_cast<int64_t>(3LL)), static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(230LL));
                      ui__ui_draw_line(c, mx, (cy + static_cast<int64_t>(3LL)), (mx + static_cast<int64_t>(5LL)), (cy - static_cast<int64_t>(2LL)), static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(230LL));
                      auto ux = (r.x + static_cast<int64_t>(38LL));
                      ui__ui_draw_line(c, (ux - static_cast<int64_t>(5LL)), (cy + static_cast<int64_t>(3LL)), ux, (cy - static_cast<int64_t>(2LL)), static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(230LL));
                      ui__ui_draw_line(c, ux, (cy - static_cast<int64_t>(2LL)), (ux + static_cast<int64_t>(5LL)), (cy + static_cast<int64_t>(3LL)), static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(230LL));
                      auto cx = (r.x + static_cast<int64_t>(62LL));
                      ui__ui_draw_line(c, (cx - static_cast<int64_t>(4LL)), (cy - static_cast<int64_t>(4LL)), (cx + static_cast<int64_t>(4LL)), (cy + static_cast<int64_t>(4LL)), static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(230LL));
                      ui__ui_draw_line(c, (cx + static_cast<int64_t>(4LL)), (cy - static_cast<int64_t>(4LL)), (cx - static_cast<int64_t>(4LL)), (cy + static_cast<int64_t>(4LL)), static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(230LL));
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(1650);
  if ((n.kind == ben::String("scroll"))) {
    ui__ui_clip_push(c, r.x, r.y, r.w, r.h);
    auto clip_y0 = r.y;
    auto clip_y1 = (r.y + r.h);
    { auto __ben_iter = n.children;
    for (const auto& cid : __ben_iter) {
      auto cn = tree.nodes[cid];
      auto cr = cn.rect;
      if ((((cr.y + cr.h) >= clip_y0) && (cr.y <= clip_y1))) {
        ui__ui_render_node(c, tree, cid);
      }
    } }
    ui__ui_clip_pop(c);
    auto inner_h = (r.h - (static_cast<int64_t>(2LL) * n.padding));
    auto content_h = n.align;
    if (((content_h > inner_h) && (inner_h > static_cast<int64_t>(20LL)))) {
      auto thumb_h = ((inner_h * inner_h) / content_h);
      if ((thumb_h < static_cast<int64_t>(28LL))) {
        thumb_h = static_cast<int64_t>(28LL);
      }
      auto max_scroll = (content_h - inner_h);
      auto thumb_y = (r.y + static_cast<int64_t>(4LL));
      if ((max_scroll > static_cast<int64_t>(0LL))) {
        thumb_y = ((r.y + static_cast<int64_t>(4LL)) + ((((r.h - static_cast<int64_t>(8LL)) - thumb_h) * n.value) / max_scroll));
      }
      auto mx = ui__ui_mouse_x();
      auto my = ui__ui_mouse_y();
      auto sb_hover = (((((mx >= ((r.x + r.w) - static_cast<int64_t>(20LL))) && (mx <= (r.x + r.w))) && (my >= r.y)) && (my <= (r.y + r.h))) || ui__ui_scrollbar_is_dragging());
      if (sb_hover) {
        ui__ui_fill_rect(c, ((r.x + r.w) - static_cast<int64_t>(15LL)), (r.y + static_cast<int64_t>(2LL)), static_cast<int64_t>(13LL), (r.h - static_cast<int64_t>(4LL)), static_cast<int64_t>(6LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(16LL));
        ui__ui_fill_rect(c, ((r.x + r.w) - static_cast<int64_t>(13LL)), thumb_y, static_cast<int64_t>(9LL), thumb_h, static_cast<int64_t>(5LL), static_cast<int64_t>(196LL), static_cast<int64_t>(200LL), static_cast<int64_t>(212LL), static_cast<int64_t>(215LL));
      } else {
        auto ss = ui__ui_scroll_state();
        int64_t vel_sb = static_cast<int64_t>(0LL);
        int64_t last_sb = static_cast<int64_t>(0LL);
        {
          vel_sb = ben::ffi_read_i64(ss, static_cast<int64_t>(0LL));
          last_sb = ben::ffi_read_i64(ss, static_cast<int64_t>(16LL));
        }
        int64_t sb_a = static_cast<int64_t>(0LL);
        if ((vel_sb != static_cast<int64_t>(0LL))) {
          sb_a = static_cast<int64_t>(145LL);
        } else {
          if ((last_sb > static_cast<int64_t>(0LL))) {
            auto age = (ben::os_monotonic_ms(ben::Unit{}) - last_sb);
            if ((age < static_cast<int64_t>(850LL))) {
              sb_a = static_cast<int64_t>(145LL);
            } else {
              if ((age < static_cast<int64_t>(1250LL))) {
                sb_a = ((static_cast<int64_t>(145LL) * (static_cast<int64_t>(1250LL) - age)) / static_cast<int64_t>(400LL));
              }
            }
          }
        }
        if ((sb_a > static_cast<int64_t>(4LL))) {
          ui__ui_fill_rect(c, ((r.x + r.w) - static_cast<int64_t>(8LL)), thumb_y, static_cast<int64_t>(5LL), thumb_h, static_cast<int64_t>(3LL), static_cast<int64_t>(168LL), static_cast<int64_t>(172LL), static_cast<int64_t>(182LL), sb_a);
        }
      }
    }
  } else {
    if (n.overflow_hidden) {
      ui__ui_clip_push(c, r.x, r.y, r.w, r.h);
      { auto __ben_iter = n.children;
      for (const auto& cid : __ben_iter) {
        ui__ui_render_node(c, tree, cid);
      } }
      ui__ui_clip_pop(c);
    } else {
      { auto __ben_iter = n.children;
      for (const auto& cid : __ben_iter) {
        ui__ui_render_node(c, tree, cid);
      } }
    }
  }
  BEN_TRACE_LINE(1704);
  if (((((!n.action.empty()) && n.enabled) && (n.kind != ben::String("textfield"))) && (n.action != ben::String("window:drag")))) {
    auto pp = ui_anim__press_progress(n.action);
    if ((pp > static_cast<int64_t>(0LL))) {
      auto prad = static_cast<int64_t>(6LL);
      if ((n.radius > static_cast<int64_t>(0LL))) {
        prad = n.radius;
      }
      auto fill_a = ((pp * static_cast<int64_t>(58LL)) / static_cast<int64_t>(1000LL));
      auto rim_a = ((pp * static_cast<int64_t>(105LL)) / static_cast<int64_t>(1000LL));
      if ((fill_a > static_cast<int64_t>(1LL))) {
        ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, prad, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), fill_a);
      }
      if ((rim_a > static_cast<int64_t>(2LL))) {
        ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, prad, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), rim_a);
      }
    }
  }
}

void ui___ui_render_debug_overlay(int64_t c, const UiTree& tree, int64_t node_id, int64_t px, int64_t py, int64_t pw, int64_t ph) {
  BEN_TRACE_FN("ui___ui_render_debug_overlay", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1718);
  BEN_TRACE_LINE(1719);
  auto n = tree.nodes[node_id];
  BEN_TRACE_LINE(1720);
  auto r = n.rect;
  BEN_TRACE_LINE(1721);
  if (((r.w <= static_cast<int64_t>(0LL)) || (r.h <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(1723);
  auto overflow = (((pw > static_cast<int64_t>(0LL)) && (ph > static_cast<int64_t>(0LL))) && ((((r.x < px) || (r.y < py)) || ((r.x + r.w) > (px + pw))) || ((r.y + r.h) > (py + ph))));
  BEN_TRACE_LINE(1724);
  if (overflow) {
    ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(0LL), static_cast<int64_t>(255LL), static_cast<int64_t>(69LL), static_cast<int64_t>(58LL), static_cast<int64_t>(220LL));
  } else {
    ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL), static_cast<int64_t>(90LL));
  }
  BEN_TRACE_LINE(1728);
  if ((((n.padding > static_cast<int64_t>(0LL)) && (r.w > (n.padding * static_cast<int64_t>(2LL)))) && (r.h > (n.padding * static_cast<int64_t>(2LL))))) {
    ui__ui_stroke_rect(c, (r.x + n.padding), (r.y + n.padding), (r.w - (n.padding * static_cast<int64_t>(2LL))), (r.h - (n.padding * static_cast<int64_t>(2LL))), static_cast<int64_t>(0LL), static_cast<int64_t>(48LL), static_cast<int64_t>(209LL), static_cast<int64_t>(88LL), static_cast<int64_t>(70LL));
  }
  BEN_TRACE_LINE(1730);
  auto ix = (r.x + n.padding);
  BEN_TRACE_LINE(1731);
  auto iy = (r.y + n.padding);
  BEN_TRACE_LINE(1732);
  auto iw = (r.w - (n.padding * static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(1733);
  auto ih = (r.h - (n.padding * static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(1734);
  if ((n.kind == ben::String("scroll"))) {
    iw = static_cast<int64_t>(0LL);
    ih = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1737);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    ui___ui_render_debug_overlay(c, tree, cid, ix, iy, iw, ih);
  } }
}

void ui__ui_render_tree(int64_t c, const UiTree& tree, int64_t root_id) {
  BEN_TRACE_FN("ui__ui_render_tree", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1741);
  BEN_TRACE_LINE(1742);
  ui__ui_clip_reset(c);
  BEN_TRACE_LINE(1743);
  vulkan__batch_begin(c);
  BEN_TRACE_LINE(1744);
  ui__ui_render_node(c, tree, root_id);
  BEN_TRACE_LINE(1745);
  auto dbg = ben::or_else(ben::env_get(ben::String("BENUI_DEBUG_LAYOUT")), ben::String(""));
  BEN_TRACE_LINE(1746);
  if ((dbg == ben::String("1"))) {
    ui___ui_render_debug_overlay(c, tree, root_id, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
}

int64_t ui__ui_scroll_value(const UiTree& tree) {
  BEN_TRACE_FN("ui__ui_scroll_value", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1750);
  BEN_TRACE_LINE(1751);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((n.kind == ben::String("scroll"))) {
      return n.value;
    }
  } }
  BEN_TRACE_LINE(1754);
  return static_cast<int64_t>(0LL);
}

void ui___ui_shift_subtree_y(UiTree& tree, int64_t nid, int64_t dy) {
  BEN_TRACE_FN("ui___ui_shift_subtree_y", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1756);
  BEN_TRACE_LINE(1757);
  auto n = tree.nodes[nid];
  BEN_TRACE_LINE(1758);
  n.rect = Rect{n.rect.x, (n.rect.y + dy), n.rect.w, n.rect.h};
  BEN_TRACE_LINE(1759);
  tree.nodes.set(nid, n);
  BEN_TRACE_LINE(1760);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    ui___ui_shift_subtree_y(tree, cid, dy);
  } }
}

int64_t ui__ui_scroll_shift_tree(UiTree& tree, int64_t scroll_id, int64_t new_scroll_y) {
  BEN_TRACE_FN("ui__ui_scroll_shift_tree", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1764);
  BEN_TRACE_LINE(1765);
  if (((scroll_id < static_cast<int64_t>(0LL)) || (scroll_id >= __ben_field_or_len(tree.nodes)))) {
    return new_scroll_y;
  }
  BEN_TRACE_LINE(1767);
  auto n = tree.nodes[scroll_id];
  BEN_TRACE_LINE(1768);
  if ((n.kind != ben::String("scroll"))) {
    return new_scroll_y;
  }
  BEN_TRACE_LINE(1770);
  auto inner_h = (n.rect.h - (static_cast<int64_t>(2LL) * n.padding));
  BEN_TRACE_LINE(1771);
  auto content_h = n.align;
  BEN_TRACE_LINE(1772);
  auto max_scroll = (content_h - inner_h);
  BEN_TRACE_LINE(1773);
  if ((max_scroll < static_cast<int64_t>(0LL))) {
    max_scroll = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1775);
  auto clamped = new_scroll_y;
  BEN_TRACE_LINE(1776);
  if ((clamped < static_cast<int64_t>(0LL))) {
    clamped = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1778);
  if ((clamped > max_scroll)) {
    clamped = ben::move(max_scroll);
  }
  BEN_TRACE_LINE(1780);
  auto old_y = n.value;
  BEN_TRACE_LINE(1781);
  auto delta = (clamped - old_y);
  BEN_TRACE_LINE(1782);
  if ((delta != static_cast<int64_t>(0LL))) {
    n.value = clamped;
    tree.nodes.set(scroll_id, n);
    { auto __ben_iter = n.children;
    for (const auto& cid : __ben_iter) {
      ui___ui_shift_subtree_y(tree, cid, (static_cast<int64_t>(0LL) - delta));
    } }
    auto sr = n.rect;
    int64_t hi = static_cast<int64_t>(0LL);
    while ((hi < __ben_field_or_len(tree.hitboxes))) {
      auto hb = tree.hitboxes[hi];
      if (((((hb.clip.x >= sr.x) && (hb.clip.y >= sr.y)) && ((hb.clip.x + hb.clip.w) <= (sr.x + sr.w))) && ((hb.clip.y + hb.clip.h) <= (sr.y + sr.h)))) {
        hb.rect = Rect{hb.rect.x, (hb.rect.y - delta), hb.rect.w, hb.rect.h};
        tree.hitboxes.set(hi, hb);
      }
      hi += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(1796);
  return clamped;
}

void ui___ui_prepaint_node(UiTree& tree, int64_t nid, int64_t cx0, int64_t cy0, int64_t cx1, int64_t cy1) {
  BEN_TRACE_FN("ui___ui_prepaint_node", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1799);
  BEN_TRACE_LINE(1800);
  auto n = tree.nodes[nid];
  BEN_TRACE_LINE(1801);
  auto r = n.rect;
  BEN_TRACE_LINE(1802);
  if (((n.kind == ben::String("wrap_label")) && (r.w > static_cast<int64_t>(0LL)))) {
    auto wrap_w = (r.w - (n.padding * static_cast<int64_t>(2LL)));
    if ((n.cached_lines_w != wrap_w)) {
      n.cached_lines = ui__ui_wrap_lines(n.text, n.font_size, n.bold, wrap_w);
      n.cached_lines_w = ben::move(wrap_w);
      tree.nodes.set(nid, n);
    }
  }
  BEN_TRACE_LINE(1808);
  if (((((!n.action.empty()) && n.enabled) && (r.w > static_cast<int64_t>(0LL))) && (r.h > static_cast<int64_t>(0LL)))) {
    tree.hitboxes.push_back(Hitbox{r, Rect{cx0, cy0, (cx1 - cx0), (cy1 - cy0)}, n.action, n.radius, n.kind, n.enabled});
  }
  BEN_TRACE_LINE(1810);
  auto ncx0 = cx0;
  BEN_TRACE_LINE(1811);
  auto ncy0 = cy0;
  BEN_TRACE_LINE(1812);
  auto ncx1 = cx1;
  BEN_TRACE_LINE(1813);
  auto ncy1 = cy1;
  BEN_TRACE_LINE(1814);
  if (((n.kind == ben::String("scroll")) || n.overflow_hidden)) {
    if ((r.x > ncx0)) {
      ncx0 = r.x;
    }
    if ((r.y > ncy0)) {
      ncy0 = r.y;
    }
    if (((r.x + r.w) < ncx1)) {
      ncx1 = (r.x + r.w);
    }
    if (((r.y + r.h) < ncy1)) {
      ncy1 = (r.y + r.h);
    }
    if ((ncx1 < ncx0)) {
      ncx1 = ncx0;
    }
    if ((ncy1 < ncy0)) {
      ncy1 = ncy0;
    }
  }
  BEN_TRACE_LINE(1827);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    ui___ui_prepaint_node(tree, cid, ncx0, ncy0, ncx1, ncy1);
  } }
}

void ui__ui_prepaint(UiTree& tree, int64_t root_id, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("ui__ui_prepaint", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1830);
  BEN_TRACE_LINE(1831);
  tree.hitboxes = {};
  BEN_TRACE_LINE(1832);
  if (((root_id >= static_cast<int64_t>(0LL)) && (root_id < __ben_field_or_len(tree.nodes)))) {
    ui___ui_prepaint_node(tree, root_id, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_w, win_h);
  }
}

bool ui__ui_scrollbar_hit(const UiTree& tree, int64_t scroll_id, int64_t mx, int64_t my) {
  BEN_TRACE_FN("ui__ui_scrollbar_hit", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1836);
  BEN_TRACE_LINE(1837);
  if (((scroll_id < static_cast<int64_t>(0LL)) || (scroll_id >= __ben_field_or_len(tree.nodes)))) {
    return false;
  }
  BEN_TRACE_LINE(1839);
  auto n = tree.nodes[scroll_id];
  BEN_TRACE_LINE(1840);
  if ((n.kind != ben::String("scroll"))) {
    return false;
  }
  BEN_TRACE_LINE(1842);
  auto r = n.rect;
  BEN_TRACE_LINE(1843);
  auto inner_h = (r.h - (static_cast<int64_t>(2LL) * n.padding));
  BEN_TRACE_LINE(1844);
  auto content_h = n.align;
  BEN_TRACE_LINE(1845);
  if (((content_h <= inner_h) || (inner_h <= static_cast<int64_t>(20LL)))) {
    return false;
  }
  BEN_TRACE_LINE(1847);
  return ((((mx >= ((r.x + r.w) - static_cast<int64_t>(20LL))) && (mx <= (r.x + r.w))) && (my >= r.y)) && (my <= (r.y + r.h)));
}

int64_t ui__ui_scrollbar_thumb_offset(const UiTree& tree, int64_t scroll_id, int64_t my) {
  BEN_TRACE_FN("ui__ui_scrollbar_thumb_offset", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1849);
  BEN_TRACE_LINE(1850);
  if (((scroll_id < static_cast<int64_t>(0LL)) || (scroll_id >= __ben_field_or_len(tree.nodes)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1852);
  auto n = tree.nodes[scroll_id];
  BEN_TRACE_LINE(1853);
  auto r = n.rect;
  BEN_TRACE_LINE(1854);
  auto inner_h = (r.h - (static_cast<int64_t>(2LL) * n.padding));
  BEN_TRACE_LINE(1855);
  auto content_h = n.align;
  BEN_TRACE_LINE(1856);
  if (((content_h <= inner_h) || (inner_h <= static_cast<int64_t>(20LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1858);
  auto thumb_h = ((inner_h * inner_h) / content_h);
  BEN_TRACE_LINE(1859);
  if ((thumb_h < static_cast<int64_t>(28LL))) {
    thumb_h = static_cast<int64_t>(28LL);
  }
  BEN_TRACE_LINE(1861);
  auto max_scroll = (content_h - inner_h);
  BEN_TRACE_LINE(1862);
  auto thumb_y = (r.y + static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(1863);
  if ((max_scroll > static_cast<int64_t>(0LL))) {
    thumb_y = ((r.y + static_cast<int64_t>(4LL)) + ((((r.h - static_cast<int64_t>(8LL)) - thumb_h) * n.value) / max_scroll));
  }
  BEN_TRACE_LINE(1865);
  if (((my >= thumb_y) && (my <= (thumb_y + thumb_h)))) {
    return (my - thumb_y);
  }
  BEN_TRACE_LINE(1867);
  return (thumb_h / static_cast<int64_t>(2LL));
}

int64_t ui__ui_scrollbar_y_for_mouse(const UiTree& tree, int64_t scroll_id, int64_t my, int64_t grab_off) {
  BEN_TRACE_FN("ui__ui_scrollbar_y_for_mouse", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1869);
  BEN_TRACE_LINE(1870);
  if (((scroll_id < static_cast<int64_t>(0LL)) || (scroll_id >= __ben_field_or_len(tree.nodes)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1872);
  auto n = tree.nodes[scroll_id];
  BEN_TRACE_LINE(1873);
  auto r = n.rect;
  BEN_TRACE_LINE(1874);
  auto inner_h = (r.h - (static_cast<int64_t>(2LL) * n.padding));
  BEN_TRACE_LINE(1875);
  auto content_h = n.align;
  BEN_TRACE_LINE(1876);
  if (((content_h <= inner_h) || (inner_h <= static_cast<int64_t>(20LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1878);
  auto thumb_h = ((inner_h * inner_h) / content_h);
  BEN_TRACE_LINE(1879);
  if ((thumb_h < static_cast<int64_t>(28LL))) {
    thumb_h = static_cast<int64_t>(28LL);
  }
  BEN_TRACE_LINE(1881);
  auto track_h = ((r.h - static_cast<int64_t>(8LL)) - thumb_h);
  BEN_TRACE_LINE(1882);
  if ((track_h <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1884);
  auto max_scroll = (content_h - inner_h);
  BEN_TRACE_LINE(1885);
  auto pos = ((my - grab_off) - (r.y + static_cast<int64_t>(4LL)));
  BEN_TRACE_LINE(1886);
  if ((pos < static_cast<int64_t>(0LL))) {
    pos = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(1888);
  if ((pos > track_h)) {
    pos = track_h;
  }
  BEN_TRACE_LINE(1890);
  return ((pos * max_scroll) / track_h);
}

ben::String ui__ui_hit_test_node(const UiTree& tree, int64_t node_id, int64_t mx, int64_t my, int64_t cx0, int64_t cy0, int64_t cx1, int64_t cy1) {
  BEN_TRACE_FN("ui__ui_hit_test_node", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1893);
  BEN_TRACE_LINE(1894);
  auto n = tree.nodes[node_id];
  BEN_TRACE_LINE(1895);
  auto r = n.rect;
  BEN_TRACE_LINE(1896);
  if (((((mx < cx0) || (mx > cx1)) || (my < cy0)) || (my > cy1))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(1898);
  auto ncx0 = cx0;
  BEN_TRACE_LINE(1899);
  auto ncy0 = cy0;
  BEN_TRACE_LINE(1900);
  auto ncx1 = cx1;
  BEN_TRACE_LINE(1901);
  auto ncy1 = cy1;
  BEN_TRACE_LINE(1902);
  if ((n.kind == ben::String("scroll"))) {
    if ((r.x > ncx0)) {
      ncx0 = r.x;
    }
    if ((r.y > ncy0)) {
      ncy0 = r.y;
    }
    if (((r.x + r.w) < ncx1)) {
      ncx1 = (r.x + r.w);
    }
    if (((r.y + r.h) < ncy1)) {
      ncy1 = (r.y + r.h);
    }
    if (((((mx < ncx0) || (mx > ncx1)) || (my < ncy0)) || (my > ncy1))) {
      return ben::String("");
    }
  }
  BEN_TRACE_LINE(1914);
  auto ci = (__ben_field_or_len(n.children) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1915);
  while ((ci >= static_cast<int64_t>(0LL))) {
    auto hit = ui__ui_hit_test_node(tree, n.children[ci], mx, my, ncx0, ncy0, ncx1, ncy1);
    if ((!hit.empty())) {
      return hit;
    }
    ci -= static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(1920);
  if ((!n.action.empty())) {
    if (((((mx >= r.x) && (mx <= (r.x + r.w))) && (my >= r.y)) && (my <= (r.y + r.h)))) {
      return n.action;
    }
  }
  BEN_TRACE_LINE(1923);
  return ben::String("");
}

ben::String ui__ui_hit_test(const UiTree& tree, int64_t mx, int64_t my) {
  BEN_TRACE_FN("ui__ui_hit_test", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1925);
  BEN_TRACE_LINE(1926);
  if (tree.nodes.empty()) {
    return ben::String("");
  }
  BEN_TRACE_LINE(1928);
  auto r = ben::get_idx<0>(tree.nodes).rect;
  BEN_TRACE_LINE(1929);
  return ui__ui_hit_test_node(tree, static_cast<int64_t>(0LL), mx, my, r.x, r.y, (r.x + r.w), (r.y + r.h));
}

Color ui__ui_rgb(int64_t r, int64_t g, int64_t b) {
  BEN_TRACE_FN("ui__ui_rgb", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1936);
  BEN_TRACE_LINE(1937);
  return ui__color_rgb(r, g, b);
}

ben::String ui__ui_icon_glyph(const ben::String& name) {
  BEN_TRACE_FN("ui__ui_icon_glyph", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1940);
  BEN_TRACE_LINE(1941);
  return [&]() -> ben::String { auto __m = (name); if (__m == ben::String("application-menu")) { return ben::String("☰");
} else if (__m == ben::String("view-refresh")) { return ben::String("↻");
} else if (__m == ben::String("media-playback-pause")) { return ben::String("⏸");
} else if (__m == ben::String("media-playback-start")) { return ben::String("▶");
} else if (__m == ben::String("help-about")) { return ben::String("?");
} else if (__m == ben::String("window-close")) { return ben::String("✕");
} else if (__m == ben::String("go-down")) { return ben::String("▾");
} else if (__m == ben::String("go-next")) { return ben::String("▸");
} else if (__m == ben::String("edit-find")) { return ben::String("⌕");
} else if (__m == ben::String("configure")) { return ben::String("⚙");
} else if (__m == ben::String("process-stop")) { return ben::String("✕");
} else if (__m == ben::String("document-properties")) { return ben::String("i");
} else { return ben::String("");
} }();
}

El ui__ui_Row(int64_t spacing, int64_t pad, int64_t height, int64_t width, int64_t flex, int64_t radius, bool has_bg, const Color& bg, const ben::String& action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Row", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1985);
  BEN_TRACE_LINE(1986);
  return El{ben::String("row"), {}, {}, {}, action, spacing, pad, width, height, flex, radius, {}, {}, {}, {}, {}, {}, {}, {}, {}, has_bg, bg, {}, {}, {}, {}, children};
}

El ui__ui_Column(int64_t spacing, int64_t pad, int64_t width, int64_t height, int64_t flex, bool has_bg, const Color& bg, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Column", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1988);
  BEN_TRACE_LINE(1989);
  return El{ben::String("column"), {}, {}, {}, {}, spacing, pad, width, height, flex, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, has_bg, bg, {}, {}, {}, {}, children};
}

El ui__ui_Scroll(int64_t scroll_y, int64_t pad, int64_t spacing, int64_t flex, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Scroll", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1991);
  BEN_TRACE_LINE(1992);
  return El{ben::String("scroll"), {}, {}, {}, {}, spacing, pad, {}, {}, flex, {}, {}, scroll_y, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, children};
}

El ui__ui_Flow(int64_t spacing, int64_t pad, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Flow", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1994);
  BEN_TRACE_LINE(1995);
  return El{ben::String("flow"), {}, {}, {}, {}, spacing, pad, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, children};
}

El ui__ui_Card(int64_t pad, int64_t spacing, int64_t width, int64_t height, int64_t flex, int64_t radius, const Color& bg, const Color& border, const ben::String& action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Card", "/home/ben/src/benos/benlang/stdlib/ui.ben", 1997);
  BEN_TRACE_LINE(1998);
  return El{ben::String("card"), {}, {}, {}, action, spacing, pad, width, height, flex, radius, {}, {}, {}, {}, {}, {}, {}, {}, {}, true, bg, {}, {}, true, border, children};
}

El ui__ui_Image(const ben::String& path, int64_t width, int64_t height, int64_t flex, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_Image", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2000);
  BEN_TRACE_LINE(2001);
  return El{ben::String("image"), path, {}, {}, action, {}, {}, width, height, flex, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_Group(int64_t pad, int64_t spacing, int64_t radius, const Color& bg, const Color& border, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Group", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2003);
  BEN_TRACE_LINE(2004);
  return El{ben::String("group"), {}, {}, {}, {}, spacing, pad, {}, {}, {}, radius, {}, {}, {}, {}, {}, {}, {}, {}, {}, true, bg, {}, {}, true, border, children};
}

El ui__ui_Sheet(const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Sheet", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2006);
  BEN_TRACE_LINE(2007);
  return El{ben::String("sheet"), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, children};
}

El ui__ui_Popup(int64_t x, int64_t y, int64_t width, const ben::String& dismiss_action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Popup", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2009);
  BEN_TRACE_LINE(2010);
  return El{ben::String("popup"), {}, {}, {}, dismiss_action, y, x, width, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, children};
}

El ui__ui_ToolBar(int64_t height, int64_t pad, int64_t spacing, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_ToolBar", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2013);
  BEN_TRACE_LINE(2014);
  auto t = ui__breeze_theme();
  BEN_TRACE_LINE(2015);
  return El{ben::String("row"), {}, {}, {}, {}, spacing, pad, {}, height, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, true, t.panel, {}, {}, {}, {}, children};
}

El ui__ui_ToolButton(const ben::String& text, const ben::String& action, bool checked, int64_t width, int64_t height) {
  BEN_TRACE_FN("ui__ui_ToolButton", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2017);
  BEN_TRACE_LINE(2018);
  auto t = ui__breeze_theme();
  BEN_TRACE_LINE(2019);
  auto bg = Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
  BEN_TRACE_LINE(2020);
  auto has_bg = false;
  BEN_TRACE_LINE(2021);
  if (checked) {
    bg = Color{t.accent.r, t.accent.g, t.accent.b, static_cast<int64_t>(70LL)};
    has_bg = true;
  }
  BEN_TRACE_LINE(2024);
  return El{ben::String("button"), text, {}, {}, action, {}, static_cast<int64_t>(8LL), width, height, {}, static_cast<int64_t>(4LL), static_cast<int64_t>(12LL), {}, {}, {}, {}, {}, checked, {}, {}, has_bg, ben::move(bg), true, t.text, {}, {}, {}};
}

El ui__ui_ComboBox(const ben::String& text, const ben::String& action, int64_t width, int64_t height) {
  BEN_TRACE_FN("ui__ui_ComboBox", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2026);
  BEN_TRACE_LINE(2027);
  auto t = ui__breeze_theme();
  BEN_TRACE_LINE(2028);
  return El{ben::String("button"), (ben::to_str(text) + ben::String(" ⌄")), {}, {}, action, {}, static_cast<int64_t>(10LL), width, height, {}, (height / static_cast<int64_t>(2LL)), static_cast<int64_t>(12LL), {}, {}, {}, {}, {}, {}, {}, {}, true, t.panel, true, t.text, true, t.border, {}};
}

El ui__ui_Menu(int64_t x, int64_t y, int64_t width, const ben::String& dismiss_action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ui_Menu", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2030);
  BEN_TRACE_LINE(2032);
  auto glass_bg = Color{static_cast<int64_t>(28LL), static_cast<int64_t>(30LL), static_cast<int64_t>(36LL), static_cast<int64_t>(218LL)};
  BEN_TRACE_LINE(2033);
  auto glass_rim = Color{static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(44LL)};
  BEN_TRACE_LINE(2034);
  auto panel = El{ben::String("card"), {}, {}, {}, {}, static_cast<int64_t>(2LL), static_cast<int64_t>(6LL), width, {}, {}, static_cast<int64_t>(12LL), {}, {}, {}, {}, {}, {}, {}, {}, {}, true, ben::move(glass_bg), {}, {}, true, ben::move(glass_rim), children};
  BEN_TRACE_LINE(2035);
  return El{ben::String("popup"), {}, {}, {}, dismiss_action, y, x, width, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, [&]() { auto _v0 = ben::move(panel); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()};
}

El ui__ui_ChromeButtons() {
  BEN_TRACE_FN("ui__ui_ChromeButtons", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2038);
  BEN_TRACE_LINE(2039);
  auto fg = Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(220LL)};
  BEN_TRACE_LINE(2040);
  auto trans = Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
  BEN_TRACE_LINE(2041);
  return ui__ui_Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(78LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(El{ben::String("button"), ben::String("@icon:window-minimize-symbolic|go-down-symbolic"), {}, {}, ben::String("window:minimize"), {}, static_cast<int64_t>(4LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), {}, static_cast<int64_t>(11LL), {}, {}, {}, {}, {}, {}, {}, true, {}, true, trans, true, fg, {}, {}, {}}, El{ben::String("button"), ben::String("@icon:window-maximize-symbolic|go-up-symbolic"), {}, {}, ben::String("window:maximize"), {}, static_cast<int64_t>(4LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), {}, static_cast<int64_t>(11LL), {}, {}, {}, {}, {}, {}, {}, true, {}, true, trans, true, fg, {}, {}, {}}, El{ben::String("button"), ben::String("@icon:window-close-symbolic|window-close"), {}, {}, ben::String("window:close"), {}, static_cast<int64_t>(4LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), {}, static_cast<int64_t>(11LL), {}, {}, {}, {}, {}, {}, {}, true, {}, true, trans, true, fg, {}, {}, {}}));
}

El ui__ui_MenuItem(const ben::String& text, const ben::String& action, bool checked) {
  BEN_TRACE_FN("ui__ui_MenuItem", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2047);
  BEN_TRACE_LINE(2048);
  auto t = ui__breeze_theme();
  BEN_TRACE_LINE(2049);
  auto label = (ben::String("  ") + ben::to_str(text));
  BEN_TRACE_LINE(2050);
  if (checked) {
    label = (ben::String("✓ ") + ben::to_str(text));
  }
  BEN_TRACE_LINE(2052);
  auto trans = Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
  BEN_TRACE_LINE(2053);
  return El{ben::String("button"), ben::move(label), {}, {}, action, {}, static_cast<int64_t>(10LL), {}, static_cast<int64_t>(28LL), {}, static_cast<int64_t>(7LL), static_cast<int64_t>(12LL), {}, {}, {}, (-static_cast<int64_t>(1LL)), {}, {}, true, {}, true, ben::move(trans), true, t.text, {}, {}, {}};
}

El ui__ui_MenuSeparator() {
  BEN_TRACE_FN("ui__ui_MenuSeparator", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2055);
  BEN_TRACE_LINE(2056);
  return El{ben::String("divider"), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_TabButton(const ben::String& text, const ben::String& action, bool checked, int64_t width) {
  BEN_TRACE_FN("ui__ui_TabButton", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2058);
  BEN_TRACE_LINE(2059);
  auto t = ui__breeze_theme();
  BEN_TRACE_LINE(2060);
  auto bg = t.bg;
  BEN_TRACE_LINE(2061);
  if (checked) {
    bg = t.panel;
  }
  BEN_TRACE_LINE(2063);
  return El{ben::String("button"), text, {}, {}, action, {}, static_cast<int64_t>(10LL), width, static_cast<int64_t>(28LL), {}, static_cast<int64_t>(4LL), static_cast<int64_t>(12LL), {}, checked, {}, {}, {}, checked, {}, {}, true, ben::move(bg), true, t.text, {}, {}, {}};
}

int64_t ui__ui_listview_first_row(int64_t scroll_y, int64_t row_h) {
  BEN_TRACE_FN("ui__ui_listview_first_row", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2066);
  BEN_TRACE_LINE(2067);
  if (((row_h <= static_cast<int64_t>(0LL)) || (scroll_y <= static_cast<int64_t>(0LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(2069);
  return (scroll_y / row_h);
}

int64_t ui__ui_listview_last_row(int64_t scroll_y, int64_t viewport_h, int64_t row_h, int64_t total_count) {
  BEN_TRACE_FN("ui__ui_listview_last_row", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2071);
  BEN_TRACE_LINE(2072);
  if (((row_h <= static_cast<int64_t>(0LL)) || (total_count <= static_cast<int64_t>(0LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(2074);
  auto first = ui__ui_listview_first_row(scroll_y, row_h);
  BEN_TRACE_LINE(2075);
  auto last = ((first + (viewport_h / row_h)) + static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(2076);
  if ((last > total_count)) {
    last = total_count;
  }
  BEN_TRACE_LINE(2078);
  return last;
}

El ui__ui_listview_top_spacer(int64_t first_row, int64_t row_h) {
  BEN_TRACE_FN("ui__ui_listview_top_spacer", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2080);
  BEN_TRACE_LINE(2081);
  auto h = (first_row * row_h);
  BEN_TRACE_LINE(2082);
  return El{ben::String("row"), {}, {}, {}, {}, {}, {}, {}, ben::move(h), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_listview_bottom_spacer(int64_t last_row, int64_t total_count, int64_t row_h) {
  BEN_TRACE_FN("ui__ui_listview_bottom_spacer", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2084);
  BEN_TRACE_LINE(2085);
  auto rem = (total_count - last_row);
  BEN_TRACE_LINE(2086);
  auto h = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(2087);
  if ((rem > static_cast<int64_t>(0LL))) {
    h = (rem * row_h);
  }
  BEN_TRACE_LINE(2089);
  return El{ben::String("row"), {}, {}, {}, {}, {}, {}, {}, h, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_Label(const ben::String& text, int64_t size, bool bold, bool mono, int64_t width, int64_t height, int64_t flex, int64_t align, const Color& fg, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_Label", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2091);
  BEN_TRACE_LINE(2092);
  return El{ben::String("label"), text, {}, {}, action, {}, {}, width, height, flex, {}, size, {}, bold, mono, align, {}, {}, {}, {}, {}, {}, true, fg, {}, {}, {}};
}

El ui__ui_WrapLabel(const ben::String& text, int64_t size, bool bold, const Color& fg) {
  BEN_TRACE_FN("ui__ui_WrapLabel", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2094);
  BEN_TRACE_LINE(2095);
  return El{ben::String("wrap_label"), text, {}, {}, {}, {}, {}, {}, {}, {}, {}, size, {}, bold, {}, {}, {}, {}, {}, {}, {}, {}, true, fg, {}, {}, {}};
}

El ui__ui_Icon(const ben::String& name, int64_t width, int64_t height, const Color& fg, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_Icon", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2097);
  BEN_TRACE_LINE(2098);
  return El{ben::String("label"), (ben::String("@icon:") + ben::to_str(name)), {}, {}, action, {}, {}, width, height, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, true, fg, {}, {}, {}};
}

El ui__ui_Button(const ben::String& text, int64_t width, int64_t height, int64_t pad, int64_t radius, int64_t size, bool bold, bool primary, bool enabled, bool has_bg, const Color& bg, bool has_fg, const Color& fg, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_Button", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2100);
  BEN_TRACE_LINE(2101);
  return El{ben::String("button"), text, {}, {}, action, {}, pad, width, height, {}, radius, size, {}, bold, {}, {}, {}, primary, enabled, {}, has_bg, bg, has_fg, fg, {}, {}, {}};
}

El ui__ui_Switch(const ben::String& label, bool checked, int64_t width, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_Switch", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2103);
  BEN_TRACE_LINE(2104);
  return El{ben::String("switch"), label, {}, {}, action, {}, {}, width, {}, {}, {}, {}, {}, {}, {}, {}, checked, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_Checkbox(const ben::String& label, bool checked, int64_t width, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_Checkbox", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2106);
  BEN_TRACE_LINE(2107);
  return El{ben::String("checkbox"), label, {}, {}, action, {}, {}, width, {}, {}, {}, {}, {}, {}, {}, {}, checked, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_TextField(const ben::String& text, const ben::String& placeholder, bool focused, int64_t width, const ben::String& action, const ben::String& icon, int64_t flex) {
  BEN_TRACE_FN("ui__ui_TextField", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2109);
  BEN_TRACE_LINE(2110);
  return El{ben::String("textfield"), text, placeholder, icon, action, {}, {}, width, {}, flex, {}, {}, {}, {}, {}, {}, {}, {}, {}, focused, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_Progress(int64_t value, int64_t height) {
  BEN_TRACE_FN("ui__ui_Progress", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2112);
  BEN_TRACE_LINE(2113);
  return El{ben::String("progress"), {}, {}, {}, {}, {}, {}, {}, height, {}, {}, {}, value, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_MeterBar(const ben::String& spec, int64_t height, int64_t flex, int64_t size, const Color& bg, const Color& fg) {
  BEN_TRACE_FN("ui__ui_MeterBar", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2115);
  BEN_TRACE_LINE(2116);
  return El{ben::String("meter"), spec, {}, {}, {}, {}, {}, {}, height, flex, {}, size, {}, {}, {}, {}, {}, {}, {}, {}, true, bg, true, fg, {}, {}, {}};
}

El ui__ui_Sparkline(const ben::String& series, int64_t height, int64_t max_val, bool mirrored, const Color& fg, const Color& fg2) {
  BEN_TRACE_FN("ui__ui_Sparkline", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2118);
  BEN_TRACE_LINE(2119);
  return El{ben::String("sparkline"), series, {}, {}, {}, {}, {}, {}, height, {}, {}, {}, max_val, {}, {}, {}, mirrored, {}, {}, {}, {}, {}, true, fg, true, fg2, {}};
}

El ui__ui_Spacer(int64_t flex) {
  BEN_TRACE_FN("ui__ui_Spacer", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2121);
  BEN_TRACE_LINE(2122);
  return El{ben::String("spacer"), {}, {}, {}, {}, {}, {}, {}, {}, flex, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

El ui__ui_Divider() {
  BEN_TRACE_FN("ui__ui_Divider", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2124);
  BEN_TRACE_LINE(2125);
  return El{ben::String("divider"), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

int64_t ui__ui_mount(UiTree& t, const El& el) {
  BEN_TRACE_FN("ui__ui_mount", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2128);
  BEN_TRACE_LINE(2129);
  int64_t id = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(2130);
  if ((el.kind == ben::String("row"))) {
    id = ui__ui_row(t, el.spacing, el.pad, el.height, el.flex);
    if ((el.width > static_cast<int64_t>(0LL))) {
      auto n = t.nodes[id];
      n.fixed_w = el.width;
      t.nodes.set(id, n);
    }
    if (el.has_bg) {
      ui__ui_set_bg(t, id, el.bg);
    }
    if ((el.radius > static_cast<int64_t>(0LL))) {
      ui__ui_set_radius(t, id, el.radius);
    }
    if ((!el.action.empty())) {
      ui__ui_set_action(t, id, el.action);
    }
    { auto __ben_iter = el.children;
    for (const auto& c : __ben_iter) {
      auto cid = ui__ui_mount(t, c);
      ui__ui_append(t, id, cid);
    } }
  } else {
    if ((el.kind == ben::String("column"))) {
      id = ui__ui_column(t, el.spacing, el.pad, el.width, el.flex);
      if ((el.height > static_cast<int64_t>(0LL))) {
        auto n = t.nodes[id];
        n.fixed_h = el.height;
        t.nodes.set(id, n);
      }
      if (el.has_bg) {
        ui__ui_set_bg(t, id, el.bg);
      }
      { auto __ben_iter = el.children;
      for (const auto& c : __ben_iter) {
        auto cid = ui__ui_mount(t, c);
        ui__ui_append(t, id, cid);
      } }
    } else {
      if ((el.kind == ben::String("scroll"))) {
        id = ui__ui_scroll(t, el.value, el.pad, el.spacing, el.flex);
        { auto __ben_iter = el.children;
        for (const auto& c : __ben_iter) {
          auto cid = ui__ui_mount(t, c);
          ui__ui_append(t, id, cid);
        } }
      } else {
        if ((el.kind == ben::String("flow"))) {
          id = ui__ui_flow(t, el.spacing, el.pad);
          { auto __ben_iter = el.children;
          for (const auto& c : __ben_iter) {
            auto cid = ui__ui_mount(t, c);
            ui__ui_append(t, id, cid);
          } }
        } else {
          if ((el.kind == ben::String("card"))) {
            id = ui__ui_card(t, el.pad, el.spacing, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), el.radius);
            if ((((el.width > static_cast<int64_t>(0LL)) || (el.height > static_cast<int64_t>(0LL))) || (el.flex > static_cast<int64_t>(0LL)))) {
              auto n = t.nodes[id];
              if ((el.width > static_cast<int64_t>(0LL))) {
                n.fixed_w = el.width;
              }
              if ((el.height > static_cast<int64_t>(0LL))) {
                n.fixed_h = el.height;
              }
              if ((el.flex > static_cast<int64_t>(0LL))) {
                n.flex = el.flex;
              }
              t.nodes.set(id, n);
            }
            if (el.has_bg) {
              ui__ui_set_bg(t, id, el.bg);
            }
            if (el.has_border) {
              ui__ui_set_border(t, id, el.border);
            }
            if ((!el.action.empty())) {
              ui__ui_set_action(t, id, el.action);
            }
            { auto __ben_iter = el.children;
            for (const auto& c : __ben_iter) {
              auto cid = ui__ui_mount(t, c);
              ui__ui_append(t, id, cid);
            } }
          } else {
            if ((el.kind == ben::String("group"))) {
              id = ui__ui_card(t, el.pad, el.spacing, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), el.radius);
              if (el.has_bg) {
                ui__ui_set_bg(t, id, el.bg);
              }
              if (el.has_border) {
                ui__ui_set_border(t, id, el.border);
              }
              int64_t i = static_cast<int64_t>(0LL);
              while ((i < __ben_field_or_len(el.children))) {
                if ((i > static_cast<int64_t>(0LL))) {
                  ui__ui_append(t, id, ui__ui_divider(t, false));
                }
                auto cid = ui__ui_mount(t, el.children[i]);
                ui__ui_append(t, id, cid);
                i = (i + static_cast<int64_t>(1LL));
              }
            } else {
              if ((el.kind == ben::String("sheet"))) {
                id = ui__ui_sheet_backdrop(t);
                { auto __ben_iter = el.children;
                for (const auto& c : __ben_iter) {
                  auto cid = ui__ui_mount(t, c);
                  ui__ui_append(t, id, cid);
                } }
              } else {
                if ((el.kind == ben::String("popup"))) {
                  id = ui__ui_add_node(t, ben::String("popup"), ben::String(""), el.width, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), el.pad, el.spacing, static_cast<int64_t>(0LL));
                  ui__ui_set_action(t, id, el.action);
                  { auto __ben_iter = el.children;
                  for (const auto& c : __ben_iter) {
                    auto cid = ui__ui_mount(t, c);
                    ui__ui_append(t, id, cid);
                  } }
                } else {
                  if ((el.kind == ben::String("label"))) {
                    id = ui__ui_label(t, el.text, el.width, el.height, el.flex);
                    ui__ui_set_font(t, id, el.size, el.bold);
                    if (el.mono) {
                      auto n = t.nodes[id];
                      n.mono = true;
                      t.nodes.set(id, n);
                    }
                    if (el.has_fg) {
                      ui__ui_set_fg(t, id, el.fg);
                    }
                    if ((el.align != static_cast<int64_t>(0LL))) {
                      ui__ui_set_align(t, id, el.align);
                    }
                    if ((!el.action.empty())) {
                      ui__ui_set_action(t, id, el.action);
                    }
                  } else {
                    if ((el.kind == ben::String("wrap_label"))) {
                      id = ui__ui_wrap_label(t, el.text, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                      ui__ui_set_font(t, id, el.size, el.bold);
                      if (el.has_fg) {
                        ui__ui_set_fg(t, id, el.fg);
                      }
                    } else {
                      if ((el.kind == ben::String("button"))) {
                        id = ui__ui_pill_button(t, el.text, el.width, el.height, el.primary, el.enabled, el.action);
                        auto n = t.nodes[id];
                        if ((el.pad >= static_cast<int64_t>(0LL))) {
                          n.padding = el.pad;
                        }
                        if ((el.radius > static_cast<int64_t>(0LL))) {
                          n.radius = el.radius;
                        }
                        if ((el.align < static_cast<int64_t>(0LL))) {
                          n.align = static_cast<int64_t>(0LL);
                        } else {
                          if ((el.align > static_cast<int64_t>(0LL))) {
                            n.align = el.align;
                          }
                        }
                        t.nodes.set(id, n);
                        if (el.has_bg) {
                          ui__ui_set_bg(t, id, el.bg);
                        }
                        if (el.has_fg) {
                          ui__ui_set_fg(t, id, el.fg);
                        }
                        if (el.has_border) {
                          ui__ui_set_border(t, id, el.border);
                        }
                        if ((el.size > static_cast<int64_t>(0LL))) {
                          ui__ui_set_font(t, id, el.size, el.bold);
                        } else {
                          ui__ui_set_font(t, id, static_cast<int64_t>(13LL), el.bold);
                        }
                      } else {
                        if ((el.kind == ben::String("switch"))) {
                          id = ui__ui_switch(t, el.text, el.checked, el.width, el.action);
                        } else {
                          if ((el.kind == ben::String("checkbox"))) {
                            id = ui__ui_checkbox(t, el.text, el.checked, el.action);
                            if ((el.width > static_cast<int64_t>(0LL))) {
                              auto n = t.nodes[id];
                              n.fixed_w = el.width;
                              t.nodes.set(id, n);
                            }
                          } else {
                            if ((el.kind == ben::String("textfield"))) {
                              id = ui__ui_textfield(t, el.text, el.placeholder, el.focused, el.action, el.icon);
                              auto n = t.nodes[id];
                              if ((el.flex > static_cast<int64_t>(0LL))) {
                                n.flex = el.flex;
                                n.fixed_w = static_cast<int64_t>(0LL);
                              } else {
                                if ((el.width > static_cast<int64_t>(0LL))) {
                                  n.fixed_w = el.width;
                                }
                              }
                              if ((el.height > static_cast<int64_t>(0LL))) {
                                n.fixed_h = el.height;
                                n.radius = (el.height / static_cast<int64_t>(2LL));
                              }
                              t.nodes.set(id, n);
                            } else {
                              if ((el.kind == ben::String("progress"))) {
                                id = ui__ui_progress(t, el.value, el.height);
                              } else {
                                if ((el.kind == ben::String("meter"))) {
                                  id = ui__ui_add_node(t, ben::String("meter"), el.text, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                                  auto n = t.nodes[id];
                                  n.fixed_h = el.height;
                                  n.flex = el.flex;
                                  n.radius = static_cast<int64_t>(3LL);
                                  n.font_size = el.size;
                                  n.bg = el.bg;
                                  n.fg = el.fg;
                                  t.nodes.set(id, n);
                                } else {
                                  if ((el.kind == ben::String("sparkline"))) {
                                    id = ui__ui_add_node(t, ben::String("sparkline"), el.text, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                                    auto n = t.nodes[id];
                                    n.fixed_h = el.height;
                                    n.flex = static_cast<int64_t>(1LL);
                                    n.value = el.value;
                                    n.checked = el.checked;
                                    n.fg = el.fg;
                                    n.border = el.border;
                                    t.nodes.set(id, n);
                                  } else {
                                    if ((el.kind == ben::String("spacer"))) {
                                      id = ui__ui_spacer(t, el.flex);
                                    } else {
                                      if ((el.kind == ben::String("divider"))) {
                                        id = ui__ui_divider(t, false);
                                      } else {
                                        if ((el.kind == ben::String("image"))) {
                                          id = ui__ui_add_node(t, ben::String("image"), el.text, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
                                          auto n = t.nodes[id];
                                          n.fixed_w = el.width;
                                          n.fixed_h = el.height;
                                          n.flex = el.flex;
                                          n.action = el.action;
                                          t.nodes.set(id, n);
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(2304);
  return id;
}

UiTree ui__ui_build_themed(const El& root_el, const Theme& theme, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("ui__ui_build_themed", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2307);
  BEN_TRACE_LINE(2308);
  auto t = ui__ui_tree_new(theme);
  BEN_TRACE_LINE(2309);
  auto root_id = ui__ui_mount(t, root_el);
  BEN_TRACE_LINE(2310);
  ui__ui_layout(t, root_id, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), win_w, win_h);
  BEN_TRACE_LINE(2311);
  ui__ui_prepaint(t, root_id, win_w, win_h);
  BEN_TRACE_LINE(2312);
  return t;
}

UiTree ui__ui_build(const El& root_el, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("ui__ui_build", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2314);
  BEN_TRACE_LINE(2315);
  return ui__ui_build_themed(root_el, ui__breeze_theme(), win_w, win_h);
}

void ui___ui_render_menu_item_lit(int64_t c, const UiTree& tree, int64_t node_id) {
  BEN_TRACE_FN("ui___ui_render_menu_item_lit", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2319);
  BEN_TRACE_LINE(2320);
  auto n = tree.nodes[node_id];
  BEN_TRACE_LINE(2321);
  auto r = n.rect;
  BEN_TRACE_LINE(2322);
  auto rad = static_cast<int64_t>(9LL);
  BEN_TRACE_LINE(2323);
  if ((n.radius > static_cast<int64_t>(0LL))) {
    rad = n.radius;
  }
  BEN_TRACE_LINE(2325);
  if ((tree.theme.bg.r < static_cast<int64_t>(128LL))) {
    ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, rad, static_cast<int64_t>(10LL), static_cast<int64_t>(132LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  } else {
    ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, rad, static_cast<int64_t>(0LL), static_cast<int64_t>(122LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  }
  BEN_TRACE_LINE(2329);
  { auto __ben_iter = n.children;
  for (const auto& cid : __ben_iter) {
    auto cn = tree.nodes[cid];
    auto cr = cn.rect;
    if ((((cr.w <= static_cast<int64_t>(0LL)) || (cr.h <= static_cast<int64_t>(0LL))) || cn.text.empty())) {
      continue;
    }
    if (ben::str_starts_with(cn.text, ben::String("@icon:"))) {
      auto raw_name = ben::ben_slice(cn.text, static_cast<int64_t>(6LL), static_cast<int64_t>(cn.text.size()));
      auto isz = cr.w;
      if ((cr.h < isz)) {
        isz = cr.h;
      }
      if ((isz > static_cast<int64_t>(16LL))) {
        isz = static_cast<int64_t>(16LL);
      }
      if ((isz < static_cast<int64_t>(10LL))) {
        isz = static_cast<int64_t>(10LL);
      }
      auto ix = (cr.x + ((cr.w - isz) / static_cast<int64_t>(2LL)));
      auto iy = (cr.y + ((cr.h - isz) / static_cast<int64_t>(2LL)));
      (void)(ui__ui_draw_icon(c, raw_name, ix, iy, isz, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)));
    } else {
      auto sc_m = ui_canvas__canvas_scale(c);
      auto max_tw = (cr.w - (cn.padding * static_cast<int64_t>(2LL)));
      auto shown = ui__ui_elide_text(cn.text, cn.font_size, cn.bold, max_tw, cn.mono);
      auto tx = (cr.x + cn.padding);
      if ((cn.align == static_cast<int64_t>(1LL))) {
        auto ipk = ui_canvas__measure_text_ink_packed(shown, cn.font_size, sc_m, cn.bold, cn.mono);
        auto ink_w = (ipk / static_cast<int64_t>(65536LL));
        auto ink_min = ((ipk % static_cast<int64_t>(65536LL)) - static_cast<int64_t>(32768LL));
        tx = ((cr.x + ((cr.w - ink_w) / static_cast<int64_t>(2LL))) - ink_min);
      } else {
        if ((cn.align == static_cast<int64_t>(2LL))) {
          auto tw = ui__ui_measure_text_scaled(shown, cn.font_size, sc_m, cn.bold, cn.mono);
          tx = (((cr.x + cr.w) - tw) - cn.padding);
        }
      }
      auto ty = (cr.y + ((((cr.h * static_cast<int64_t>(100LL)) - (cn.font_size * static_cast<int64_t>(96LL))) + static_cast<int64_t>(100LL)) / static_cast<int64_t>(200LL)));
      ui__ui_draw_text(c, tx, ty, shown, cn.font_size, cn.bold, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
    }
  } }
}

void ui__ui_render_tree_hovered(int64_t c, const UiTree& tree, const ben::String& hovered_action) {
  BEN_TRACE_FN("ui__ui_render_tree_hovered", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2364);
  BEN_TRACE_LINE(2365);
  ui__ui_render_tree(c, tree, static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(2366);
  if (((((hovered_action.empty() || (hovered_action == ben::String("window:drag"))) || (hovered_action == ben::String("menu:close"))) || (hovered_action == ben::String("popup:close"))) || (hovered_action == ben::String("sheet:backdrop")))) {
    return;
  }
  BEN_TRACE_LINE(2368);
  if ((!tree.hitboxes.empty())) {
    int64_t hi = (__ben_field_or_len(tree.hitboxes) - static_cast<int64_t>(1LL));
    while ((hi >= static_cast<int64_t>(0LL))) {
      auto hb = tree.hitboxes[hi];
      if (((((hb.action == hovered_action) && hb.enabled) && (hb.rect.w > static_cast<int64_t>(0LL))) && (hb.rect.h > static_cast<int64_t>(0LL)))) {
        if ((hb.kind == ben::String("textfield"))) {
          return;
        }
        auto r = hb.rect;
        auto rad = static_cast<int64_t>(6LL);
        if ((hb.radius > static_cast<int64_t>(0LL))) {
          rad = hb.radius;
        }
        ui__ui_clip_push(c, hb.clip.x, hb.clip.y, hb.clip.w, hb.clip.h);
        auto menu_lit = false;
        if ((((hb.kind == ben::String("row")) && (hb.radius >= static_cast<int64_t>(8LL))) && (hb.radius <= static_cast<int64_t>(10LL)))) {
          int64_t ni = (__ben_field_or_len(tree.nodes) - static_cast<int64_t>(1LL));
          while ((ni >= static_cast<int64_t>(0LL))) {
            auto nd = tree.nodes[ni];
            if ((((((((nd.kind == ben::String("row")) && (nd.action == hovered_action)) && (nd.bg.a == static_cast<int64_t>(0LL))) && (nd.rect.x == r.x)) && (nd.rect.y == r.y)) && (nd.rect.w == r.w)) && (nd.rect.h == r.h))) {
              ui___ui_render_menu_item_lit(c, tree, ni);
              menu_lit = true;
              break;
            }
            ni -= static_cast<int64_t>(1LL);
          }
        }
        if ((!menu_lit)) {
          if ((hovered_action == ben::String("window:close"))) {
            ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, rad, static_cast<int64_t>(218LL), static_cast<int64_t>(68LL), static_cast<int64_t>(83LL), static_cast<int64_t>(195LL));
          } else {
            ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, rad, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(20LL));
          }
        }
        ui__ui_clip_pop(c);
        return;
      }
      hi -= static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(2399);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if (((((n.action == hovered_action) && n.enabled) && (n.rect.w > static_cast<int64_t>(0LL))) && (n.rect.h > static_cast<int64_t>(0LL)))) {
      if ((n.kind == ben::String("textfield"))) {
        break;
      }
      auto r = n.rect;
      auto rad = static_cast<int64_t>(6LL);
      if ((n.radius > static_cast<int64_t>(0LL))) {
        rad = n.radius;
      }
      if (((((n.kind == ben::String("row")) && (n.bg.a == static_cast<int64_t>(0LL))) && (n.radius >= static_cast<int64_t>(8LL))) && (n.radius <= static_cast<int64_t>(10LL)))) {
        ui___ui_render_menu_item_lit(c, tree, n.id);
      } else {
        if ((hovered_action == ben::String("window:close"))) {
          ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, rad, static_cast<int64_t>(218LL), static_cast<int64_t>(68LL), static_cast<int64_t>(83LL), static_cast<int64_t>(195LL));
        } else {
          ui__ui_fill_rect(c, r.x, r.y, r.w, r.h, rad, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(20LL));
        }
      }
      break;
    }
  } }
}

SignalBool ui__signal_bool(bool init) {
  BEN_TRACE_FN("ui__signal_bool", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2421);
  BEN_TRACE_LINE(2422);
  return SignalBool{init, static_cast<int64_t>(1LL)};
}

bool ui__signal_set_bool(SignalBool& s, bool v) {
  BEN_TRACE_FN("ui__signal_set_bool", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2424);
  BEN_TRACE_LINE(2425);
  if ((s.value != v)) {
    s.value = v;
    s.version = (s.version + static_cast<int64_t>(1LL));
    return true;
  }
  BEN_TRACE_LINE(2429);
  return false;
}

ben::String ui__ui_render_tui(const UiTree& tree, int64_t cols, int64_t rows) {
  BEN_TRACE_FN("ui__ui_render_tui", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2433);
  BEN_TRACE_LINE(2434);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(2435);
  out.push_back(ben::String("x1b[2Jx1b[H"));
  BEN_TRACE_LINE(2436);
  int64_t row = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(2437);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((row > rows)) {
      break;
    }
    if (((n.kind == ben::String("label")) || (n.kind == ben::String("wrap_label")))) {
      if ((!n.text.empty())) {
        out.push_back((ben::String("x1b[") + ben::to_str(row) + ben::String(";2H") + ben::to_str(n.text)));
        row += static_cast<int64_t>(1LL);
      }
    } else {
      if (((n.kind == ben::String("button")) || (n.kind == ben::String("pill_button")))) {
        out.push_back((ben::String("x1b[") + ben::to_str(row) + ben::String(";2H[ ") + ben::to_str(n.text) + ben::String(" ]")));
        row += static_cast<int64_t>(1LL);
      } else {
        if ((n.kind == ben::String("checkbox"))) {
          auto mark = ben::String(" ");
          if (n.checked) {
            mark = ben::String("x");
          }
          out.push_back((ben::String("x1b[") + ben::to_str(row) + ben::String(";2H[") + ben::to_str(mark) + ben::String("] ") + ben::to_str(n.text)));
          row += static_cast<int64_t>(1LL);
        } else {
          if ((n.kind == ben::String("switch"))) {
            auto st = ben::String("OFF");
            if (n.checked) {
              st = ben::String("ON");
            }
            out.push_back((ben::String("x1b[") + ben::to_str(row) + ben::String(";2H(") + ben::to_str(st) + ben::String(") ") + ben::to_str(n.text)));
            row += static_cast<int64_t>(1LL);
          } else {
            if ((n.kind == ben::String("progress"))) {
              auto filled = (n.value / static_cast<int64_t>(5LL));
              if ((filled < static_cast<int64_t>(0LL))) {
                filled = static_cast<int64_t>(0LL);
              }
              if ((filled > static_cast<int64_t>(20LL))) {
                filled = static_cast<int64_t>(20LL);
              }
              auto bar = ben::String("");
              int64_t bi = static_cast<int64_t>(0LL);
              while ((bi < static_cast<int64_t>(20LL))) {
                if ((bi < filled)) {
                  bar += ben::String("#");
                } else {
                  bar += ben::String("-");
                }
                bi += static_cast<int64_t>(1LL);
              }
              out.push_back((ben::String("x1b[") + ben::to_str(row) + ben::String(";2H[") + ben::to_str(bar) + ben::String("] ") + ben::to_str(n.value) + ben::String("%")));
              row += static_cast<int64_t>(1LL);
            } else {
              if ((n.kind == ben::String("divider"))) {
                out.push_back((ben::String("x1b[") + ben::to_str(row) + ben::String(";2H----------------------------------------")));
                row += static_cast<int64_t>(1LL);
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(2478);
  return string__join(out, ben::String(""));
}

ben::String ui__ui_render_html(const UiTree& tree, const ben::String& title) {
  BEN_TRACE_FN("ui__ui_render_html", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2482);
  BEN_TRACE_LINE(2483);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(2484);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    auto r = n.rect;
    if (((n.kind == ben::String("label")) || (n.kind == ben::String("wrap_label")))) {
      items.push_back((ben::String("<div class=\"ben-label\" style=\"position:absolute;left:") + ben::to_str(r.x) + ben::String("px;top:") + ben::to_str(r.y) + ben::String("px;width:") + ben::to_str(r.w) + ben::String("px;height:") + ben::to_str(r.h) + ben::String("px\">") + ben::to_str(n.text) + ben::String("</div>")));
    } else {
      if (((n.kind == ben::String("button")) || (n.kind == ben::String("pill_button")))) {
        items.push_back((ben::String("<button class=\"ben-btn\" data-action=\"") + ben::to_str(n.action) + ben::String("\" style=\"position:absolute;left:") + ben::to_str(r.x) + ben::String("px;top:") + ben::to_str(r.y) + ben::String("px;width:") + ben::to_str(r.w) + ben::String("px;height:") + ben::to_str(r.h) + ben::String("px\">") + ben::to_str(n.text) + ben::String("</button>")));
      } else {
        if (((n.kind == ben::String("checkbox")) || (n.kind == ben::String("switch")))) {
          auto chk = ben::String("");
          if (n.checked) {
            chk = ben::String(" checked");
          }
          items.push_back((ben::String("<label style=\"position:absolute;left:") + ben::to_str(r.x) + ben::String("px;top:") + ben::to_str(r.y) + ben::String("px\"><input type=\"checkbox\"") + ben::to_str(chk) + ben::String(" data-action=\"") + ben::to_str(n.action) + ben::String("\"> ") + ben::to_str(n.text) + ben::String("</label>")));
        } else {
          if ((n.kind == ben::String("progress"))) {
            items.push_back((ben::String("<progress value=\"") + ben::to_str(n.value) + ben::String("\" max=\"100\" style=\"position:absolute;left:") + ben::to_str(r.x) + ben::String("px;top:") + ben::to_str(r.y) + ben::String("px;width:") + ben::to_str(r.w) + ben::String("px;height:") + ben::to_str(r.h) + ben::String("px\"></progress>")));
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(2497);
  auto body = string__join(items, ben::String("\n"));
  BEN_TRACE_LINE(2498);
  return (ben::String("<!doctype html><html><head><meta charset=\"utf-8\"><title>") + ben::to_str(title) + ben::String("</title><style>body{background:#1b1e23;color:#eff0f1;font-family:system-ui,sans-serif;margin:0;position:relative}</style></head><body>\n") + ben::to_str(body) + ben::String("\n</body></html>"));
}

ben::String ui__ui_dump_layout_json(const UiTree& tree) {
  BEN_TRACE_FN("ui__ui_dump_layout_json", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2500);
  BEN_TRACE_LINE(2501);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(2502);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    auto r = n.rect;
    items.push_back((ben::String("{\"id\":") + ben::to_str(n.id) + ben::String(",\"kind\":\"") + ben::to_str(n.kind) + ben::String("\",\"x\":") + ben::to_str(r.x) + ben::String(",\"y\":") + ben::to_str(r.y) + ben::String(",\"w\":") + ben::to_str(r.w) + ben::String(",\"h\":") + ben::to_str(r.h) + ben::String(",\"action\":\"") + ben::to_str(n.action) + ben::String("\"}")));
  } }
  BEN_TRACE_LINE(2505);
  return (ben::String("[") + ben::to_str(string__join(items, ben::String(","))) + ben::String("]"));
}

Color ui__rgb(int64_t r, int64_t g, int64_t b) {
  BEN_TRACE_FN("ui__rgb", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2508);
  BEN_TRACE_LINE(2508);
  return ui__color_rgb(r, g, b);
}

Color ui__rgba(int64_t r, int64_t g, int64_t b, int64_t a) {
  BEN_TRACE_FN("ui__rgba", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2509);
  BEN_TRACE_LINE(2509);
  return Color{r, g, b, a};
}

El ui__Row(int64_t spacing, int64_t pad, int64_t height, int64_t width, int64_t flex, int64_t radius, bool has_bg, const Color& bg, const ben::String& action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Row", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2510);
  BEN_TRACE_LINE(2510);
  return ui__ui_Row(spacing, pad, height, width, flex, radius, has_bg, bg, action, children);
}

El ui__Column(int64_t spacing, int64_t pad, int64_t width, int64_t height, int64_t flex, bool has_bg, const Color& bg, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Column", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2511);
  BEN_TRACE_LINE(2511);
  return ui__ui_Column(spacing, pad, width, height, flex, has_bg, bg, children);
}

El ui__Center(int64_t pad, int64_t spacing, int64_t flex, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Center", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2512);
  BEN_TRACE_LINE(2512);
  return ui__ui_Column(spacing, pad, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), flex, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, children);
}

El ui__Scroll(int64_t scroll_y, int64_t pad, int64_t spacing, int64_t flex, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Scroll", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2513);
  BEN_TRACE_LINE(2513);
  return ui__ui_Scroll(scroll_y, pad, spacing, flex, children);
}

El ui__ScrollView(int64_t scroll_y, int64_t pad, int64_t spacing, int64_t flex, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ScrollView", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2514);
  BEN_TRACE_LINE(2514);
  return ui__ui_Scroll(scroll_y, pad, spacing, flex, children);
}

El ui__Flow(int64_t spacing, int64_t pad, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Flow", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2515);
  BEN_TRACE_LINE(2515);
  return ui__ui_Flow(spacing, pad, children);
}

El ui__Card(int64_t pad, int64_t spacing, int64_t width, int64_t height, int64_t flex, int64_t radius, const Color& bg, const Color& border, const ben::String& action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Card", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2516);
  BEN_TRACE_LINE(2516);
  return ui__ui_Card(pad, spacing, width, height, flex, radius, bg, border, action, children);
}

El ui__Image(const ben::String& path, int64_t width, int64_t height, int64_t flex, const ben::String& action) {
  BEN_TRACE_FN("ui__Image", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2517);
  BEN_TRACE_LINE(2517);
  return ui__ui_Image(path, width, height, flex, action);
}

El ui__Group(int64_t pad, int64_t spacing, int64_t radius, const Color& bg, const Color& border, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Group", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2518);
  BEN_TRACE_LINE(2518);
  return ui__ui_Group(pad, spacing, radius, bg, border, children);
}

El ui__Sheet(const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Sheet", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2519);
  BEN_TRACE_LINE(2519);
  return ui__ui_Sheet(children);
}

El ui__Popup(int64_t x, int64_t y, int64_t width, const ben::String& dismiss_action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Popup", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2520);
  BEN_TRACE_LINE(2520);
  return ui__ui_Popup(x, y, width, dismiss_action, children);
}

El ui__ToolBar(int64_t height, int64_t pad, int64_t spacing, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__ToolBar", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2521);
  BEN_TRACE_LINE(2521);
  return ui__ui_ToolBar(height, pad, spacing, children);
}

El ui__ToolButton(const ben::String& text, const ben::String& action, bool checked, int64_t width, int64_t height) {
  BEN_TRACE_FN("ui__ToolButton", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2522);
  BEN_TRACE_LINE(2522);
  return ui__ui_ToolButton(text, action, checked, width, height);
}

El ui__ComboBox(const ben::String& text, const ben::String& action, int64_t width, int64_t height) {
  BEN_TRACE_FN("ui__ComboBox", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2523);
  BEN_TRACE_LINE(2523);
  return ui__ui_ComboBox(text, action, width, height);
}

El ui__Menu(int64_t x, int64_t y, int64_t width, const ben::String& dismiss_action, const ben::Array<El>& children) {
  BEN_TRACE_FN("ui__Menu", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2524);
  BEN_TRACE_LINE(2524);
  return ui__ui_Menu(x, y, width, dismiss_action, children);
}

El ui__ChromeButtons() {
  BEN_TRACE_FN("ui__ChromeButtons", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2525);
  BEN_TRACE_LINE(2525);
  return ui__ui_ChromeButtons();
}

El ui__MenuItem(const ben::String& text, const ben::String& action, bool checked) {
  BEN_TRACE_FN("ui__MenuItem", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2526);
  BEN_TRACE_LINE(2526);
  return ui__ui_MenuItem(text, action, checked);
}

El ui__MenuSeparator() {
  BEN_TRACE_FN("ui__MenuSeparator", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2527);
  BEN_TRACE_LINE(2527);
  return ui__ui_MenuSeparator();
}

El ui__TabButton(const ben::String& text, const ben::String& action, bool checked, int64_t width) {
  BEN_TRACE_FN("ui__TabButton", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2528);
  BEN_TRACE_LINE(2528);
  return ui__ui_TabButton(text, action, checked, width);
}

El ui__Label(const ben::String& text, int64_t size, bool bold, bool mono, int64_t width, int64_t height, int64_t flex, int64_t align, const Color& fg, const ben::String& action) {
  BEN_TRACE_FN("ui__Label", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2529);
  BEN_TRACE_LINE(2529);
  return ui__ui_Label(text, size, bold, mono, width, height, flex, align, fg, action);
}

El ui__WrapLabel(const ben::String& text, int64_t size, bool bold, const Color& fg) {
  BEN_TRACE_FN("ui__WrapLabel", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2530);
  BEN_TRACE_LINE(2530);
  return ui__ui_WrapLabel(text, size, bold, fg);
}

El ui__Icon(const ben::String& name, int64_t width, int64_t height, const Color& fg, const ben::String& action) {
  BEN_TRACE_FN("ui__Icon", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2531);
  BEN_TRACE_LINE(2531);
  return ui__ui_Icon(name, width, height, fg, action);
}

El ui__Button(const ben::String& text, int64_t width, int64_t height, int64_t pad, int64_t radius, int64_t size, bool bold, bool primary, bool enabled, bool has_bg, const Color& bg, bool has_fg, const Color& fg, const ben::String& action) {
  BEN_TRACE_FN("ui__Button", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2532);
  BEN_TRACE_LINE(2532);
  return ui__ui_Button(text, width, height, pad, radius, size, bold, primary, enabled, has_bg, bg, has_fg, fg, action);
}

El ui__Switch(const ben::String& label, bool checked, int64_t width, const ben::String& action) {
  BEN_TRACE_FN("ui__Switch", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2533);
  BEN_TRACE_LINE(2533);
  return ui__ui_Switch(label, checked, width, action);
}

El ui__Checkbox(const ben::String& label, bool checked, int64_t width, const ben::String& action) {
  BEN_TRACE_FN("ui__Checkbox", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2534);
  BEN_TRACE_LINE(2534);
  return ui__ui_Checkbox(label, checked, width, action);
}

El ui__TextField(const ben::String& text, const ben::String& placeholder, bool focused, int64_t width, const ben::String& action, const ben::String& icon, int64_t flex) {
  BEN_TRACE_FN("ui__TextField", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2535);
  BEN_TRACE_LINE(2535);
  return ui__ui_TextField(text, placeholder, focused, width, action, icon, flex);
}

El ui__Progress(int64_t value, int64_t height) {
  BEN_TRACE_FN("ui__Progress", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2536);
  BEN_TRACE_LINE(2536);
  return ui__ui_Progress(value, height);
}

El ui__MeterBar(const ben::String& spec, int64_t height, int64_t flex, int64_t size, const Color& bg, const Color& fg) {
  BEN_TRACE_FN("ui__MeterBar", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2537);
  BEN_TRACE_LINE(2537);
  return ui__ui_MeterBar(spec, height, flex, size, bg, fg);
}

El ui__Sparkline(const ben::String& series, int64_t height, int64_t max_val, bool mirrored, const Color& fg, const Color& fg2) {
  BEN_TRACE_FN("ui__Sparkline", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2538);
  BEN_TRACE_LINE(2538);
  return ui__ui_Sparkline(series, height, max_val, mirrored, fg, fg2);
}

El ui__ui_WebView(const ben::String& url, const ben::String& html, const ben::String& title, const ben::String& engine, int64_t scroll_y, int64_t flex, bool dark, bool show_bar, const ben::String& action) {
  BEN_TRACE_FN("ui__ui_WebView", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2539);
  BEN_TRACE_LINE(2540);
  auto bg_c = Color{static_cast<int64_t>(250LL), static_cast<int64_t>(251LL), static_cast<int64_t>(253LL), static_cast<int64_t>(255LL)};
  BEN_TRACE_LINE(2541);
  auto bdr_c = Color{static_cast<int64_t>(214LL), static_cast<int64_t>(218LL), static_cast<int64_t>(226LL), static_cast<int64_t>(255LL)};
  BEN_TRACE_LINE(2542);
  auto bar_bg = Color{static_cast<int64_t>(238LL), static_cast<int64_t>(241LL), static_cast<int64_t>(246LL), static_cast<int64_t>(255LL)};
  BEN_TRACE_LINE(2543);
  auto fg_hi = Color{static_cast<int64_t>(24LL), static_cast<int64_t>(28LL), static_cast<int64_t>(36LL), static_cast<int64_t>(255LL)};
  BEN_TRACE_LINE(2544);
  auto fg_lo = Color{static_cast<int64_t>(92LL), static_cast<int64_t>(100LL), static_cast<int64_t>(114LL), static_cast<int64_t>(255LL)};
  BEN_TRACE_LINE(2545);
  auto link_c = Color{static_cast<int64_t>(37LL), static_cast<int64_t>(99LL), static_cast<int64_t>(235LL), static_cast<int64_t>(255LL)};
  BEN_TRACE_LINE(2546);
  auto code_bg = Color{static_cast<int64_t>(234LL), static_cast<int64_t>(238LL), static_cast<int64_t>(244LL), static_cast<int64_t>(255LL)};
  BEN_TRACE_LINE(2547);
  if (dark) {
    bg_c = Color{static_cast<int64_t>(22LL), static_cast<int64_t>(24LL), static_cast<int64_t>(29LL), static_cast<int64_t>(255LL)};
    bdr_c = Color{static_cast<int64_t>(52LL), static_cast<int64_t>(56LL), static_cast<int64_t>(66LL), static_cast<int64_t>(255LL)};
    bar_bg = Color{static_cast<int64_t>(30LL), static_cast<int64_t>(33LL), static_cast<int64_t>(40LL), static_cast<int64_t>(255LL)};
    fg_hi = Color{static_cast<int64_t>(238LL), static_cast<int64_t>(240LL), static_cast<int64_t>(246LL), static_cast<int64_t>(255LL)};
    fg_lo = Color{static_cast<int64_t>(162LL), static_cast<int64_t>(168LL), static_cast<int64_t>(182LL), static_cast<int64_t>(255LL)};
    link_c = Color{static_cast<int64_t>(96LL), static_cast<int64_t>(165LL), static_cast<int64_t>(250LL), static_cast<int64_t>(255LL)};
    code_bg = Color{static_cast<int64_t>(14LL), static_cast<int64_t>(16LL), static_cast<int64_t>(20LL), static_cast<int64_t>(255LL)};
  }
  BEN_TRACE_LINE(2555);
  ben::Array<El> body_items;
  BEN_TRACE_LINE(2556);
  auto blocks = webview__webview_parse_blocks(html);
  BEN_TRACE_LINE(2557);
  if (blocks.empty()) {
    auto fallback_txt = ben::String("Empty WebView");
    if ((!title.empty())) {
      fallback_txt = title;
    } else {
      if ((!url.empty())) {
        fallback_txt = url;
      }
    }
    body_items.push_back(ui__ui_Label(fallback_txt, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg_lo, ben::String("")));
  } else {
    { auto __ben_iter = blocks;
    for (const auto& blk : __ben_iter) {
      if ((blk.kind == ben::String("h1"))) {
        body_items.push_back(ui__ui_Label(blk.text, static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg_hi, ben::String("")));
      } else {
        if ((blk.kind == ben::String("h2"))) {
          body_items.push_back(ui__ui_Label(blk.text, static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg_hi, ben::String("")));
        } else {
          if ((blk.kind == ben::String("h3"))) {
            body_items.push_back(ui__ui_Label(blk.text, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg_hi, ben::String("")));
          } else {
            if ((blk.kind == ben::String("code"))) {
              body_items.push_back(ui__ui_Card(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), code_bg, bdr_c, ben::String(""), [&]() { auto _v0 = ui__ui_Label(blk.text, static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), fg_hi, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
            } else {
              if ((blk.kind == ben::String("quote"))) {
                body_items.push_back(ui__ui_Card(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), bar_bg, link_c, ben::String(""), [&]() { auto _v0 = ui__ui_WrapLabel(blk.text, static_cast<int64_t>(12LL), false, fg_lo); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
              } else {
                if ((blk.kind == ben::String("li"))) {
                  body_items.push_back(ui__ui_WrapLabel((ben::String("• ") + ben::to_str(blk.text)), static_cast<int64_t>(13LL), false, fg_hi));
                } else {
                  if ((blk.kind == ben::String("hr"))) {
                    body_items.push_back(El{ben::String("divider"), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}});
                  } else {
                    if ((!blk.href.empty())) {
                      body_items.push_back(ui__ui_Label((ben::to_str(blk.text) + ben::String("  (") + ben::to_str(blk.href) + ben::String(")")), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), link_c, (ben::to_str(action) + ben::String(":") + ben::to_str(blk.href))));
                    } else {
                      body_items.push_back(ui__ui_WrapLabel(blk.text, static_cast<int64_t>(13LL), false, fg_hi));
                    }
                  }
                }
              }
            }
          }
        }
      }
    } }
  }
  BEN_TRACE_LINE(2589);
  ben::Array<El> top_ch;
  BEN_TRACE_LINE(2590);
  if (show_bar) {
    auto hdr_label = url;
    if (hdr_label.empty()) {
      hdr_label = title;
    }
    if (hdr_label.empty()) {
      hdr_label = ben::String("about:blank");
    }
    ben::Array<El> bar_ch = [&]() { auto _v0 = ui__ui_Label(hdr_label, static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg_lo, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
    if ((!engine.empty())) {
      bar_ch.push_back(ui__ui_Card(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), Color{static_cast<int64_t>(34LL), static_cast<int64_t>(82LL), static_cast<int64_t>(148LL), static_cast<int64_t>(230LL)}, link_c, ben::String(""), [&]() { auto _v0 = ui__ui_Label(engine, static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(224LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)}, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
    }
    top_ch.push_back(ui__ui_Row(static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, bar_bg, ben::String(""), bar_ch));
  }
  BEN_TRACE_LINE(2604);
  top_ch.push_back(ui__ui_Scroll(scroll_y, static_cast<int64_t>(14LL), static_cast<int64_t>(10LL), static_cast<int64_t>(1LL), body_items));
  BEN_TRACE_LINE(2605);
  return ui__ui_Card(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), flex, static_cast<int64_t>(12LL), bg_c, bdr_c, action, top_ch);
}

El ui__WebView(const ben::String& url, const ben::String& html, const ben::String& title, const ben::String& engine, int64_t scroll_y, int64_t flex, bool dark, bool show_bar, const ben::String& action) {
  BEN_TRACE_FN("ui__WebView", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2607);
  BEN_TRACE_LINE(2607);
  return ui__ui_WebView(url, html, title, engine, scroll_y, flex, dark, show_bar, action);
}

El ui__Spacer(int64_t flex) {
  BEN_TRACE_FN("ui__Spacer", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2608);
  BEN_TRACE_LINE(2608);
  return ui__ui_Spacer(flex);
}

El ui__Divider() {
  BEN_TRACE_FN("ui__Divider", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2609);
  BEN_TRACE_LINE(2609);
  return El{ben::String("divider"), {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}, {}};
}

int64_t ui__canvas_new(int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__canvas_new", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2612);
  BEN_TRACE_LINE(2612);
  return ui__ui_canvas_new(w, h);
}

void ui__canvas_resize(int64_t id, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__canvas_resize", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2613);
  BEN_TRACE_LINE(2613);
  ui__ui_canvas_resize(id, w, h);
}

bool ui__window_open(const ben::String& title) {
  BEN_TRACE_FN("ui__window_open", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2614);
  BEN_TRACE_LINE(2614);
  return ui__ui_window_open(title);
}

bool ui__window_open_app(const ben::String& title, const ben::String& app_id, bool frameless) {
  BEN_TRACE_FN("ui__window_open_app", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2615);
  BEN_TRACE_LINE(2615);
  return ui__ui_window_open_app(title, app_id, frameless);
}

void ui__window_minimize() {
  BEN_TRACE_FN("ui__window_minimize", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2616);
  BEN_TRACE_LINE(2616);
  ui__ui_window_minimize();
}

void ui__window_toggle_maximize() {
  BEN_TRACE_FN("ui__window_toggle_maximize", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2617);
  BEN_TRACE_LINE(2617);
  ui__ui_window_toggle_maximize();
}

void ui__window_start_move() {
  BEN_TRACE_FN("ui__window_start_move", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2618);
  BEN_TRACE_LINE(2618);
  ui__ui_window_start_move();
}

void ui__window_attach_global_menu(const ben::String& service, const ben::String& path) {
  BEN_TRACE_FN("ui__window_attach_global_menu", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2619);
  BEN_TRACE_LINE(2619);
  ui__ui_window_attach_global_menu(service, path);
}

bool ui__window_present(int64_t canvas_id) {
  BEN_TRACE_FN("ui__window_present", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2620);
  BEN_TRACE_LINE(2620);
  return ui__ui_window_present(canvas_id);
}

int64_t ui__window_wait_event() {
  BEN_TRACE_FN("ui__window_wait_event", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2621);
  BEN_TRACE_LINE(2621);
  return ui__ui_window_wait_event();
}

int64_t ui__window_wait_event_timeout(int64_t timeout_ms) {
  BEN_TRACE_FN("ui__window_wait_event_timeout", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2622);
  BEN_TRACE_LINE(2622);
  return ui__ui_window_wait_event_timeout(timeout_ms);
}

int64_t ui__mouse_x() {
  BEN_TRACE_FN("ui__mouse_x", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2623);
  BEN_TRACE_LINE(2623);
  return ui__ui_mouse_x();
}

int64_t ui__mouse_y() {
  BEN_TRACE_FN("ui__mouse_y", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2624);
  BEN_TRACE_LINE(2624);
  return ui__ui_mouse_y();
}

bool ui__mouse_down() {
  BEN_TRACE_FN("ui__mouse_down", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2625);
  BEN_TRACE_LINE(2625);
  return ui__ui_mouse_down();
}

bool ui__scrollbar_hit(const UiTree& tree, int64_t scroll_id, int64_t mx, int64_t my) {
  BEN_TRACE_FN("ui__scrollbar_hit", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2626);
  BEN_TRACE_LINE(2626);
  return ui__ui_scrollbar_hit(tree, scroll_id, mx, my);
}

int64_t ui__scrollbar_thumb_offset(const UiTree& tree, int64_t scroll_id, int64_t my) {
  BEN_TRACE_FN("ui__scrollbar_thumb_offset", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2627);
  BEN_TRACE_LINE(2627);
  return ui__ui_scrollbar_thumb_offset(tree, scroll_id, my);
}

int64_t ui__scrollbar_y_for_mouse(const UiTree& tree, int64_t scroll_id, int64_t my, int64_t grab_off) {
  BEN_TRACE_FN("ui__scrollbar_y_for_mouse", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2628);
  BEN_TRACE_LINE(2628);
  return ui__ui_scrollbar_y_for_mouse(tree, scroll_id, my, grab_off);
}

void ui__set_scrollbar_dragging(bool v) {
  BEN_TRACE_FN("ui__set_scrollbar_dragging", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2629);
  BEN_TRACE_LINE(2629);
  ui__ui_set_scrollbar_dragging(v);
}

int64_t ui__window_width() {
  BEN_TRACE_FN("ui__window_width", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2630);
  BEN_TRACE_LINE(2630);
  return ui__ui_window_width();
}

int64_t ui__window_height() {
  BEN_TRACE_FN("ui__window_height", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2631);
  BEN_TRACE_LINE(2631);
  return ui__ui_window_height();
}

int64_t ui__window_scale() {
  BEN_TRACE_FN("ui__window_scale", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2632);
  BEN_TRACE_LINE(2632);
  return ui__ui_window_scale();
}

int64_t ui__key_code() {
  BEN_TRACE_FN("ui__key_code", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2633);
  BEN_TRACE_LINE(2633);
  return ui__ui_key_code();
}

ben::String ui__key_char() {
  BEN_TRACE_FN("ui__key_char", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2634);
  BEN_TRACE_LINE(2634);
  return ui__ui_key_char();
}

ben::String ui__key_edit(const ben::String& current, int64_t kc, const ben::String& ch) {
  BEN_TRACE_FN("ui__key_edit", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2635);
  BEN_TRACE_LINE(2635);
  return ui__ui_key_edit(current, kc, ch);
}

void ui__render_tree(int64_t c, const UiTree& tree, int64_t root_id) {
  BEN_TRACE_FN("ui__render_tree", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2636);
  BEN_TRACE_LINE(2636);
  ui__ui_render_tree(c, tree, root_id);
}

void ui__render_tree_hovered(int64_t c, const UiTree& tree, const ben::String& hovered_action) {
  BEN_TRACE_FN("ui__render_tree_hovered", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2637);
  BEN_TRACE_LINE(2637);
  ui__ui_render_tree_hovered(c, tree, hovered_action);
}

ben::String ui__hit_test(const UiTree& tree, int64_t mx, int64_t my) {
  BEN_TRACE_FN("ui__hit_test", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2638);
  BEN_TRACE_LINE(2638);
  return ui__ui_hit_test(tree, mx, my);
}

UiTree ui__build(const El& root_el, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("ui__build", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2639);
  BEN_TRACE_LINE(2639);
  return ui__ui_build(root_el, win_w, win_h);
}

UiTree ui__build_themed(const El& root_el, const Theme& theme, int64_t win_w, int64_t win_h) {
  BEN_TRACE_FN("ui__build_themed", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2640);
  BEN_TRACE_LINE(2640);
  return ui__ui_build_themed(root_el, theme, win_w, win_h);
}

bool ui__save_ppm(int64_t id, const ben::String& path) {
  BEN_TRACE_FN("ui__save_ppm", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2641);
  BEN_TRACE_LINE(2641);
  return ui__ui_save_ppm(id, path);
}

ben::String ui__render_tui(const UiTree& tree, int64_t cols, int64_t rows) {
  BEN_TRACE_FN("ui__render_tui", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2642);
  BEN_TRACE_LINE(2642);
  return ui__ui_render_tui(tree, cols, rows);
}

ben::String ui__render_html(const UiTree& tree, const ben::String& title) {
  BEN_TRACE_FN("ui__render_html", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2643);
  BEN_TRACE_LINE(2643);
  return ui__ui_render_html(tree, title);
}

ben::String ui__dump_layout_json(const UiTree& tree) {
  BEN_TRACE_FN("ui__dump_layout_json", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2644);
  BEN_TRACE_LINE(2644);
  return ui__ui_dump_layout_json(tree);
}

void ui__clip_push(int64_t id, int64_t x, int64_t y, int64_t w, int64_t h) {
  BEN_TRACE_FN("ui__clip_push", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2647);
  BEN_TRACE_LINE(2647);
  ui__ui_clip_push(id, x, y, w, h);
}

void ui__clip_pop(int64_t id) {
  BEN_TRACE_FN("ui__clip_pop", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2648);
  BEN_TRACE_LINE(2648);
  ui__ui_clip_pop(id);
}

void ui__repaint_begin_frame() {
  BEN_TRACE_FN("ui__repaint_begin_frame", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2649);
  BEN_TRACE_LINE(2649);
  ui_anim__repaint_begin_frame();
}

void ui__request_repaint_next_frame() {
  BEN_TRACE_FN("ui__request_repaint_next_frame", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2650);
  BEN_TRACE_LINE(2650);
  ui_anim__request_repaint_next_frame();
}

void ui__request_repaint_after(int64_t ms) {
  BEN_TRACE_FN("ui__request_repaint_after", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2651);
  BEN_TRACE_LINE(2651);
  ui_anim__request_repaint_after(ms);
}

double ui__animate(const ben::String& id, double target, int64_t duration_ms) {
  BEN_TRACE_FN("ui__animate", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2652);
  BEN_TRACE_LINE(2652);
  return ui_anim__animate(id, target, duration_ms);
}

double ui__spring(const ben::String& id, double target, double stiffness, double damping) {
  BEN_TRACE_FN("ui__spring", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2653);
  BEN_TRACE_LINE(2653);
  return ui_anim__spring(id, target, stiffness, damping);
}

int64_t ui__animate_i64(const ben::String& id, int64_t target, int64_t duration_ms) {
  BEN_TRACE_FN("ui__animate_i64", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2654);
  BEN_TRACE_LINE(2654);
  return ui_anim__animate_i64(id, target, duration_ms);
}

int64_t ui__spring_i64(const ben::String& id, int64_t target, double stiffness, double damping) {
  BEN_TRACE_FN("ui__spring_i64", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2655);
  BEN_TRACE_LINE(2655);
  return ui_anim__spring_i64(id, target, stiffness, damping);
}

int64_t ui__animate_alpha(const ben::String& id, bool active, int64_t on_a, int64_t off_a, int64_t duration_ms) {
  BEN_TRACE_FN("ui__animate_alpha", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2656);
  BEN_TRACE_LINE(2656);
  return ui_anim__animate_alpha(id, active, on_a, off_a, duration_ms);
}

int64_t ui__scroll_get_y(const ben::String& id) {
  BEN_TRACE_FN("ui__scroll_get_y", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2657);
  BEN_TRACE_LINE(2657);
  return ui_anim__scroll_get_y(id);
}

void ui__scroll_set_y(const ben::String& id, int64_t y) {
  BEN_TRACE_FN("ui__scroll_set_y", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2658);
  BEN_TRACE_LINE(2658);
  ui_anim__scroll_set_y(id, y);
}

int64_t ui__scroll_impulse(const ben::String& id, int64_t raw_dy, int64_t max_y) {
  BEN_TRACE_FN("ui__scroll_impulse", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2659);
  BEN_TRACE_LINE(2659);
  return ui_anim__scroll_impulse(id, raw_dy, max_y);
}

void ui__push_layer(int64_t dx, int64_t dy, int64_t alpha) {
  BEN_TRACE_FN("ui__push_layer", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2661);
  BEN_TRACE_LINE(2661);
  vulkan__batch_push_layer(dx, dy, alpha);
}

void ui__pop_layer() {
  BEN_TRACE_FN("ui__pop_layer", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2662);
  BEN_TRACE_LINE(2662);
  vulkan__batch_pop_layer();
}

VisibleRange ui__uniform_visible_range(int64_t total_items, int64_t cols, int64_t row_h, int64_t scroll_y, int64_t viewport_h, int64_t overscan) {
  BEN_TRACE_FN("ui__uniform_visible_range", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2673);
  BEN_TRACE_LINE(2674);
  auto c = cols;
  BEN_TRACE_LINE(2675);
  if ((c < static_cast<int64_t>(1LL))) {
    c = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(2677);
  auto rh = row_h;
  BEN_TRACE_LINE(2678);
  if ((rh < static_cast<int64_t>(1LL))) {
    rh = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(2680);
  auto total_rows = (((total_items + c) - static_cast<int64_t>(1LL)) / c);
  BEN_TRACE_LINE(2681);
  auto sr = ((scroll_y / rh) - overscan);
  BEN_TRACE_LINE(2682);
  if ((sr < static_cast<int64_t>(0LL))) {
    sr = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(2684);
  auto vis_rows = (((viewport_h / rh) + (overscan * static_cast<int64_t>(2LL))) + static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(2685);
  auto er = (sr + vis_rows);
  BEN_TRACE_LINE(2686);
  if ((er > total_rows)) {
    er = total_rows;
  }
  BEN_TRACE_LINE(2688);
  if ((sr > er)) {
    sr = er;
  }
  BEN_TRACE_LINE(2690);
  auto si = (sr * c);
  BEN_TRACE_LINE(2691);
  auto ei = (er * c);
  BEN_TRACE_LINE(2692);
  if ((ei > total_items)) {
    ei = total_items;
  }
  BEN_TRACE_LINE(2694);
  auto top_h = (sr * rh);
  BEN_TRACE_LINE(2695);
  auto bot_h = ((total_rows - er) * rh);
  BEN_TRACE_LINE(2696);
  return VisibleRange{ben::move(sr), ben::move(er), ben::move(si), ben::move(ei), ben::move(top_h), ben::move(bot_h)};
}

void ui__notify_click(const ben::String& action) {
  BEN_TRACE_FN("ui__notify_click", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2698);
  BEN_TRACE_LINE(2698);
  ui_anim__press_trigger(action);
}

bool ui__press_active() {
  BEN_TRACE_FN("ui__press_active", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2699);
  BEN_TRACE_LINE(2699);
  return (ui_anim__next_repaint_timeout_ms() == static_cast<int64_t>(0LL));
}

void ui__wake_ui() {
  BEN_TRACE_FN("ui__wake_ui", "/home/ben/src/benos/benlang/stdlib/ui.ben", 2700);
  BEN_TRACE_LINE(2700);
  ui_anim__wake_ui();
}

