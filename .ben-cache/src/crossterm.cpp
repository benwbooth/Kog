#include "ben_common.hpp"

KeyModifiers crossterm__mods_none() {
  BEN_TRACE_FN("crossterm__mods_none", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 30);
  BEN_TRACE_LINE(31);
  return KeyModifiers{static_cast<int64_t>(0LL)};
}

KeyModifiers crossterm__mods_shift() {
  BEN_TRACE_FN("crossterm__mods_shift", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 33);
  BEN_TRACE_LINE(34);
  return KeyModifiers{static_cast<int64_t>(1LL)};
}

KeyModifiers crossterm__mods_control() {
  BEN_TRACE_FN("crossterm__mods_control", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 36);
  BEN_TRACE_LINE(37);
  return KeyModifiers{static_cast<int64_t>(2LL)};
}

KeyModifiers crossterm__mods_alt() {
  BEN_TRACE_FN("crossterm__mods_alt", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 39);
  BEN_TRACE_LINE(40);
  return KeyModifiers{static_cast<int64_t>(4LL)};
}

KeyEvent crossterm__key_event_new(const KeyCode& code, const KeyModifiers& modifiers) {
  BEN_TRACE_FN("crossterm__key_event_new", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 46);
  BEN_TRACE_LINE(47);
  return KeyEvent{code, modifiers};
}

ben::Option<int64_t> crossterm__crossterm_terminal_enable_raw_mode() {
  BEN_TRACE_FN("crossterm__crossterm_terminal_enable_raw_mode", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 79);
  BEN_TRACE_LINE(80);
  (void)(ben::os_tty_raw(true));
  BEN_TRACE_LINE(81);
  return ben::some(static_cast<int64_t>(0LL));
}

ben::Option<int64_t> crossterm__crossterm_terminal_disable_raw_mode() {
  BEN_TRACE_FN("crossterm__crossterm_terminal_disable_raw_mode", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 83);
  BEN_TRACE_LINE(84);
  (void)(ben::os_tty_raw(false));
  BEN_TRACE_LINE(85);
  return ben::some(static_cast<int64_t>(0LL));
}

ben::Option<ben::Array<int64_t>> crossterm__crossterm_terminal_size() {
  BEN_TRACE_FN("crossterm__crossterm_terminal_size", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 87);
  BEN_TRACE_LINE(88);
  return ben::some(crossterm__size());
}

ben::Option<ben::Array<int64_t>> crossterm__crossterm_cursor_position() {
  BEN_TRACE_FN("crossterm__crossterm_cursor_position", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 90);
  BEN_TRACE_LINE(91);
  auto r = ben::os_tty_cursor_row(ben::Unit{});
  BEN_TRACE_LINE(92);
  if ((r <= static_cast<int64_t>(0LL))) {
    return ben::some(ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
  }
  BEN_TRACE_LINE(94);
  return ben::some(ben::make_arr_or_tup(static_cast<int64_t>(0LL), (r - static_cast<int64_t>(1LL))));
}

bool crossterm__enable_raw_mode() {
  BEN_TRACE_FN("crossterm__enable_raw_mode", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 96);
  BEN_TRACE_LINE(97);
  return ben::os_tty_raw(true);
}

bool crossterm__disable_raw_mode() {
  BEN_TRACE_FN("crossterm__disable_raw_mode", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 99);
  BEN_TRACE_LINE(100);
  return ben::os_tty_raw(false);
}

bool crossterm__set_mouse(bool enabled) {
  BEN_TRACE_FN("crossterm__set_mouse", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 102);
  BEN_TRACE_LINE(103);
  ben::os_tty_set_mouse(enabled);
  BEN_TRACE_LINE(104);
  return true;
}

ben::Array<int64_t> crossterm__size() {
  BEN_TRACE_FN("crossterm__size", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 106);
  BEN_TRACE_LINE(107);
  auto c = ben::os_tty_cols(ben::Unit{});
  BEN_TRACE_LINE(108);
  auto r = ben::os_tty_rows(ben::Unit{});
  BEN_TRACE_LINE(109);
  if ((c <= static_cast<int64_t>(0LL))) {
    c = static_cast<int64_t>(80LL);
  }
  BEN_TRACE_LINE(111);
  if ((r <= static_cast<int64_t>(0LL))) {
    r = static_cast<int64_t>(24LL);
  }
  BEN_TRACE_LINE(113);
  return ben::make_arr_or_tup(ben::move(c), ben::move(r));
}

void crossterm__enter_alternate_screen() {
  BEN_TRACE_FN("crossterm__enter_alternate_screen", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 115);
  BEN_TRACE_LINE(116);
  ben::os_write_stdout((ben::to_str(ansi__esc()) + ben::String("[?1049h")));
  BEN_TRACE_LINE(117);
  ben::Unit{};
}

void crossterm__leave_alternate_screen() {
  BEN_TRACE_FN("crossterm__leave_alternate_screen", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 119);
  BEN_TRACE_LINE(120);
  ben::os_write_stdout((ben::to_str(ansi__esc()) + ben::String("[?1049l")));
  BEN_TRACE_LINE(121);
  ben::Unit{};
}

void crossterm__hide_cursor() {
  BEN_TRACE_FN("crossterm__hide_cursor", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 123);
  BEN_TRACE_LINE(124);
  ben::os_write_stdout((ben::to_str(ansi__esc()) + ben::String("[?25l")));
  BEN_TRACE_LINE(125);
  ben::Unit{};
}

void crossterm__show_cursor() {
  BEN_TRACE_FN("crossterm__show_cursor", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 127);
  BEN_TRACE_LINE(128);
  ben::os_write_stdout((ben::to_str(ansi__esc()) + ben::String("[?25h")));
  BEN_TRACE_LINE(129);
  ben::Unit{};
}

void crossterm__clear_screen() {
  BEN_TRACE_FN("crossterm__clear_screen", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 131);
  BEN_TRACE_LINE(132);
  ben::os_write_stdout((ben::to_str(ansi__esc()) + ben::String("[H") + ben::to_str(ansi__esc()) + ben::String("[2J")));
  BEN_TRACE_LINE(133);
  ben::Unit{};
}

ben::String crossterm__move_to(int64_t col, int64_t row) {
  BEN_TRACE_FN("crossterm__move_to", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 135);
  BEN_TRACE_LINE(136);
  return (ben::to_str(ansi__esc()) + ben::String("[") + ben::to_str((row + static_cast<int64_t>(1LL))) + ben::String(";") + ben::to_str((col + static_cast<int64_t>(1LL))) + ben::String("H"));
}

ben::String crossterm__read_event(int64_t timeout_ms) {
  BEN_TRACE_FN("crossterm__read_event", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 138);
  BEN_TRACE_LINE(139);
  return ben::os_tty_read_key(timeout_ms);
}

ben::Option<bool> crossterm__event_poll(int64_t timeout_ms) {
  BEN_TRACE_FN("crossterm__event_poll", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 170);
  BEN_TRACE_LINE(171);
  return ben::some(true);
}

ben::Option<bool> crossterm__crossterm_event_poll(int64_t timeout_ms) {
  BEN_TRACE_FN("crossterm__crossterm_event_poll", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 173);
  BEN_TRACE_LINE(174);
  return ben::some(true);
}

ben::Option<Event> crossterm__parse_mouse_event(const ben::String& rest) {
  BEN_TRACE_FN("crossterm__parse_mouse_event", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 176);
  BEN_TRACE_LINE(177);
  auto parts = string__split(rest, ben::String(":"));
  BEN_TRACE_LINE(178);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(4LL))) {
    return ben::None;
  }
  BEN_TRACE_LINE(180);
  auto act = ben::get_idx<0>(parts);
  BEN_TRACE_LINE(181);
  auto btn_i = string__parse_i64(ben::get_idx<1>(parts), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(182);
  auto col = (string__parse_i64(ben::get_idx<2>(parts), static_cast<int64_t>(1LL)) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(183);
  auto row = (string__parse_i64(ben::get_idx<3>(parts), static_cast<int64_t>(1LL)) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(184);
  auto btn = MouseButton::Left;
  BEN_TRACE_LINE(185);
  if ((btn_i == static_cast<int64_t>(1LL))) {
    btn = MouseButton::Middle;
  } else {
    if ((btn_i == static_cast<int64_t>(2LL))) {
      btn = MouseButton::Right;
    }
  }
  BEN_TRACE_LINE(189);
  auto kind = MouseEventKind{MouseEventKind::Moved{}};
  BEN_TRACE_LINE(190);
  if ((act == ben::String("down"))) {
    kind = MouseEventKind{MouseEventKind::Down{btn}};
  } else {
    if ((act == ben::String("up"))) {
      kind = MouseEventKind{MouseEventKind::Up{btn}};
    } else {
      if ((act == ben::String("drag"))) {
        kind = MouseEventKind{MouseEventKind::Drag{btn}};
      } else {
        if ((act == ben::String("wheel_up"))) {
          kind = MouseEventKind{MouseEventKind::ScrollUp{}};
        } else {
          if ((act == ben::String("wheel_down"))) {
            kind = MouseEventKind{MouseEventKind::ScrollDown{}};
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(200);
  return ben::some(Event{Event::Mouse{MouseEvent{ben::move(kind), ben::move(col), ben::move(row), crossterm__mods_none()}}});
}

ben::Option<Event> crossterm__event_read() {
  BEN_TRACE_FN("crossterm__event_read", "/home/ben/src/benos/benlang/stdlib/crossterm.ben", 202);
  BEN_TRACE_LINE(203);
  auto raw = ben::os_tty_read_key(static_cast<int64_t>(50LL));
  BEN_TRACE_LINE(204);
  if (raw.empty()) {
    return ben::None;
  }
  BEN_TRACE_LINE(206);
  if (ben::str_starts_with(raw, ben::String("PASTE:"))) {
    return ben::some(Event{Event::Paste{ben::ben_slice(raw, static_cast<int64_t>(6LL), static_cast<int64_t>(raw.size()))}});
  }
  BEN_TRACE_LINE(208);
  if (ben::str_starts_with(raw, ben::String("MOUSE:"))) {
    return crossterm__parse_mouse_event(ben::ben_slice(raw, static_cast<int64_t>(6LL), static_cast<int64_t>(raw.size())));
  }
  BEN_TRACE_LINE(210);
  int64_t bits = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(211);
  auto k = ben::move(raw);
  BEN_TRACE_LINE(212);
  if (ben::str_starts_with(k, ben::String("CTRL-"))) {
    bits = (bits | static_cast<int64_t>(2LL));
    k = ben::ben_slice(k, static_cast<int64_t>(5LL), static_cast<int64_t>(k.size()));
  }
  BEN_TRACE_LINE(215);
  if (ben::str_starts_with(k, ben::String("ALT-"))) {
    bits = (bits | static_cast<int64_t>(4LL));
    k = ben::ben_slice(k, static_cast<int64_t>(4LL), static_cast<int64_t>(k.size()));
  }
  BEN_TRACE_LINE(218);
  if (ben::str_starts_with(k, ben::String("SHIFT-"))) {
    bits = (bits | static_cast<int64_t>(1LL));
    k = ben::ben_slice(k, static_cast<int64_t>(6LL), static_cast<int64_t>(k.size()));
  }
  BEN_TRACE_LINE(221);
  auto mods = KeyModifiers{bits};
  BEN_TRACE_LINE(222);
  if ((k == ben::String("ENTER"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Enter{}}, mods}}});
  }
  BEN_TRACE_LINE(224);
  if ((k == ben::String("ESC"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Esc{}}, mods}}});
  }
  BEN_TRACE_LINE(226);
  if ((k == ben::String("TAB"))) {
    if (((bits & static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL))) {
      return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::BackTab{}}, mods}}});
    }
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Tab{}}, mods}}});
  }
  BEN_TRACE_LINE(230);
  if ((k == ben::String("BACKSPACE"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Backspace{}}, mods}}});
  }
  BEN_TRACE_LINE(232);
  if ((k == ben::String("DELETE"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Delete{}}, mods}}});
  }
  BEN_TRACE_LINE(234);
  if ((k == ben::String("UP"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Up{}}, mods}}});
  }
  BEN_TRACE_LINE(236);
  if ((k == ben::String("DOWN"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Down{}}, mods}}});
  }
  BEN_TRACE_LINE(238);
  if ((k == ben::String("LEFT"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Left{}}, mods}}});
  }
  BEN_TRACE_LINE(240);
  if ((k == ben::String("RIGHT"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Right{}}, mods}}});
  }
  BEN_TRACE_LINE(242);
  if ((k == ben::String("HOME"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Home{}}, mods}}});
  }
  BEN_TRACE_LINE(244);
  if ((k == ben::String("END"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::End{}}, mods}}});
  }
  BEN_TRACE_LINE(246);
  if ((k == ben::String("PGUP"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::PageUp{}}, mods}}});
  }
  BEN_TRACE_LINE(248);
  if ((k == ben::String("PGDN"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::PageDown{}}, mods}}});
  }
  BEN_TRACE_LINE(250);
  if ((k == ben::String("SPACE"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Char{ben::String(" ")}}, mods}}});
  }
  BEN_TRACE_LINE(252);
  if ((k == ben::String("RSHIFT_PRESS"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Modifier{ModifierKeyCode::RightShift}}, mods}}});
  }
  BEN_TRACE_LINE(254);
  if ((k == ben::String("LSHIFT_PRESS"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Modifier{ModifierKeyCode::LeftShift}}, mods}}});
  }
  BEN_TRACE_LINE(256);
  if ((k == ben::String("RCTRL_PRESS"))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Modifier{ModifierKeyCode::RightControl}}, mods}}});
  }
  BEN_TRACE_LINE(258);
  if (((ben::str_starts_with(k, ben::String("F")) && (__ben_field_or_len(k) >= static_cast<int64_t>(2LL))) && (__ben_field_or_len(k) <= static_cast<int64_t>(3LL)))) {
    auto fn_num = string__parse_i64(ben::ben_slice(k, static_cast<int64_t>(1LL), static_cast<int64_t>(k.size())), static_cast<int64_t>(0LL));
    if (((fn_num >= static_cast<int64_t>(1LL)) && (fn_num <= static_cast<int64_t>(12LL)))) {
      return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::F{fn_num}}, mods}}});
    }
  }
  BEN_TRACE_LINE(262);
  if ((((bits & static_cast<int64_t>(2LL)) != static_cast<int64_t>(0LL)) && (__ben_field_or_len(k) == static_cast<int64_t>(1LL)))) {
    return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Char{k.to_lower()}}, mods}}});
  }
  BEN_TRACE_LINE(264);
  return ben::some(Event{Event::Key{KeyEvent{KeyCode{KeyCode::Char{k}}, ben::move(mods)}}});
}

