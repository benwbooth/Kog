#include "ben_common.hpp"

int64_t ui_anim___fnv1a(const ben::String& s) {
  BEN_TRACE_FN("ui_anim___fnv1a", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 10);
  BEN_TRACE_LINE(11);
  int64_t h = static_cast<int64_t>(1469598103934665603LL);
  BEN_TRACE_LINE(12);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(13);
  {
    auto cp = ben::ffi_cstr(s);
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < n)) {
      auto b = ben::ffi_read_u8(cp, i);
      h = (((h * static_cast<int64_t>(1099511628211LL)) + b) + static_cast<int64_t>(1LL));
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(20);
  if ((h == static_cast<int64_t>(0LL))) {
    h = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(22);
  return h;
}

double ui_anim___abs_f64(double x) {
  BEN_TRACE_FN("ui_anim___abs_f64", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 24);
  BEN_TRACE_LINE(25);
  if ((x < 0.0)) {
    return (0.0 - x);
  }
  BEN_TRACE_LINE(27);
  return x;
}

int64_t ui_anim___to_milli(double x) {
  BEN_TRACE_FN("ui_anim___to_milli", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 29);
  BEN_TRACE_LINE(30);
  if ((x >= 0.0)) {
    return static_cast<int64_t>(static_cast<int32_t>(((x * 1000.0) + 0.5)));
  }
  BEN_TRACE_LINE(32);
  return static_cast<int64_t>(static_cast<int32_t>(((x * 1000.0) - 0.5)));
}

double ui_anim___from_milli(int64_t m) {
  BEN_TRACE_FN("ui_anim___from_milli", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 34);
  BEN_TRACE_LINE(35);
  return (static_cast<double>(static_cast<int32_t>(m)) / 1000.0);
}

int64_t ui_anim___mem() {
  BEN_TRACE_FN("ui_anim___mem", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 61);
  BEN_TRACE_LINE(62);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(63);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(10LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc(static_cast<int64_t>(19488LL));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), static_cast<int64_t>(19488LL));
      ben::ffi_write_i64(p, static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)));
      ben::ffi_global_set(static_cast<int64_t>(10LL), p);
    }
  }
  BEN_TRACE_LINE(70);
  return p;
}

void ui_anim__repaint_begin_frame() {
  BEN_TRACE_FN("ui_anim__repaint_begin_frame", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 74);
  BEN_TRACE_LINE(75);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(76);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(77);
  {
    ben::ffi_write_i64(m, static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)));
    ben::ffi_write_i64(m, static_cast<int64_t>(8LL), now);
  }
}

void ui_anim__request_repaint_next_frame() {
  BEN_TRACE_FN("ui_anim__request_repaint_next_frame", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 81);
  BEN_TRACE_LINE(82);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(83);
  {
    ben::ffi_write_i64(m, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
}

void ui_anim__request_repaint_after(int64_t ms) {
  BEN_TRACE_FN("ui_anim__request_repaint_after", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 86);
  BEN_TRACE_LINE(87);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(88);
  if ((ms <= static_cast<int64_t>(0LL))) {
    {
      ben::ffi_write_i64(m, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
    }
    return;
  }
  BEN_TRACE_LINE(92);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(93);
  auto deadline = (now + ms);
  BEN_TRACE_LINE(94);
  {
    auto cur = ben::ffi_read_i64(m, static_cast<int64_t>(0LL));
    if (((cur == (-static_cast<int64_t>(1LL))) || ((cur > static_cast<int64_t>(0LL)) && (deadline < cur)))) {
      ben::ffi_write_i64(m, static_cast<int64_t>(0LL), deadline);
    }
  }
}

int64_t ui_anim__next_repaint_timeout_ms() {
  BEN_TRACE_FN("ui_anim__next_repaint_timeout_ms", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 100);
  BEN_TRACE_LINE(101);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(102);
  int64_t sched = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(103);
  {
    sched = ben::ffi_read_i64(m, static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(105);
  if ((sched == (-static_cast<int64_t>(1LL)))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(107);
  if ((sched == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(109);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(110);
  auto rem = (sched - now);
  BEN_TRACE_LINE(111);
  if ((rem <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(113);
  return rem;
}

int64_t ui_anim___anim_slot(const ben::String& id) {
  BEN_TRACE_FN("ui_anim___anim_slot", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 117);
  BEN_TRACE_LINE(118);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(119);
  auto h = ui_anim___fnv1a(id);
  BEN_TRACE_LINE(120);
  auto idx = (h % static_cast<int64_t>(256LL));
  BEN_TRACE_LINE(121);
  if ((idx < static_cast<int64_t>(0LL))) {
    idx = (static_cast<int64_t>(0LL) - idx);
  }
  BEN_TRACE_LINE(123);
  int64_t probe = static_cast<int64_t>(0LL);
  while ((probe < static_cast<int64_t>(8LL))) {
    auto s = ((idx + probe) % static_cast<int64_t>(256LL));
    auto off = (static_cast<int64_t>(32LL) + (s * static_cast<int64_t>(64LL)));
    auto sh = ben::ffi_read_i64(m, off);
    if (((sh == h) || (sh == static_cast<int64_t>(0LL)))) {
      return off;
    }
    probe += static_cast<int64_t>(1LL);
  }
  auto off0 = (static_cast<int64_t>(32LL) + (idx * static_cast<int64_t>(64LL)));
  ben::ffi_write_i64(m, off0, static_cast<int64_t>(0LL));
  return off0;
}

double ui_anim__animate(const ben::String& id, double target, int64_t duration_ms) {
  BEN_TRACE_FN("ui_anim__animate", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 138);
  BEN_TRACE_LINE(139);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(140);
  auto off = ui_anim___anim_slot(id);
  BEN_TRACE_LINE(141);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(142);
  auto h = ui_anim___fnv1a(id);
  BEN_TRACE_LINE(143);
  auto cur = target;
  BEN_TRACE_LINE(144);
  auto tgt_m = ui_anim___to_milli(target);
  BEN_TRACE_LINE(145);
  {
    auto sh = ben::ffi_read_i64(m, off);
    if ((sh == static_cast<int64_t>(0LL))) {
      ben::ffi_write_i64(m, off, h);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(16LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(24LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(32LL)), static_cast<int64_t>(0LL));
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(40LL)), now);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(48LL)), duration_ms);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(56LL)), now);
      return target;
    }
    cur = ui_anim___from_milli(ben::ffi_read_i64(m, (off + static_cast<int64_t>(8LL))));
    auto prev_target = ui_anim___from_milli(ben::ffi_read_i64(m, (off + static_cast<int64_t>(16LL))));
    auto from_v = ui_anim___from_milli(ben::ffi_read_i64(m, (off + static_cast<int64_t>(24LL))));
    auto start_ms = ben::ffi_read_i64(m, (off + static_cast<int64_t>(40LL)));
    auto dur = ben::ffi_read_i64(m, (off + static_cast<int64_t>(48LL)));
    if ((ui_anim___abs_f64((target - prev_target)) > 0.001)) {
      from_v = cur;
      start_ms = now;
      dur = duration_ms;
      if ((dur < static_cast<int64_t>(1LL))) {
        dur = static_cast<int64_t>(1LL);
      }
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(16LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(24LL)), ui_anim___to_milli(from_v));
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(40LL)), start_ms);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(48LL)), dur);
    }
    if ((ui_anim___abs_f64((target - cur)) <= 0.001)) {
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(56LL)), now);
      return target;
    }
    auto elapsed = (now - start_ms);
    if (((elapsed >= dur) || (dur <= static_cast<int64_t>(0LL)))) {
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(56LL)), now);
      return target;
    }
    auto t = (static_cast<double>(static_cast<int32_t>(elapsed)) / static_cast<double>(static_cast<int32_t>(dur)));
    auto inv = (1.0 - t);
    auto eased = (1.0 - ((inv * inv) * inv));
    cur = (from_v + ((target - from_v) * eased));
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), ui_anim___to_milli(cur));
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(56LL)), now);
  }
  BEN_TRACE_LINE(187);
  ui_anim__request_repaint_next_frame();
  BEN_TRACE_LINE(188);
  return cur;
}

double ui_anim__spring(const ben::String& id, double target, double stiffness, double damping) {
  BEN_TRACE_FN("ui_anim__spring", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 191);
  BEN_TRACE_LINE(192);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(193);
  auto off = ui_anim___anim_slot(id);
  BEN_TRACE_LINE(194);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(195);
  auto h = ui_anim___fnv1a(id);
  BEN_TRACE_LINE(196);
  auto cur = target;
  BEN_TRACE_LINE(197);
  auto tgt_m = ui_anim___to_milli(target);
  BEN_TRACE_LINE(198);
  {
    auto sh = ben::ffi_read_i64(m, off);
    if ((sh == static_cast<int64_t>(0LL))) {
      ben::ffi_write_i64(m, off, h);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(16LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(24LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(32LL)), static_cast<int64_t>(0LL));
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(40LL)), now);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(48LL)), static_cast<int64_t>(0LL));
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(56LL)), now);
      return target;
    }
    cur = ui_anim___from_milli(ben::ffi_read_i64(m, (off + static_cast<int64_t>(8LL))));
    auto vel = ui_anim___from_milli(ben::ffi_read_i64(m, (off + static_cast<int64_t>(32LL))));
    auto last_ms = ben::ffi_read_i64(m, (off + static_cast<int64_t>(56LL)));
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(16LL)), tgt_m);
    if (((ui_anim___abs_f64((target - cur)) <= 0.25) && (ui_anim___abs_f64(vel) <= 0.5))) {
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), tgt_m);
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(32LL)), static_cast<int64_t>(0LL));
      ben::ffi_write_i64(m, (off + static_cast<int64_t>(56LL)), now);
      return target;
    }
    auto dt_ms = (now - last_ms);
    if ((dt_ms < static_cast<int64_t>(1LL))) {
      dt_ms = static_cast<int64_t>(1LL);
    }
    if ((dt_ms > static_cast<int64_t>(32LL))) {
      dt_ms = static_cast<int64_t>(6LL);
    }
    auto rem = dt_ms;
    while ((rem > static_cast<int64_t>(0LL))) {
      auto step_ms = rem;
      if ((step_ms > static_cast<int64_t>(2LL))) {
        step_ms = static_cast<int64_t>(2LL);
      }
      auto dt = (static_cast<double>(static_cast<int32_t>(step_ms)) / 1000.0);
      auto force = ((target - cur) * stiffness);
      auto acc = (force - (vel * damping));
      vel = (vel + (acc * dt));
      cur = (cur + (vel * dt));
      rem -= step_ms;
    }
    if (((ui_anim___abs_f64((target - cur)) <= 0.25) && (ui_anim___abs_f64(vel) <= 0.5))) {
      cur = target;
      vel = 0.0;
    } else {
      ui_anim__request_repaint_next_frame();
    }
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), ui_anim___to_milli(cur));
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(32LL)), ui_anim___to_milli(vel));
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(56LL)), now);
  }
  BEN_TRACE_LINE(244);
  return cur;
}

int64_t ui_anim__animate_i64(const ben::String& id, int64_t target, int64_t duration_ms) {
  BEN_TRACE_FN("ui_anim__animate_i64", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 246);
  BEN_TRACE_LINE(247);
  auto v = ui_anim__animate(id, static_cast<double>(static_cast<int32_t>(target)), duration_ms);
  BEN_TRACE_LINE(248);
  if ((v >= 0.0)) {
    return static_cast<int64_t>(static_cast<int32_t>((v + 0.5)));
  }
  BEN_TRACE_LINE(250);
  return static_cast<int64_t>(static_cast<int32_t>((v - 0.5)));
}

int64_t ui_anim__spring_i64(const ben::String& id, int64_t target, double stiffness, double damping) {
  BEN_TRACE_FN("ui_anim__spring_i64", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 252);
  BEN_TRACE_LINE(253);
  auto v = ui_anim__spring(id, static_cast<double>(static_cast<int32_t>(target)), stiffness, damping);
  BEN_TRACE_LINE(254);
  if ((v >= 0.0)) {
    return static_cast<int64_t>(static_cast<int32_t>((v + 0.5)));
  }
  BEN_TRACE_LINE(256);
  return static_cast<int64_t>(static_cast<int32_t>((v - 0.5)));
}

int64_t ui_anim__animate_alpha(const ben::String& id, bool active, int64_t on_a, int64_t off_a, int64_t duration_ms) {
  BEN_TRACE_FN("ui_anim__animate_alpha", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 258);
  BEN_TRACE_LINE(259);
  auto tgt = off_a;
  BEN_TRACE_LINE(260);
  if (active) {
    tgt = on_a;
  }
  BEN_TRACE_LINE(262);
  auto a = ui_anim__animate_i64(id, tgt, duration_ms);
  BEN_TRACE_LINE(263);
  if ((a < static_cast<int64_t>(0LL))) {
    a = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(265);
  if ((a > static_cast<int64_t>(255LL))) {
    a = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(267);
  return a;
}

int64_t ui_anim___scroll_slot(const ben::String& id) {
  BEN_TRACE_FN("ui_anim___scroll_slot", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 271);
  BEN_TRACE_LINE(272);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(273);
  auto h = ui_anim___fnv1a(id);
  BEN_TRACE_LINE(274);
  auto idx = (h % static_cast<int64_t>(64LL));
  BEN_TRACE_LINE(275);
  if ((idx < static_cast<int64_t>(0LL))) {
    idx = (static_cast<int64_t>(0LL) - idx);
  }
  BEN_TRACE_LINE(277);
  int64_t probe = static_cast<int64_t>(0LL);
  while ((probe < static_cast<int64_t>(8LL))) {
    auto s = ((idx + probe) % static_cast<int64_t>(64LL));
    auto off = (static_cast<int64_t>(16416LL) + (s * static_cast<int64_t>(48LL)));
    auto sh = ben::ffi_read_i64(m, off);
    if (((sh == h) || (sh == static_cast<int64_t>(0LL)))) {
      if ((sh == static_cast<int64_t>(0LL))) {
        ben::ffi_write_i64(m, off, h);
        ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), static_cast<int64_t>(0LL));
        ben::ffi_write_i64(m, (off + static_cast<int64_t>(16LL)), static_cast<int64_t>(0LL));
        ben::ffi_write_i64(m, (off + static_cast<int64_t>(24LL)), static_cast<int64_t>(0LL));
        ben::ffi_write_i64(m, (off + static_cast<int64_t>(32LL)), static_cast<int64_t>(0LL));
        ben::ffi_write_i64(m, (off + static_cast<int64_t>(40LL)), static_cast<int64_t>(0LL));
      }
      return off;
    }
    probe += static_cast<int64_t>(1LL);
  }
  auto off0 = (static_cast<int64_t>(16416LL) + (idx * static_cast<int64_t>(48LL)));
  ben::ffi_write_i64(m, off0, h);
  ben::ffi_write_i64(m, (off0 + static_cast<int64_t>(8LL)), static_cast<int64_t>(0LL));
  ben::ffi_write_i64(m, (off0 + static_cast<int64_t>(16LL)), static_cast<int64_t>(0LL));
  ben::ffi_write_i64(m, (off0 + static_cast<int64_t>(24LL)), static_cast<int64_t>(0LL));
  ben::ffi_write_i64(m, (off0 + static_cast<int64_t>(32LL)), static_cast<int64_t>(0LL));
  ben::ffi_write_i64(m, (off0 + static_cast<int64_t>(40LL)), static_cast<int64_t>(0LL));
  return off0;
}

int64_t ui_anim__scroll_get_y(const ben::String& id) {
  BEN_TRACE_FN("ui_anim__scroll_get_y", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 302);
  BEN_TRACE_LINE(303);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(304);
  auto off = ui_anim___scroll_slot(id);
  BEN_TRACE_LINE(305);
  int64_t y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(306);
  {
    y = ben::ffi_read_i64(m, (off + static_cast<int64_t>(8LL)));
  }
  BEN_TRACE_LINE(308);
  return y;
}

void ui_anim__scroll_set_y(const ben::String& id, int64_t y) {
  BEN_TRACE_FN("ui_anim__scroll_set_y", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 310);
  BEN_TRACE_LINE(311);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(312);
  auto off = ui_anim___scroll_slot(id);
  BEN_TRACE_LINE(313);
  auto cy = y;
  BEN_TRACE_LINE(314);
  if ((cy < static_cast<int64_t>(0LL))) {
    cy = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(316);
  {
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), cy);
  }
}

int64_t ui_anim__scroll_impulse(const ben::String& id, int64_t raw_dy, int64_t max_y) {
  BEN_TRACE_FN("ui_anim__scroll_impulse", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 319);
  BEN_TRACE_LINE(320);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(321);
  auto off = ui_anim___scroll_slot(id);
  BEN_TRACE_LINE(322);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(323);
  int64_t cur_y = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(324);
  {
    cur_y = ben::ffi_read_i64(m, (off + static_cast<int64_t>(8LL)));
    auto vel = ben::ffi_read_i64(m, (off + static_cast<int64_t>(16LL)));
    auto frac = ben::ffi_read_i64(m, (off + static_cast<int64_t>(24LL)));
    auto last_ms = ben::ffi_read_i64(m, (off + static_cast<int64_t>(32LL)));
    auto dt = static_cast<int64_t>(6LL);
    if (((last_ms > static_cast<int64_t>(0LL)) && (vel != static_cast<int64_t>(0LL)))) {
      dt = (now - last_ms);
    }
    if ((dt < static_cast<int64_t>(1LL))) {
      dt = static_cast<int64_t>(1LL);
    }
    if ((dt > static_cast<int64_t>(32LL))) {
      dt = static_cast<int64_t>(6LL);
    }
    if ((raw_dy != static_cast<int64_t>(0LL))) {
      if ((((vel > static_cast<int64_t>(0LL)) && (raw_dy < static_cast<int64_t>(0LL))) || ((vel < static_cast<int64_t>(0LL)) && (raw_dy > static_cast<int64_t>(0LL))))) {
        vel = static_cast<int64_t>(0LL);
        frac = static_cast<int64_t>(0LL);
      }
      vel = (vel + (raw_dy * static_cast<int64_t>(36LL)));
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
    auto d_rem = dt;
    while ((d_rem > static_cast<int64_t>(0LL))) {
      vel = ((vel * static_cast<int64_t>(995LL)) / static_cast<int64_t>(1000LL));
      d_rem -= static_cast<int64_t>(1LL);
    }
    if (((vel > (-static_cast<int64_t>(20LL))) && (vel < static_cast<int64_t>(20LL)))) {
      vel = static_cast<int64_t>(0LL);
      frac = static_cast<int64_t>(0LL);
    }
    cur_y = (cur_y + step);
    if ((cur_y < static_cast<int64_t>(0LL))) {
      cur_y = static_cast<int64_t>(0LL);
      vel = static_cast<int64_t>(0LL);
      frac = static_cast<int64_t>(0LL);
    }
    if (((max_y >= static_cast<int64_t>(0LL)) && (cur_y > max_y))) {
      cur_y = max_y;
      vel = static_cast<int64_t>(0LL);
      frac = static_cast<int64_t>(0LL);
    }
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(8LL)), cur_y);
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(16LL)), vel);
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(24LL)), frac);
    ben::ffi_write_i64(m, (off + static_cast<int64_t>(32LL)), now);
    if ((vel != static_cast<int64_t>(0LL))) {
      ui_anim__request_repaint_next_frame();
    }
  }
  BEN_TRACE_LINE(372);
  return cur_y;
}

void ui_anim__press_trigger(const ben::String& action) {
  BEN_TRACE_FN("ui_anim__press_trigger", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 376);
  BEN_TRACE_LINE(377);
  if (action.empty()) {
    return;
  }
  BEN_TRACE_LINE(379);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(380);
  auto h = ui_anim___fnv1a(action);
  BEN_TRACE_LINE(381);
  auto now = ben::os_monotonic_ms(ben::Unit{});
  BEN_TRACE_LINE(382);
  {
    ben::ffi_write_i64(m, static_cast<int64_t>(16LL), h);
    ben::ffi_write_i64(m, static_cast<int64_t>(24LL), now);
  }
  BEN_TRACE_LINE(385);
  ui_anim__request_repaint_next_frame();
}

int64_t ui_anim__press_progress(const ben::String& action) {
  BEN_TRACE_FN("ui_anim__press_progress", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 388);
  BEN_TRACE_LINE(389);
  if (action.empty()) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(391);
  auto m = ui_anim___mem();
  BEN_TRACE_LINE(392);
  int64_t ph = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(393);
  int64_t start_ms = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(394);
  {
    ph = ben::ffi_read_i64(m, static_cast<int64_t>(16LL));
    start_ms = ben::ffi_read_i64(m, static_cast<int64_t>(24LL));
  }
  BEN_TRACE_LINE(397);
  if (((ph == static_cast<int64_t>(0LL)) || (start_ms == static_cast<int64_t>(0LL)))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(399);
  if ((ph != ui_anim___fnv1a(action))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(401);
  auto elapsed = (ben::os_monotonic_ms(ben::Unit{}) - start_ms);
  BEN_TRACE_LINE(402);
  if (((elapsed < static_cast<int64_t>(0LL)) || (elapsed >= static_cast<int64_t>(170LL)))) {
    {
      ben::ffi_write_i64(m, static_cast<int64_t>(16LL), static_cast<int64_t>(0LL));
      ben::ffi_write_i64(m, static_cast<int64_t>(24LL), static_cast<int64_t>(0LL));
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(407);
  ui_anim__request_repaint_next_frame();
  BEN_TRACE_LINE(408);
  if ((elapsed < static_cast<int64_t>(35LL))) {
    return ((elapsed * static_cast<int64_t>(1000LL)) / static_cast<int64_t>(35LL));
  }
  BEN_TRACE_LINE(410);
  auto rem = (static_cast<int64_t>(170LL) - elapsed);
  BEN_TRACE_LINE(412);
  auto t = ((rem * static_cast<int64_t>(1000LL)) / static_cast<int64_t>(135LL));
  BEN_TRACE_LINE(413);
  return (((t * t) * t) / static_cast<int64_t>(1000000LL));
}

void ui_anim__wake_ui() {
  BEN_TRACE_FN("ui_anim__wake_ui", "/home/ben/src/benos/benlang/stdlib/ui_anim.ben", 417);
  BEN_TRACE_LINE(418);
  wayland__wake_ui();
}

