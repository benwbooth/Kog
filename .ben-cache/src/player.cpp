#include "ben_common.hpp"

ben::Array<EqPreset> player__default_eq_presets() {
  BEN_TRACE_FN("player__default_eq_presets", "src/player.ben", 37);
  BEN_TRACE_LINE(38);
  return ben::make_arr_or_tup(EqPreset{ben::String("Flat"), ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL))}, EqPreset{ben::String("Chiptune Crisp"), ben::make_arr_or_tup(static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(4LL), static_cast<int64_t>(5LL), static_cast<int64_t>(4LL), static_cast<int64_t>(3LL))}, EqPreset{ben::String("Bass Boost"), ben::make_arr_or_tup(static_cast<int64_t>(7LL), static_cast<int64_t>(6LL), static_cast<int64_t>(4LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(2LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL))}, EqPreset{ben::String("FM Warmth"), ben::make_arr_or_tup(static_cast<int64_t>(3LL), static_cast<int64_t>(4LL), static_cast<int64_t>(3LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(2LL), static_cast<int64_t>(2LL))}, EqPreset{ben::String("Retro Arcade"), ben::make_arr_or_tup(static_cast<int64_t>(4LL), static_cast<int64_t>(3LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(4LL), static_cast<int64_t>(3LL), static_cast<int64_t>(2LL), static_cast<int64_t>(1LL))});
}

PlayerState player__init_player() {
  BEN_TRACE_FN("player__init_player", "src/player.ben", 46);
  BEN_TRACE_LINE(47);
  return PlayerState{false, static_cast<int64_t>(0LL), static_cast<int64_t>(75LL), false, ben::String("Off"), ben::String("Off"), true, true, false, ben::String("Chiptune Crisp"), ben::make_arr_or_tup(static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), static_cast<int64_t>(4LL), static_cast<int64_t>(5LL), static_cast<int64_t>(4LL), static_cast<int64_t>(3LL)), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL)};
}

void player__stop_audio_proc(PlayerState& ps) {
  BEN_TRACE_FN("player__stop_audio_proc", "src/player.ben", 62);
  BEN_TRACE_LINE(63);
  if ((ps.playback_pid > static_cast<int64_t>(0LL))) {
    {
      auto libc = ben::ffi_dlopen(ben::String(""));
      auto fn_kill = ben::ffi_dlsym(libc, ben::String("kill"));
      if ((fn_kill != static_cast<int64_t>(0LL))) {
        (void)(ben::ffi_call2(fn_kill, ps.playback_pid, static_cast<int64_t>(15LL)));
      }
    }
    ps.playback_pid = static_cast<int64_t>(0LL);
  }
}

void player__start_track_audio(PlayerState& ps, const Track& t) {
  BEN_TRACE_FN("player__start_track_audio", "src/player.ben", 71);
  BEN_TRACE_LINE(72);
  player__stop_audio_proc(ps);
  BEN_TRACE_LINE(73);
  ps.playing = true;
  BEN_TRACE_LINE(74);
  ps.position_sec = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(75);
  auto low = string__to_ascii_lower(t.path);
  BEN_TRACE_LINE(76);
  if ((fs__path_exists(t.path) && (((ben::str_ends_with(low, ben::String(".wav")) || ben::str_ends_with(low, ben::String(".ogg"))) || ben::str_ends_with(low, ben::String(".flac"))) || ben::str_ends_with(low, ben::String(".mp3"))))) {
    (void)(process__run_sh((ben::String("nohup pw-play '") + ben::to_str(t.path) + ben::String("' >/dev/null 2>&1 &"))));
  }
}

void player__toggle_play(PlayerState& ps, const Track& t, bool has_track) {
  BEN_TRACE_FN("player__toggle_play", "src/player.ben", 80);
  BEN_TRACE_LINE(81);
  if ((!has_track)) {
    return;
  }
  BEN_TRACE_LINE(83);
  if (ps.playing) {
    ps.playing = false;
    player__stop_audio_proc(ps);
  } else {
    player__start_track_audio(ps, t);
  }
}

void player__cycle_shuffle(PlayerState& ps) {
  BEN_TRACE_FN("player__cycle_shuffle", "src/player.ben", 89);
  BEN_TRACE_LINE(90);
  if ((ps.shuffle_mode == ben::String("Off"))) {
    ps.shuffle_mode = ben::String("All");
  } else {
    if ((ps.shuffle_mode == ben::String("All"))) {
      ps.shuffle_mode = ben::String("Albums");
    } else {
      if ((ps.shuffle_mode == ben::String("Albums"))) {
        ps.shuffle_mode = ben::String("Spread");
      } else {
        ps.shuffle_mode = ben::String("Off");
      }
    }
  }
}

void player__cycle_repeat(PlayerState& ps) {
  BEN_TRACE_FN("player__cycle_repeat", "src/player.ben", 99);
  BEN_TRACE_LINE(100);
  if ((ps.repeat_mode == ben::String("Off"))) {
    ps.repeat_mode = ben::String("All");
  } else {
    if ((ps.repeat_mode == ben::String("All"))) {
      ps.repeat_mode = ben::String("Album");
    } else {
      if ((ps.repeat_mode == ben::String("Album"))) {
        ps.repeat_mode = ben::String("One");
      } else {
        ps.repeat_mode = ben::String("Off");
      }
    }
  }
}

int64_t player__next_track_index(int64_t cur_idx, int64_t count, int64_t delta, bool auto_advance, const PlayerState& ps) {
  BEN_TRACE_FN("player__next_track_index", "src/player.ben", 109);
  BEN_TRACE_LINE(110);
  if ((count <= static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(112);
  if ((auto_advance && (ps.repeat_mode == ben::String("One")))) {
    return cur_idx;
  }
  BEN_TRACE_LINE(114);
  if (((ps.shuffle_mode != ben::String("Off")) && (count > static_cast<int64_t>(2LL)))) {
    auto step = ((((ps.wave_tick * static_cast<int64_t>(7LL)) + (cur_idx * static_cast<int64_t>(3LL))) + static_cast<int64_t>(5LL)) % (count - static_cast<int64_t>(1LL)));
    if ((step < static_cast<int64_t>(0LL))) {
      step = (static_cast<int64_t>(0LL) - step);
    }
    return (((cur_idx + static_cast<int64_t>(1LL)) + step) % count);
  }
  BEN_TRACE_LINE(119);
  auto next_idx = (cur_idx + delta);
  BEN_TRACE_LINE(120);
  if ((next_idx < static_cast<int64_t>(0LL))) {
    if ((ps.repeat_mode == ben::String("Off"))) {
      return static_cast<int64_t>(0LL);
    }
    return (count - static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(124);
  if ((next_idx >= count)) {
    if (((ps.repeat_mode == ben::String("Off")) && auto_advance)) {
      return (-static_cast<int64_t>(1LL));
    }
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(128);
  return next_idx;
}

ben::String player__loudness_lufs(const Track& t) {
  BEN_TRACE_FN("player__loudness_lufs", "src/player.ben", 130);
  BEN_TRACE_LINE(131);
  if (((t.codec == ben::String("VGM")) || (t.codec == ben::String("SPC")))) {
    return ben::String("-14.2 LUFS");
  } else {
    if (((t.codec == ben::String("SID")) || (t.codec == ben::String("NSF")))) {
      return ben::String("-15.0 LUFS");
    }
  }
  BEN_TRACE_LINE(135);
  return ben::String("-14.0 LUFS");
}

void player__apply_eq_preset(PlayerState& ps, const ben::String& pname) {
  BEN_TRACE_FN("player__apply_eq_preset", "src/player.ben", 137);
  BEN_TRACE_LINE(138);
  { auto __ben_iter = player__default_eq_presets();
  for (const auto& p : __ben_iter) {
    if ((p.name == pname)) {
      ps.eq_preset = p.name;
      ps.eq_bands = p.bands;
      return;
    }
  } }
}

ben::String player__midi_note_name(int64_t midi) {
  BEN_TRACE_FN("player__midi_note_name", "src/player.ben", 144);
  BEN_TRACE_LINE(145);
  auto names = ben::make_arr_or_tup(ben::String("C-"), ben::String("C#"), ben::String("D-"), ben::String("D#"), ben::String("E-"), ben::String("F-"), ben::String("F#"), ben::String("G-"), ben::String("G#"), ben::String("A-"), ben::String("A#"), ben::String("B-"));
  BEN_TRACE_LINE(146);
  auto oct = ((midi / static_cast<int64_t>(12LL)) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(147);
  auto nm = names[(midi % static_cast<int64_t>(12LL))];
  BEN_TRACE_LINE(148);
  return (ben::to_str(nm) + ben::to_str(oct));
}

ben::Array<ChipChannel> player__snapshot_channels(const PlayerState& ps, const Track& t) {
  BEN_TRACE_FN("player__snapshot_channels", "src/player.ben", 150);
  BEN_TRACE_LINE(151);
  auto tk = ps.wave_tick;
  BEN_TRACE_LINE(152);
  auto notes = ben::make_arr_or_tup(static_cast<int64_t>(60LL), static_cast<int64_t>(64LL), static_cast<int64_t>(67LL), static_cast<int64_t>(72LL), static_cast<int64_t>(48LL), static_cast<int64_t>(55LL));
  BEN_TRACE_LINE(153);
  if (ps.playing) {
    notes = ben::make_arr_or_tup((static_cast<int64_t>(57LL) + ((tk * static_cast<int64_t>(3LL)) % static_cast<int64_t>(15LL))), (static_cast<int64_t>(62LL) + ((tk * static_cast<int64_t>(5LL)) % static_cast<int64_t>(12LL))), (static_cast<int64_t>(67LL) + ((tk * static_cast<int64_t>(2LL)) % static_cast<int64_t>(14LL))), (static_cast<int64_t>(45LL) + ((tk * static_cast<int64_t>(4LL)) % static_cast<int64_t>(10LL))), (static_cast<int64_t>(72LL) + ((tk * static_cast<int64_t>(7LL)) % static_cast<int64_t>(12LL))), (static_cast<int64_t>(36LL) + ((tk * static_cast<int64_t>(2LL)) % static_cast<int64_t>(8LL))));
  }
  BEN_TRACE_LINE(162);
  auto chip = ben::String("YM2612");
  BEN_TRACE_LINE(163);
  if ((t.codec == ben::String("SPC"))) {
    chip = ben::String("SPC700");
  } else {
    if ((t.codec == ben::String("NSF"))) {
      chip = ben::String("2A03");
    } else {
      if ((t.codec == ben::String("SID"))) {
        chip = ben::String("6581");
      } else {
        if ((t.codec == ben::String("MOD"))) {
          chip = ben::String("Paula");
        }
      }
    }
  }
  BEN_TRACE_LINE(171);
  auto vols = ben::make_arr_or_tup(static_cast<int64_t>(78LL), static_cast<int64_t>(64LL), static_cast<int64_t>(82LL), static_cast<int64_t>(55LL), static_cast<int64_t>(70LL), static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(172);
  if ((!ps.playing)) {
    vols = ben::make_arr_or_tup(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(174);
  return ben::make_arr_or_tup(ChipChannel{ben::String("CH1"), chip, ben::get_idx<0>(notes), player__midi_note_name(ben::get_idx<0>(notes)), ben::String("Lead FM"), ben::get_idx<0>(vols), false}, ChipChannel{ben::String("CH2"), chip, ben::get_idx<1>(notes), player__midi_note_name(ben::get_idx<1>(notes)), ben::String("Harmony"), ben::get_idx<1>(vols), false}, ChipChannel{ben::String("CH3"), chip, ben::get_idx<2>(notes), player__midi_note_name(ben::get_idx<2>(notes)), ben::String("Arp Pulse"), ben::get_idx<2>(vols), false}, ChipChannel{ben::String("CH4"), chip, ben::get_idx<3>(notes), player__midi_note_name(ben::get_idx<3>(notes)), ben::String("Slap Bass"), ben::get_idx<3>(vols), false}, ChipChannel{ben::String("PSG1"), ben::String("SN76489"), ben::get_idx<4>(notes), player__midi_note_name(ben::get_idx<4>(notes)), ben::String("Square 50%"), ben::get_idx<4>(vols), false}, ChipChannel{ben::String("NOISE"), ben::String("SN76489"), ben::get_idx<5>(notes), ben::String("N-14"), ben::String("Percussion"), ben::get_idx<5>(vols), false});
}

ben::Array<ben::String> player__mml_lines(const Track& t) {
  BEN_TRACE_FN("player__mml_lines", "src/player.ben", 183);
  BEN_TRACE_LINE(184);
  return ben::make_arr_or_tup((ben::String("; Kog MML Score — ") + ben::to_str(t.title) + ben::String(" (") + ben::to_str(t.codec) + ben::String(")")), (ben::String("#TITLE ") + ben::to_str(t.title)), (ben::String("#COMPOSER ") + ben::to_str(t.composer)), ben::String("#TEMPO 136"), ben::String("A t136 @12 v13 l8 o4 e g a>c <b g e4 | d e g a g2"), ben::String("B v10 l8 o3 c4 g4 a4 e4 | f4 c4 g2"), ben::String("C v11 l16 o5 e8g8 b8>d8 c8<a8 g4 | r4 e8g8 a4 b4"), ben::String("D v12 l8 o2 c8c8 >c8<c8 a8a8 >a8<a8 | f8f8 >f8<f8 g8g8 >g8<g8"));
}

