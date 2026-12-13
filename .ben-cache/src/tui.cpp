#include "ben_common.hpp"

bool tui__is_tty() {
  BEN_TRACE_FN("tui__is_tty", "src/tui.ben", 32);
  BEN_TRACE_LINE(33);
  auto ok_in = false;
  BEN_TRACE_LINE(34);
  auto ok_out = false;
  BEN_TRACE_LINE(35);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_it = ben::ffi_dlsym(h, ben::String("isatty"));
    if ((fn_it != static_cast<int64_t>(0LL))) {
      ok_in = (ben::ffi_call1(fn_it, static_cast<int64_t>(0LL)) != static_cast<int64_t>(0LL));
      ok_out = (ben::ffi_call1(fn_it, static_cast<int64_t>(1LL)) != static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(41);
  return (ok_in && ok_out);
}

ben::String tui___pad_right(const ben::String& s, int64_t width) {
  BEN_TRACE_FN("tui___pad_right", "src/tui.ben", 43);
  BEN_TRACE_LINE(44);
  auto out = s;
  BEN_TRACE_LINE(45);
  if (((__ben_field_or_len(out) > width) && (width > static_cast<int64_t>(0LL)))) {
    auto cut = width;
    while ((((cut > static_cast<int64_t>(0LL)) && (ben::str_byte_at(out, cut) >= static_cast<int64_t>(128LL))) && (ben::str_byte_at(out, cut) < static_cast<int64_t>(192LL)))) {
      cut -= static_cast<int64_t>(1LL);
    }
    out = ben::ben_slice(out, static_cast<int64_t>(0LL), cut);
  }
  BEN_TRACE_LINE(50);
  while ((__ben_field_or_len(out) < width)) {
    out += ben::String(" ");
  }
  BEN_TRACE_LINE(52);
  return out;
}

ben::String tui___tab_badge(const ben::String& label, bool active) {
  BEN_TRACE_FN("tui___tab_badge", "src/tui.ben", 54);
  BEN_TRACE_LINE(55);
  auto e = ansi__esc();
  BEN_TRACE_LINE(56);
  if (active) {
    return (ben::to_str(e) + ben::String("[1;44;97m ") + ben::to_str(label) + ben::String(" ") + ben::to_str(e) + ben::String("[0m"));
  }
  BEN_TRACE_LINE(58);
  return (ben::to_str(e) + ben::String("[90m ") + ben::to_str(label) + ben::String(" ") + ben::to_str(e) + ben::String("[0m"));
}

ben::String tui___vu_bar(int64_t pct, int64_t width) {
  BEN_TRACE_FN("tui___vu_bar", "src/tui.ben", 60);
  BEN_TRACE_LINE(61);
  auto filled = ((pct * width) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(62);
  if ((filled < static_cast<int64_t>(0LL))) {
    filled = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(64);
  if ((filled > width)) {
    filled = width;
  }
  BEN_TRACE_LINE(66);
  auto bar = ben::String("");
  BEN_TRACE_LINE(67);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(68);
  while ((i < width)) {
    if ((i < filled)) {
      bar += ben::String("█");
    } else {
      bar += ben::String("░");
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(74);
  return bar;
}

ben::Array<ben::String> tui__render_tui_lines(const TuiState& st, int64_t cols, int64_t rows) {
  BEN_TRACE_FN("tui__render_tui_lines", "src/tui.ben", 76);
  BEN_TRACE_LINE(77);
  auto e = ansi__esc();
  BEN_TRACE_LINE(78);
  auto w = cols;
  BEN_TRACE_LINE(79);
  if ((w < static_cast<int64_t>(72LL))) {
    w = static_cast<int64_t>(72LL);
  }
  BEN_TRACE_LINE(81);
  ben::Array<ben::String> lines;
  BEN_TRACE_LINE(83);
  auto tabs = (ben::to_str(tui___tab_badge(ben::String("[1] Home"), (st.active_tab == ben::String("home")))) + ben::String(" ") + ben::to_str(tui___tab_badge(ben::String("[2] Queue"), (st.active_tab == ben::String("queue")))) + ben::String(" ") + ben::to_str(tui___tab_badge(ben::String("[3] EQ"), (st.active_tab == ben::String("eq")))) + ben::String(" ") + ben::to_str(tui___tab_badge(ben::String("[4] Inspector/MML"), (st.active_tab == ben::String("inspector")))) + ben::String(" ") + ben::to_str(tui___tab_badge(ben::String("[5] Cover/Server"), (st.active_tab == ben::String("cover")))));
  BEN_TRACE_LINE(84);
  lines.push_back((ben::to_str(e) + ben::String("[1;34m Kog TUI 0.11.4 ") + ben::to_str(e) + ben::String("[0m ") + ben::to_str(tabs)));
  BEN_TRACE_LINE(85);
  lines.push_back((ben::to_str(e) + ben::String("[90m keys: 1-5 tab | j/k nav | h/l playlist | f folders | m menu | Space play | p EQ | s shuffle | r repeat | q quit") + ben::to_str(e) + ben::String("[0m")));
  BEN_TRACE_LINE(87);
  auto state_lbl = ben::String("STOPPED");
  BEN_TRACE_LINE(88);
  if (st.ps.playing) {
    state_lbl = ben::String("PLAYING");
  }
  BEN_TRACE_LINE(90);
  auto np = ben::String("None");
  BEN_TRACE_LINE(91);
  auto lufs = ben::String("-14.0 LUFS");
  BEN_TRACE_LINE(92);
  if (((st.cur_tr >= static_cast<int64_t>(0LL)) && (st.cur_tr < __ben_field_or_len(st.tracks)))) {
    auto t = st.tracks[st.cur_tr];
    np = (ben::to_str(t.title) + ben::String(" — ") + ben::to_str(t.artist) + ben::String(" [") + ben::to_str(t.codec) + ben::String("]"));
    lufs = player__loudness_lufs(t);
  }
  BEN_TRACE_LINE(96);
  lines.push_back((ben::to_str(e) + ben::String("[1;37m Now Playing:") + ben::to_str(e) + ben::String("[0m ") + ben::to_str(e) + ben::String("[36m") + ben::to_str(state_lbl) + ben::to_str(e) + ben::String("[0m ") + ben::to_str(theme__truncate_text(np, static_cast<int64_t>(44LL))) + ben::String("  ") + ben::to_str(e) + ben::String("[90mShuffle:") + ben::to_str(st.ps.shuffle_mode) + ben::String(" Repeat:") + ben::to_str(st.ps.repeat_mode) + ben::String(" Vol:") + ben::to_str(st.ps.volume_pct) + ben::String("% ") + ben::to_str(lufs) + ben::to_str(e) + ben::String("[0m")));
  BEN_TRACE_LINE(97);
  lines.push_back((ben::to_str(e) + ben::String("[90m--------------------------------------------------------------------------------------------------------") + ben::to_str(e) + ben::String("[0m")));
  BEN_TRACE_LINE(99);
  auto body_rows = (rows - static_cast<int64_t>(5LL));
  BEN_TRACE_LINE(100);
  if ((body_rows < static_cast<int64_t>(12LL))) {
    body_rows = static_cast<int64_t>(12LL);
  }
  BEN_TRACE_LINE(103);
  if (st.menu_open) {
    lines.push_back((ben::to_str(e) + ben::String("[1;36m [Command Menu]") + ben::to_str(e) + ben::String("[0m")));
    lines.push_back(ben::String("   [1] Home Overview & Retro Mixes"));
    lines.push_back(ben::String("   [2] Play Queue & Track Table"));
    lines.push_back((ben::String("   [3] 10-Band Equalizer (") + ben::to_str(st.ps.eq_preset) + ben::String(")")));
    lines.push_back(ben::String("   [4] Channel Inspector & MML Score"));
    lines.push_back(ben::String("   [5] Cover Art Preview & Remote Server"));
    lines.push_back((ben::String("   [f] Toggle Folder Chooser (") + ben::to_str(st.current_dir) + ben::String(")")));
    lines.push_back(ben::String("   [m] Close Menu"));
    return lines;
  }
  BEN_TRACE_LINE(114);
  if ((st.active_tab == ben::String("home"))) {
    lines.push_back((ben::to_str(e) + ben::String("[1;37m Chiptune & Retro Mixes") + ben::to_str(e) + ben::String("[0m")));
    lines.push_back(ben::String("   [M1] 8-Bit NES & GB (2A03 · DMG)        [M2] 16-Bit FM Genesis (YM2612 · SN76489)"));
    lines.push_back(ben::String("   [M3] SNES SPC700 (BRR Echo · Mitsuda)   [M4] C64 SID & Demo (6581 · Hubbard)"));
    lines.push_back(ben::String(""));
    lines.push_back((ben::to_str(e) + ben::String("[1;37m Recently Played (") + ben::to_str(__ben_field_or_len(st.tracks)) + ben::String(" tracks)") + ben::to_str(e) + ben::String("[0m")));
    int64_t hi = static_cast<int64_t>(0LL);
    while (((hi < __ben_field_or_len(st.tracks)) && (hi < (body_rows - static_cast<int64_t>(6LL))))) {
      auto t = st.tracks[hi];
      auto mk = ben::String("  ");
      if ((hi == st.cur_tr)) {
        mk = ben::String("▶ ");
      }
      auto dur = theme__format_duration(t.duration);
      lines.push_back((ben::String(" ") + ben::to_str(mk) + ben::to_str(tui___pad_right(theme__truncate_text(t.title, static_cast<int64_t>(36LL)), static_cast<int64_t>(38LL))) + ben::String(" ") + ben::to_str(tui___pad_right(theme__truncate_text(t.artist, static_cast<int64_t>(20LL)), static_cast<int64_t>(22LL))) + ben::String(" [") + ben::to_str(tui___pad_right(t.codec, static_cast<int64_t>(4LL))) + ben::String("] ") + ben::to_str(dur)));
      hi += static_cast<int64_t>(1LL);
    }
  } else {
    if ((st.active_tab == ben::String("eq"))) {
      auto eq_st = ben::String("OFF");
      if (st.ps.eq_enabled) {
        eq_st = ben::String("ON");
      }
      lines.push_back((ben::to_str(e) + ben::String("[1;37m 10-Band Equalizer") + ben::to_str(e) + ben::String("[0m   Status: ") + ben::to_str(e) + ben::String("[36m") + ben::to_str(eq_st) + ben::to_str(e) + ben::String("[0m   Preset: ") + ben::to_str(e) + ben::String("[1;34m") + ben::to_str(st.ps.eq_preset) + ben::to_str(e) + ben::String("[0m   (press 'p' to cycle preset, 'e' to toggle)")));
      lines.push_back(ben::String(""));
      auto freqs = ben::make_arr_or_tup(ben::String(" 31Hz"), ben::String(" 62Hz"), ben::String("125Hz"), ben::String("250Hz"), ben::String("500Hz"), ben::String(" 1kHz"), ben::String(" 2kHz"), ben::String(" 4kHz"), ben::String(" 8kHz"), ben::String("16kHz"));
      int64_t bi = static_cast<int64_t>(0LL);
      while (((bi < static_cast<int64_t>(10LL)) && (bi < __ben_field_or_len(st.ps.eq_bands)))) {
        auto db = st.ps.eq_bands[bi];
        auto pct = (((db + static_cast<int64_t>(12LL)) * static_cast<int64_t>(100LL)) / static_cast<int64_t>(24LL));
        auto bar = tui___vu_bar(pct, static_cast<int64_t>(24LL));
        lines.push_back((ben::String("  ") + ben::to_str(freqs[bi]) + ben::String("  ") + ben::to_str(e) + ben::String("[34m") + ben::to_str(bar) + ben::to_str(e) + ben::String("[0m  ") + ben::to_str(db) + ben::String(" dB")));
        bi += static_cast<int64_t>(1LL);
      }
    } else {
      if ((st.active_tab == ben::String("inspector"))) {
        auto t = ben::get_idx<0>(library__fallback_tracks());
        if (((st.cur_tr >= static_cast<int64_t>(0LL)) && (st.cur_tr < __ben_field_or_len(st.tracks)))) {
          t = st.tracks[st.cur_tr];
        }
        lines.push_back((ben::to_str(e) + ben::String("[1;37m Channel Inspector") + ben::to_str(e) + ben::String("[0m — ") + ben::to_str(t.title) + ben::String(" [") + ben::to_str(t.codec) + ben::String("]")));
        auto chs = player__snapshot_channels(st.ps, t);
        { auto __ben_iter = chs;
        for (const auto& ch : __ben_iter) {
          auto bar = tui___vu_bar(ch.volume_pct, static_cast<int64_t>(16LL));
          lines.push_back((ben::String("  ") + ben::to_str(tui___pad_right(ch.name, static_cast<int64_t>(6LL))) + ben::String(" ") + ben::to_str(tui___pad_right(ch.chip, static_cast<int64_t>(8LL))) + ben::String(" ") + ben::to_str(tui___pad_right(ch.note_label, static_cast<int64_t>(5LL))) + ben::String(" ") + ben::to_str(tui___pad_right(ch.instrument, static_cast<int64_t>(13LL))) + ben::String(" ") + ben::to_str(e) + ben::String("[36m") + ben::to_str(bar) + ben::to_str(e) + ben::String("[0m ") + ben::to_str(ch.volume_pct) + ben::String("%")));
        } }
        lines.push_back(ben::String(""));
        lines.push_back((ben::to_str(e) + ben::String("[1;37m MML Score") + ben::to_str(e) + ben::String("[0m")));
        { auto __ben_iter = player__mml_lines(t);
        for (const auto& ml : __ben_iter) {
          lines.push_back((ben::String("  ") + ben::to_str(e) + ben::String("[36m") + ben::to_str(ml) + ben::to_str(e) + ben::String("[0m")));
        } }
      } else {
        if ((st.active_tab == ben::String("cover"))) {
          auto t = ben::get_idx<0>(library__fallback_tracks());
          if (((st.cur_tr >= static_cast<int64_t>(0LL)) && (st.cur_tr < __ben_field_or_len(st.tracks)))) {
            t = st.tracks[st.cur_tr];
          }
          lines.push_back((ben::to_str(e) + ben::String("[1;37m Cover Art Preview & Remote Server Control") + ben::to_str(e) + ben::String("[0m")));
          lines.push_back((ben::String("  +--------------------+  Album  : ") + ben::to_str(t.album)));
          lines.push_back((ben::String("  |  ") + ben::to_str(e) + ben::String("[44;97m  ♪ KOG ") + ben::to_str(t.codec) + ben::String("  ") + ben::to_str(e) + ben::String("[0m    |  Artist : ") + ben::to_str(t.artist)));
          lines.push_back((ben::String("  |  ") + ben::to_str(e) + ben::String("[46;30m  CHIPTUNE    ") + ben::to_str(e) + ben::String("[0m    |  Codec  : ") + ben::to_str(t.codec)));
          lines.push_back((ben::String("  |  ") + ben::to_str(e) + ben::String("[45;97m  ") + ben::to_str(theme__format_duration(t.duration)) + ben::String("        ") + ben::to_str(e) + ben::String("[0m    |  LUFS   : ") + ben::to_str(player__loudness_lufs(t))));
          lines.push_back(ben::String("  +--------------------+"));
          lines.push_back(ben::String(""));
          lines.push_back((ben::to_str(e) + ben::String("[1;37m Remote HTTP / Web Server") + ben::to_str(e) + ben::String("[0m")));
          lines.push_back(ben::String("  Server Command : kog --server (default http://127.0.0.1:8420)"));
          lines.push_back(ben::String("  API Endpoints  : /api/health  /api/playlists  /api/library  /api/discover"));
          lines.push_back(ben::String("                   /api/eq      /api/mml        /api/inspection /api/cover/<seed>.svg"));
        } else {
          int64_t i = static_cast<int64_t>(0LL);
          while ((i < body_rows)) {
            auto left = ben::String("");
            if (st.folder_mode) {
              if ((i == static_cast<int64_t>(0LL))) {
                left = (ben::to_str(e) + ben::String("[1;36m[FOLDERS]") + ben::to_str(e) + ben::String("[0m ") + ben::to_str(theme__truncate_text(st.current_dir, static_cast<int64_t>(18LL))));
              } else {
                if (((i - static_cast<int64_t>(1LL)) < __ben_field_or_len(st.dirs))) {
                  auto de = st.dirs[(i - static_cast<int64_t>(1LL))];
                  auto mk = ben::String("  ");
                  if (((i - static_cast<int64_t>(1LL)) == st.sel_dir)) {
                    mk = ben::String("> ");
                  }
                  auto kind = ben::String(" ");
                  if (de.is_dir) {
                    kind = ben::String("/");
                  }
                  left = (ben::to_str(mk) + ben::to_str(theme__truncate_text(de.name, static_cast<int64_t>(22LL))) + ben::to_str(kind));
                }
              }
            } else {
              if ((i < __ben_field_or_len(st.playlists))) {
                auto p = st.playlists[i];
                auto pfx = ben::String("  ");
                if ((i == st.sel_pl)) {
                  pfx = ben::String("> ");
                }
                left = (ben::to_str(pfx) + ben::to_str(theme__truncate_text(p.name, static_cast<int64_t>(19LL))) + ben::String(" (") + ben::to_str(ben::RsValue::field_or_count(p)) + ben::String(")"));
              }
            }
            left = tui___pad_right(left, static_cast<int64_t>(31LL));
            auto right = ben::String("");
            if ((i < __ben_field_or_len(st.tracks))) {
              auto t = st.tracks[i];
              auto mark = ben::String("  ");
              if ((i == st.sel_tr)) {
                mark = ben::String("▶ ");
              } else {
                if ((i == st.cur_tr)) {
                  mark = ben::String("* ");
                }
              }
              auto dur = theme__format_duration(t.duration);
              auto title_w = (w - static_cast<int64_t>(66LL));
              if ((title_w < static_cast<int64_t>(18LL))) {
                title_w = static_cast<int64_t>(18LL);
              }
              right = (ben::to_str(mark) + ben::to_str(tui___pad_right(theme__truncate_text(t.title, title_w), title_w)) + ben::String("  [") + ben::to_str(tui___pad_right(t.codec, static_cast<int64_t>(4LL))) + ben::String("]  ") + ben::to_str(dur));
            }
            lines.push_back((ben::to_str(left) + ben::String(" | ") + ben::to_str(right)));
            i += static_cast<int64_t>(1LL);
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(211);
  return lines;
}

ben::String tui__diff_frames(const ben::Array<ben::String>& prev, const ben::Array<ben::String>& next) {
  BEN_TRACE_FN("tui__diff_frames", "src/tui.ben", 213);
  BEN_TRACE_LINE(214);
  auto e = ansi__esc();
  BEN_TRACE_LINE(215);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(216);
  auto max_len = __ben_field_or_len(next);
  BEN_TRACE_LINE(217);
  if ((__ben_field_or_len(prev) > max_len)) {
    max_len = __ben_field_or_len(prev);
  }
  BEN_TRACE_LINE(219);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(220);
  while ((i < max_len)) {
    auto p_line = ben::String("");
    if ((i < __ben_field_or_len(prev))) {
      p_line = prev[i];
    }
    auto n_line = ben::String("");
    if ((i < __ben_field_or_len(next))) {
      n_line = next[i];
    }
    if ((p_line != n_line)) {
      auto row = (i + static_cast<int64_t>(1LL));
      out.push_back((ben::to_str(e) + ben::String("[") + ben::to_str(row) + ben::String(";1H") + ben::to_str(e) + ben::String("[2K") + ben::to_str(n_line)));
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(231);
  return string__join(out, ben::String(""));
}

void tui___dump_headless_frames(const TuiState& st) {
  BEN_TRACE_FN("tui___dump_headless_frames", "src/tui.ben", 233);
  BEN_TRACE_LINE(234);
  auto cur = st;
  BEN_TRACE_LINE(235);
  auto tabs = ben::make_arr_or_tup(ben::String("home"), ben::String("queue"), ben::String("eq"), ben::String("inspector"), ben::String("cover"));
  BEN_TRACE_LINE(236);
  { auto __ben_iter = tabs;
  for (const auto& tb : __ben_iter) {
    cur.active_tab = tb;
    auto lines = tui__render_tui_lines(cur, static_cast<int64_t>(104LL), static_cast<int64_t>(24LL));
    auto delta = tui__diff_frames(cur.prev_lines, lines);
    ben::print((ben::String("=== TUI TAB: ") + ben::to_str(tb) + ben::String(" (changed_bytes=") + ben::to_str(__ben_field_or_len(delta)) + ben::String(", lines=") + ben::to_str(__ben_field_or_len(lines)) + ben::String(") ===")));
    { auto __ben_iter = lines;
    for (const auto& ln : __ben_iter) {
      ben::print(ln);
    } }
    cur.prev_lines = lines;
  } }
  BEN_TRACE_LINE(244);
  cur.active_tab = ben::String("queue");
  BEN_TRACE_LINE(245);
  cur.folder_mode = true;
  BEN_TRACE_LINE(246);
  auto flines = tui__render_tui_lines(cur, static_cast<int64_t>(104LL), static_cast<int64_t>(24LL));
  BEN_TRACE_LINE(247);
  ben::print((ben::String("=== TUI FOLDERS (lines=") + ben::to_str(__ben_field_or_len(flines)) + ben::String(") ===")));
  BEN_TRACE_LINE(248);
  cur.menu_open = true;
  BEN_TRACE_LINE(249);
  auto mlines = tui__render_tui_lines(cur, static_cast<int64_t>(104LL), static_cast<int64_t>(24LL));
  BEN_TRACE_LINE(250);
  ben::print((ben::String("=== TUI MENU (lines=") + ben::to_str(__ben_field_or_len(mlines)) + ben::String(") ===")));
}

int64_t tui__run_tui() {
  BEN_TRACE_FN("tui__run_tui", "src/tui.ben", 252);
  BEN_TRACE_LINE(253);
  auto dump_mode = (!ben::or_else(ben::env_get(ben::String("KOG_TUI_DUMP")), ben::String("")).empty());
  BEN_TRACE_LINE(254);
  if (((!dump_mode) && (!tui__is_tty()))) {
    ben::print(ben::String("kog: --tui requires a terminal on stdin and stdout"));
    return static_cast<int64_t>(2LL);
  }
  BEN_TRACE_LINE(258);
  auto store = library__open_library();
  BEN_TRACE_LINE(259);
  auto pls = library__load_playlists(store);
  BEN_TRACE_LINE(260);
  auto first_key = ben::String("favorites");
  BEN_TRACE_LINE(261);
  if ((__ben_field_or_len(pls) > static_cast<int64_t>(0LL))) {
    first_key = ben::get_idx<0>(pls).key;
  }
  BEN_TRACE_LINE(263);
  auto tracks = library__load_playlist_tracks(store, first_key);
  BEN_TRACE_LINE(264);
  auto dirs = library__scan_dir(store.music_dir, ben::String(""), {});
  BEN_TRACE_LINE(265);
  auto st = TuiState{ben::String("queue"), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), store.music_dir, ben::move(pls), ben::move(tracks), ben::move(dirs), player__init_player(), {}};
  BEN_TRACE_LINE(281);
  if (dump_mode) {
    tui___dump_headless_frames(st);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(285);
  (void)(crossterm__enable_raw_mode());
  BEN_TRACE_LINE(286);
  auto e_init = ansi__esc();
  BEN_TRACE_LINE(287);
  ben::print((ben::to_str(e_init) + ben::String("[2J") + ben::to_str(e_init) + ben::String("[H")));
  BEN_TRACE_LINE(288);
  auto running = true;
  BEN_TRACE_LINE(289);
  while (running) {
    auto next_lines = tui__render_tui_lines(st, static_cast<int64_t>(104LL), static_cast<int64_t>(24LL));
    auto patch = tui__diff_frames(st.prev_lines, next_lines);
    if ((!patch.empty())) {
      ben::print(patch);
    }
    st.prev_lines = next_lines;
    auto ev_opt = crossterm__event_read();
    if (ev_opt.is_some()) {
      { auto __m = (ev_opt.unwrap()); bool __matched = false;
      if (!__matched) if (const auto* __v = std::get_if<Event::Key>(&__m.data)) {
        __matched = true;
        auto ev = __v->_0;
        { auto __m = (ev.code); bool __matched = false;
        if (!__matched) if (const auto* __v = std::get_if<KeyCode::Char>(&__m.data)) {
          __matched = true;
          auto c = __v->_0;
          if (((c == ben::String("q")) || (c == ben::String("Q")))) {
            running = false;
          } else {
            if ((c == ben::String("1"))) {
              st.active_tab = ben::String("home");
              st.menu_open = false;
            } else {
              if ((c == ben::String("2"))) {
                st.active_tab = ben::String("queue");
                st.menu_open = false;
              } else {
                if ((c == ben::String("3"))) {
                  st.active_tab = ben::String("eq");
                  st.menu_open = false;
                } else {
                  if ((c == ben::String("4"))) {
                    st.active_tab = ben::String("inspector");
                    st.menu_open = false;
                  } else {
                    if ((c == ben::String("5"))) {
                      st.active_tab = ben::String("cover");
                      st.menu_open = false;
                    } else {
                      if ((c == ben::String("f"))) {
                        st.folder_mode = (!st.folder_mode);
                        st.menu_open = false;
                      } else {
                        if ((c == ben::String("m"))) {
                          st.menu_open = (!st.menu_open);
                        } else {
                          if ((c == ben::String("p"))) {
                            auto presets = player__default_eq_presets();
                            auto next_p = ben::get_idx<0>(presets).name;
                            int64_t pi = static_cast<int64_t>(0LL);
                            while ((pi < __ben_field_or_len(presets))) {
                              if ((presets[pi].name == st.ps.eq_preset)) {
                                next_p = presets[((pi + static_cast<int64_t>(1LL)) % __ben_field_or_len(presets))].name;
                                break;
                              }
                              pi += static_cast<int64_t>(1LL);
                            }
                            player__apply_eq_preset(st.ps, next_p);
                          } else {
                            if ((c == ben::String("e"))) {
                              st.ps.eq_enabled = (!st.ps.eq_enabled);
                            } else {
                              if ((c == ben::String("j"))) {
                                if (((st.sel_tr + static_cast<int64_t>(1LL)) < __ben_field_or_len(st.tracks))) {
                                  st.sel_tr += static_cast<int64_t>(1LL);
                                }
                              } else {
                                if ((c == ben::String("k"))) {
                                  if ((st.sel_tr > static_cast<int64_t>(0LL))) {
                                    st.sel_tr -= static_cast<int64_t>(1LL);
                                  }
                                } else {
                                  if (((c == ben::String("l")) || (c == ben::String("\t")))) {
                                    if ((__ben_field_or_len(st.playlists) > static_cast<int64_t>(0LL))) {
                                      st.sel_pl = ((st.sel_pl + static_cast<int64_t>(1LL)) % __ben_field_or_len(st.playlists));
                                      st.tracks = library__load_playlist_tracks(store, st.playlists[st.sel_pl].key);
                                      st.sel_tr = static_cast<int64_t>(0LL);
                                    }
                                  } else {
                                    if ((c == ben::String("h"))) {
                                      if ((__ben_field_or_len(st.playlists) > static_cast<int64_t>(0LL))) {
                                        st.sel_pl = (((st.sel_pl + __ben_field_or_len(st.playlists)) - static_cast<int64_t>(1LL)) % __ben_field_or_len(st.playlists));
                                        st.tracks = library__load_playlist_tracks(store, st.playlists[st.sel_pl].key);
                                        st.sel_tr = static_cast<int64_t>(0LL);
                                      }
                                    } else {
                                      if ((c == ben::String(" "))) {
                                        if (((st.cur_tr >= static_cast<int64_t>(0LL)) && (st.cur_tr < __ben_field_or_len(st.tracks)))) {
                                          player__toggle_play(st.ps, st.tracks[st.cur_tr], true);
                                        }
                                      } else {
                                        if ((c == ben::String("s"))) {
                                          player__cycle_shuffle(st.ps);
                                        } else {
                                          if ((c == ben::String("r"))) {
                                            player__cycle_repeat(st.ps);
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
        if (!__matched) if (const auto* __v = std::get_if<KeyCode::Down>(&__m.data)) {
          __matched = true;
          if (((st.sel_tr + static_cast<int64_t>(1LL)) < __ben_field_or_len(st.tracks))) {
            st.sel_tr += static_cast<int64_t>(1LL);
          }
        }
        if (!__matched) if (const auto* __v = std::get_if<KeyCode::Up>(&__m.data)) {
          __matched = true;
          if ((st.sel_tr > static_cast<int64_t>(0LL))) {
            st.sel_tr -= static_cast<int64_t>(1LL);
          }
        }
        if (!__matched) if (const auto* __v = std::get_if<KeyCode::Left>(&__m.data)) {
          __matched = true;
          if ((__ben_field_or_len(st.playlists) > static_cast<int64_t>(0LL))) {
            st.sel_pl = (((st.sel_pl + __ben_field_or_len(st.playlists)) - static_cast<int64_t>(1LL)) % __ben_field_or_len(st.playlists));
            st.tracks = library__load_playlist_tracks(store, st.playlists[st.sel_pl].key);
            st.sel_tr = static_cast<int64_t>(0LL);
          }
        }
        if (!__matched) if (const auto* __v = std::get_if<KeyCode::Right>(&__m.data)) {
          __matched = true;
          if ((__ben_field_or_len(st.playlists) > static_cast<int64_t>(0LL))) {
            st.sel_pl = ((st.sel_pl + static_cast<int64_t>(1LL)) % __ben_field_or_len(st.playlists));
            st.tracks = library__load_playlist_tracks(store, st.playlists[st.sel_pl].key);
            st.sel_tr = static_cast<int64_t>(0LL);
          }
        }
        if (!__matched) if (const auto* __v = std::get_if<KeyCode::Enter>(&__m.data)) {
          __matched = true;
          if (((st.sel_tr >= static_cast<int64_t>(0LL)) && (st.sel_tr < __ben_field_or_len(st.tracks)))) {
            st.cur_tr = st.sel_tr;
            player__start_track_audio(st.ps, st.tracks[st.cur_tr]);
          }
        }
        if (!__matched) if (const auto* __v = std::get_if<KeyCode::Esc>(&__m.data)) {
          __matched = true;
          if (st.menu_open) {
            st.menu_open = false;
          } else {
            running = false;
          }
        }
        if (!__matched) {
          __matched = true;
          ben::Unit{};
        }
        }
      }
      if (!__matched) {
        __matched = true;
        ben::Unit{};
      }
      }
    }
  }
  BEN_TRACE_LINE(385);
  player__stop_audio_proc(st.ps);
  BEN_TRACE_LINE(386);
  (void)(crossterm__disable_raw_mode());
  BEN_TRACE_LINE(387);
  auto e_end = ansi__esc();
  BEN_TRACE_LINE(388);
  ben::print((ben::to_str(e_end) + ben::String("[2J") + ben::to_str(e_end) + ben::String("[H")));
  BEN_TRACE_LINE(389);
  return static_cast<int64_t>(0LL);
}

