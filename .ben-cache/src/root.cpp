#include "ben_common.hpp"

void _print_help() {
  BEN_TRACE_FN("_print_help", "src/main.ben", 22);
  BEN_TRACE_LINE(23);
  ben::print(ben::String("Kog 0.11.4"));
  BEN_TRACE_LINE(24);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(25);
  ben::print(ben::String("Usage: kog [--gui | --tui | --server] [FILE...]"));
  BEN_TRACE_LINE(26);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(27);
  ben::print(ben::String("  --gui         Open the BenUI desktop app (Playlist, Equalizer, Channel Inspector)"));
  BEN_TRACE_LINE(28);
  ben::print(ben::String("  --tui         Open the terminal player"));
  BEN_TRACE_LINE(29);
  ben::print(ben::String("  --server      Serve the web app without a UI"));
  BEN_TRACE_LINE(30);
  ben::print(ben::String("  --help        Show this help"));
  BEN_TRACE_LINE(31);
  ben::print(ben::String("  --version     Show the version"));
  BEN_TRACE_LINE(32);
  ben::print(ben::String("  --background  Start the desktop app hidden in the tray"));
  BEN_TRACE_LINE(33);
  ben::print(ben::String("  --screenshot  Render initial UI frame to a PPM file and exit"));
  BEN_TRACE_LINE(34);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(35);
  ben::print(ben::String("  FILE...       Audio files (paths or file:// URIs) to play in the desktop app"));
}

ben::String _decode_file_uri(const ben::String& arg) {
  BEN_TRACE_FN("_decode_file_uri", "src/main.ben", 37);
  BEN_TRACE_LINE(38);
  auto p = arg;
  BEN_TRACE_LINE(39);
  if (ben::str_starts_with(p, ben::String("file://"))) {
    p = ben::ben_slice(p, static_cast<int64_t>(7LL), static_cast<int64_t>(p.size()));
  }
  BEN_TRACE_LINE(41);
  p = string__replace(p, ben::make_arr_or_tup(ben::String("%20"), ben::String(" ")));
  BEN_TRACE_LINE(42);
  p = string__replace(p, ben::make_arr_or_tup(ben::String("%23"), ben::String("#")));
  BEN_TRACE_LINE(43);
  p = string__replace(p, ben::make_arr_or_tup(ben::String("%25"), ben::String("%")));
  BEN_TRACE_LINE(44);
  return p;
}

Rect _node_rect(const UiTree& tree, const ben::String& action) {
  BEN_TRACE_FN("_node_rect", "src/main.ben", 46);
  BEN_TRACE_LINE(47);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((n.action == action)) {
      return n.rect;
    }
  } }
  BEN_TRACE_LINE(50);
  return Rect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
}

void _sort_tracks(ben::Array<Track>& trs, const ben::String& field, bool asc) {
  BEN_TRACE_FN("_sort_tracks", "src/main.ben", 52);
  BEN_TRACE_LINE(53);
  auto n = __ben_field_or_len(trs);
  BEN_TRACE_LINE(54);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(55);
  while ((i < n)) {
    auto j = (i + static_cast<int64_t>(1LL));
    while ((j < n)) {
      auto a = trs[i];
      auto b = trs[j];
      auto swap = false;
      if ((field == ben::String("Duration"))) {
        if (asc) {
          swap = (b.duration < a.duration);
        } else {
          swap = (b.duration > a.duration);
        }
      } else {
        if ((field == ben::String("Artist"))) {
          if (asc) {
            swap = (string__to_ascii_lower(b.artist) < string__to_ascii_lower(a.artist));
          } else {
            swap = (string__to_ascii_lower(b.artist) > string__to_ascii_lower(a.artist));
          }
        } else {
          if ((field == ben::String("Album"))) {
            if (asc) {
              swap = (string__to_ascii_lower(b.album) < string__to_ascii_lower(a.album));
            } else {
              swap = (string__to_ascii_lower(b.album) > string__to_ascii_lower(a.album));
            }
          } else {
            if ((field == ben::String("Codec"))) {
              if (asc) {
                swap = (string__to_ascii_lower(b.codec) < string__to_ascii_lower(a.codec));
              } else {
                swap = (string__to_ascii_lower(b.codec) > string__to_ascii_lower(a.codec));
              }
            } else {
              if (asc) {
                swap = (string__to_ascii_lower(b.title) < string__to_ascii_lower(a.title));
              } else {
                swap = (string__to_ascii_lower(b.title) > string__to_ascii_lower(a.title));
              }
            }
          }
        }
      }
      if (swap) {
        trs.set(i, b);
        trs.set(j, a);
      }
      j += static_cast<int64_t>(1LL);
    }
    i += static_cast<int64_t>(1LL);
  }
}

AppState _init_state(const LibraryStore& store, const ben::Array<Track>& extra_tracks) {
  BEN_TRACE_FN("_init_state", "src/main.ben", 92);
  BEN_TRACE_LINE(93);
  auto pls = library__load_playlists(store);
  BEN_TRACE_LINE(94);
  auto tracks = library__fallback_tracks();
  BEN_TRACE_LINE(95);
  auto pl_key = ben::String("queue");
  BEN_TRACE_LINE(96);
  auto pl_name = ben::String("Play Queue");
  BEN_TRACE_LINE(97);
  if ((__ben_field_or_len(extra_tracks) > static_cast<int64_t>(0LL))) {
    tracks = extra_tracks;
  } else {
    if ((__ben_field_or_len(pls) > static_cast<int64_t>(0LL))) {
      auto favs = library__load_playlist_tracks(store, ben::String("favorites"));
      if ((__ben_field_or_len(favs) > static_cast<int64_t>(0LL))) {
        tracks = ben::move(favs);
      }
    }
  }
  BEN_TRACE_LINE(105);
  auto albs = library__group_albums(tracks);
  BEN_TRACE_LINE(106);
  ben::Array<ben::String> expanded;
  BEN_TRACE_LINE(107);
  auto midi_dir = (ben::to_str(store.music_dir) + ben::String("/MIDI"));
  BEN_TRACE_LINE(108);
  if (fs__path_exists(midi_dir)) {
    expanded.push_back(ben::move(midi_dir));
  }
  BEN_TRACE_LINE(110);
  auto dentries = library__scan_dir(store.music_dir, ben::String(""), expanded);
  BEN_TRACE_LINE(112);
  auto cur = ben::get_idx<0>(library__fallback_tracks());
  BEN_TRACE_LINE(113);
  auto has_c = false;
  BEN_TRACE_LINE(114);
  if ((__ben_field_or_len(tracks) > static_cast<int64_t>(0LL))) {
    cur = ben::get_idx<0>(tracks);
    has_c = true;
  }
  BEN_TRACE_LINE(118);
  return AppState{static_cast<int64_t>(1120LL), static_cast<int64_t>(700LL), static_cast<int64_t>(0LL), true, true, true, false, ben::String("queue"), ben::move(pl_key), ben::move(pl_name), ben::String("grid"), ben::String("Title"), true, false, false, ben::String(""), ben::String(""), ben::String(""), ben::String(""), ben::String(""), store.music_dir, ben::move(expanded), ben::move(dentries), ben::move(pls), ben::move(tracks), ben::move(albs), static_cast<int64_t>(0LL), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(0LL), ben::move(cur), has_c, player__init_player(), ben::String("kbd"), ben::String("")};
}

void _refresh_dirs(AppState& st) {
  BEN_TRACE_FN("_refresh_dirs", "src/main.ben", 154);
  BEN_TRACE_LINE(155);
  st.dir_entries = library__scan_dir(st.current_dir, st.file_search, st.expanded_dirs);
}

void _select_playlist(AppState& st, const LibraryStore& store, const ben::String& key) {
  BEN_TRACE_FN("_select_playlist", "src/main.ben", 157);
  BEN_TRACE_LINE(158);
  st.active_playlist_key = key;
  BEN_TRACE_LINE(159);
  { auto __ben_iter = st.playlists;
  for (const auto& p : __ben_iter) {
    if ((p.key == key)) {
      st.active_playlist_name = p.name;
      break;
    }
  } }
  BEN_TRACE_LINE(163);
  st.tracks = library__load_playlist_tracks(store, key);
  BEN_TRACE_LINE(164);
  _sort_tracks(st.tracks, st.sort_field, st.sort_asc);
  BEN_TRACE_LINE(165);
  st.albums = library__group_albums(st.tracks);
  BEN_TRACE_LINE(166);
  st.selected_album_idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(167);
  st.opened_album_idx = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(168);
  st.selected_track_idx = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(169);
  st.active_tab = ben::String("queue");
  BEN_TRACE_LINE(170);
  st.scroll_y = static_cast<int64_t>(0LL);
}

void _play_at_index(AppState& st, int64_t idx) {
  BEN_TRACE_FN("_play_at_index", "src/main.ben", 172);
  BEN_TRACE_LINE(173);
  auto vis = ui_app___filtered_tracks(st);
  BEN_TRACE_LINE(174);
  if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(vis)))) {
    st.selected_track_idx = idx;
    st.current_track = vis[idx];
    st.has_current = true;
    player__start_track_audio(st.ps, st.current_track);
  }
}

void _step_track(AppState& st, int64_t delta, bool auto_adv) {
  BEN_TRACE_FN("_step_track", "src/main.ben", 180);
  BEN_TRACE_LINE(181);
  if ((__ben_field_or_len(st.tracks) == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(183);
  int64_t cur_idx = st.selected_track_idx;
  BEN_TRACE_LINE(184);
  if (st.has_current) {
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(st.tracks))) {
      if ((st.tracks[i].id == st.current_track.id)) {
        cur_idx = i;
        break;
      }
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(191);
  auto next_idx = player__next_track_index(cur_idx, __ben_field_or_len(st.tracks), delta, auto_adv, st.ps);
  BEN_TRACE_LINE(192);
  if ((next_idx < static_cast<int64_t>(0LL))) {
    st.ps.playing = false;
    st.ps.position_sec = static_cast<int64_t>(0LL);
    player__stop_audio_proc(st.ps);
    return;
  }
  BEN_TRACE_LINE(197);
  st.selected_track_idx = next_idx;
  BEN_TRACE_LINE(198);
  st.current_track = st.tracks[next_idx];
  BEN_TRACE_LINE(199);
  st.has_current = true;
  BEN_TRACE_LINE(200);
  player__start_track_audio(st.ps, st.current_track);
}

ben::String _strip_ico_prefix(const ben::String& raw) {
  BEN_TRACE_FN("_strip_ico_prefix", "src/main.ben", 202);
  BEN_TRACE_LINE(203);
  if (ben::str_starts_with(raw, ben::String("ico:"))) {
    auto rest = ben::ben_slice(raw, static_cast<int64_t>(4LL), static_cast<int64_t>(raw.size()));
    auto cidx = string__index_of(rest, ben::String(":"));
    if ((cidx >= static_cast<int64_t>(0LL))) {
      return ben::ben_slice(rest, (cidx + static_cast<int64_t>(1LL)), static_cast<int64_t>(rest.size()));
    }
  }
  BEN_TRACE_LINE(208);
  return raw;
}

bool _dispatch(AppState& st, const LibraryStore& store, const UiTree& tree, const ben::String& raw_act, int64_t mx, int64_t my) {
  BEN_TRACE_FN("_dispatch", "src/main.ben", 210);
  BEN_TRACE_LINE(211);
  auto act = _strip_ico_prefix(raw_act);
  BEN_TRACE_LINE(212);
  if (((act == ben::String("window:close")) || (act == ben::String("app:quit")))) {
    return true;
  } else {
    if ((act == ben::String("window:minimize"))) {
      ui__window_minimize();
      return false;
    } else {
      if ((act == ben::String("window:maximize"))) {
        ui__window_toggle_maximize();
        return false;
      } else {
        if ((act == ben::String("window:drag"))) {
          ui__window_start_move();
          return false;
        } else {
          if ((act == ben::String("menu:toggle"))) {
            st.show_menu = (!st.show_menu);
            st.show_sort_menu = false;
            return false;
          } else {
            if ((act == ben::String("menu:close"))) {
              st.show_menu = false;
              return false;
            } else {
              if ((act == ben::String("sort:menu"))) {
                st.show_sort_menu = (!st.show_sort_menu);
                st.show_menu = false;
                return false;
              } else {
                if ((act == ben::String("sort:close"))) {
                  st.show_sort_menu = false;
                  return false;
                } else {
                  if (((act == ben::String("menu:panel")) || (act == ben::String("modal:card")))) {
                    return false;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(240);
  st.show_menu = false;
  BEN_TRACE_LINE(241);
  st.show_sort_menu = false;
  BEN_TRACE_LINE(243);
  if ((act == ben::String("view:sidebar"))) {
    st.sidebar_visible = (!st.sidebar_visible);
  } else {
    if ((act == ben::String("view:mini"))) {
      st.mini_mode = (!st.mini_mode);
      if (st.mini_mode) {
        st.win_w = static_cast<int64_t>(520LL);
        st.win_h = static_cast<int64_t>(80LL);
      } else {
        st.win_w = static_cast<int64_t>(1120LL);
        st.win_h = static_cast<int64_t>(700LL);
      }
    } else {
      if ((act == ben::String("sec:files"))) {
        st.files_expanded = (!st.files_expanded);
      } else {
        if ((act == ben::String("sec:playlists"))) {
          st.playlists_expanded = (!st.playlists_expanded);
        } else {
          if ((act == ben::String("mode:rows"))) {
            st.view_mode = ben::String("rows");
          } else {
            if ((act == ben::String("mode:details"))) {
              st.view_mode = ben::String("details");
            } else {
              if ((act == ben::String("mode:grid"))) {
                st.view_mode = ben::String("grid");
              } else {
                if ((act == ben::String("mode:flow"))) {
                  st.view_mode = ben::String("flow");
                } else {
                  if ((act == ben::String("tab:home"))) {
                    st.active_tab = ben::String("home");
                    st.scroll_y = static_cast<int64_t>(0LL);
                  } else {
                    if ((act == ben::String("tab:queue"))) {
                      st.active_tab = ben::String("queue");
                      st.scroll_y = static_cast<int64_t>(0LL);
                    } else {
                      if ((act == ben::String("tab:equalizer"))) {
                        st.active_tab = ben::String("equalizer");
                        st.scroll_y = static_cast<int64_t>(0LL);
                      } else {
                        if ((act == ben::String("tab:inspector"))) {
                          st.active_tab = ben::String("inspector");
                          st.scroll_y = static_cast<int64_t>(0LL);
                        } else {
                          if ((act == ben::String("insp:mode:kbd"))) {
                            st.active_tab = ben::String("inspector");
                            st.insp_mode = ben::String("kbd");
                          } else {
                            if ((act == ben::String("insp:mode:mml"))) {
                              st.active_tab = ben::String("inspector");
                              st.insp_mode = ben::String("mml");
                            } else {
                              if ((act == ben::String("input:playlist_search"))) {
                                st.focus_input = ben::String("input:playlist_search");
                              } else {
                                if ((act == ben::String("input:file_search"))) {
                                  st.focus_input = ben::String("input:file_search");
                                } else {
                                  if ((act == ben::String("dir:home"))) {
                                    st.current_dir = store.music_dir;
                                    _refresh_dirs(st);
                                  } else {
                                    if ((act == ben::String("dir:refresh"))) {
                                      _refresh_dirs(st);
                                    } else {
                                      if (ben::str_starts_with(act, ben::String("dir:item:"))) {
                                        auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                        if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(st.dir_entries)))) {
                                          auto de = st.dir_entries[idx];
                                          if (de.is_dir) {
                                            if ((de.name == ben::String(".."))) {
                                              st.current_dir = de.path;
                                            } else {
                                              auto was_exp = false;
                                              ben::Array<ben::String> next_exp;
                                              { auto __ben_iter = st.expanded_dirs;
                                              for (const auto& ex : __ben_iter) {
                                                if ((ex == de.path)) {
                                                  was_exp = true;
                                                } else {
                                                  next_exp.push_back(ex);
                                                }
                                              } }
                                              if ((!was_exp)) {
                                                next_exp.push_back(de.path);
                                              }
                                              st.expanded_dirs = ben::move(next_exp);
                                            }
                                            _refresh_dirs(st);
                                          } else {
                                            auto tr = Track{de.path, de.name, ben::String("Local File"), fs__basename(st.current_dir), ben::String(""), library__codec_for_path(de.path), static_cast<int64_t>(164LL), de.path, false};
                                            st.tracks.push_back(tr);
                                            st.albums = library__group_albums(st.tracks);
                                            st.current_track = tr;
                                            st.has_current = true;
                                            player__start_track_audio(st.ps, tr);
                                          }
                                        }
                                      } else {
                                        if (ben::str_starts_with(act, ben::String("pl:sel:"))) {
                                          _select_playlist(st, store, ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size())));
                                        } else {
                                          if (ben::str_starts_with(act, ben::String("plbadge:"))) {
                                            _select_playlist(st, store, ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size())));
                                          } else {
                                            if ((act == ben::String("pl:new"))) {
                                              st.modal = ben::String("new_playlist");
                                              st.modal_input = ben::String("");
                                            } else {
                                              if ((act == ben::String("modal:about"))) {
                                                st.modal = ben::String("about");
                                              } else {
                                                if ((act == ben::String("modal:prefs"))) {
                                                  st.modal = ben::String("prefs");
                                                } else {
                                                  if ((act == ben::String("modal:close"))) {
                                                    st.modal = ben::String("");
                                                  } else {
                                                    if ((act == ben::String("modal:submit"))) {
                                                      auto nm = st.modal_input.trim();
                                                      if ((!nm.empty())) {
                                                        auto new_id = (__ben_field_or_len(st.playlists) + static_cast<int64_t>(10LL));
                                                        st.playlists.push_back(Playlist{new_id, (ben::String("pl:") + ben::to_str(new_id)), ben::move(nm), static_cast<int64_t>(0LL), ben::String("user")});
                                                      }
                                                      st.modal = ben::String("");
                                                    } else {
                                                      if ((act == ben::String("sort:dir"))) {
                                                        st.sort_asc = (!st.sort_asc);
                                                        _sort_tracks(st.tracks, st.sort_field, st.sort_asc);
                                                        st.albums = library__group_albums(st.tracks);
                                                      } else {
                                                        if (ben::str_starts_with(act, ben::String("sort:set:"))) {
                                                          st.sort_field = ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size()));
                                                          _sort_tracks(st.tracks, st.sort_field, st.sort_asc);
                                                          st.albums = library__group_albums(st.tracks);
                                                        } else {
                                                          if (ben::str_starts_with(act, ben::String("album:sel:"))) {
                                                            auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(10LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                            st.selected_album_idx = idx;
                                                            st.opened_album_idx = idx;
                                                            st.scroll_y = static_cast<int64_t>(0LL);
                                                            auto albs = library__group_albums(ui_app___filtered_tracks(st));
                                                            if ((((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(albs))) && (__ben_field_or_len(albs[idx].tracks) > static_cast<int64_t>(0LL)))) {
                                                              st.current_track = ben::get_idx<0>(albs[idx].tracks);
                                                              st.has_current = true;
                                                            }
                                                          } else {
                                                            if (ben::str_starts_with(act, ben::String("albcover:"))) {
                                                              auto parts = ben::str_split(act, ben::String(":"));
                                                              int64_t idx = static_cast<int64_t>(0LL);
                                                              if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
                                                                idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(parts))), static_cast<int64_t>(0LL));
                                                              }
                                                              st.selected_album_idx = idx;
                                                              st.opened_album_idx = idx;
                                                              st.scroll_y = static_cast<int64_t>(0LL);
                                                              auto albs = library__group_albums(ui_app___filtered_tracks(st));
                                                              if ((((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(albs))) && (__ben_field_or_len(albs[idx].tracks) > static_cast<int64_t>(0LL)))) {
                                                                st.current_track = ben::get_idx<0>(albs[idx].tracks);
                                                                st.has_current = true;
                                                              }
                                                            } else {
                                                              if ((act == ben::String("album:back"))) {
                                                                st.opened_album_idx = (-static_cast<int64_t>(1LL));
                                                                st.scroll_y = static_cast<int64_t>(0LL);
                                                              } else {
                                                                if (ben::str_starts_with(act, ben::String("album:track:"))) {
                                                                  auto parts = ben::str_split(act, ben::String(":"));
                                                                  int64_t aidx = static_cast<int64_t>(0LL);
                                                                  int64_t tidx = static_cast<int64_t>(0LL);
                                                                  if ((__ben_field_or_len(parts) >= static_cast<int64_t>(4LL))) {
                                                                    aidx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<2>(parts))), static_cast<int64_t>(0LL));
                                                                    tidx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<3>(parts))), static_cast<int64_t>(0LL));
                                                                  }
                                                                  auto albs = library__group_albums(ui_app___filtered_tracks(st));
                                                                  if (((((aidx >= static_cast<int64_t>(0LL)) && (aidx < __ben_field_or_len(albs))) && (tidx >= static_cast<int64_t>(0LL))) && (tidx < __ben_field_or_len(albs[aidx].tracks)))) {
                                                                    st.current_track = albs[aidx].tracks[tidx];
                                                                    st.has_current = true;
                                                                    player__start_track_audio(st.ps, st.current_track);
                                                                  }
                                                                } else {
                                                                  if (ben::str_starts_with(act, ben::String("album:play:"))) {
                                                                    auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                    auto albs = library__group_albums(ui_app___filtered_tracks(st));
                                                                    if ((((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(albs))) && (__ben_field_or_len(albs[idx].tracks) > static_cast<int64_t>(0LL)))) {
                                                                      st.current_track = ben::get_idx<0>(albs[idx].tracks);
                                                                      st.has_current = true;
                                                                      player__start_track_audio(st.ps, st.current_track);
                                                                    }
                                                                  } else {
                                                                    if ((act == ben::String("album:next"))) {
                                                                      auto albs = library__group_albums(ui_app___filtered_tracks(st));
                                                                      if ((__ben_field_or_len(albs) > static_cast<int64_t>(0LL))) {
                                                                        st.selected_album_idx = ((st.selected_album_idx + static_cast<int64_t>(1LL)) % __ben_field_or_len(albs));
                                                                      }
                                                                    } else {
                                                                      if (ben::str_starts_with(act, ben::String("play:idx:"))) {
                                                                        auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                        _play_at_index(st, idx);
                                                                      } else {
                                                                        if (ben::str_starts_with(act, ben::String("trcover:"))) {
                                                                          auto parts = ben::str_split(act, ben::String(":"));
                                                                          int64_t idx = static_cast<int64_t>(0LL);
                                                                          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
                                                                            idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(parts))), static_cast<int64_t>(0LL));
                                                                          }
                                                                          _play_at_index(st, idx);
                                                                        } else {
                                                                          if ((act == ben::String("player:cover"))) {
                                                                            st.active_tab = ben::String("inspector");
                                                                            st.scroll_y = static_cast<int64_t>(0LL);
                                                                          } else {
                                                                            if (ben::str_starts_with(act, ben::String("track:star:"))) {
                                                                              auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())))), (-static_cast<int64_t>(1LL)));
                                                                              if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(st.tracks)))) {
                                                                                auto t = st.tracks[idx];
                                                                                t.starred = (!t.starred);
                                                                                st.tracks.set(idx, t);
                                                                              }
                                                                            } else {
                                                                              if (ben::str_starts_with(act, ben::String("mix:"))) {
                                                                                st.active_tab = ben::String("queue");
                                                                                if ((__ben_field_or_len(st.tracks) > static_cast<int64_t>(0LL))) {
                                                                                  _play_at_index(st, static_cast<int64_t>(0LL));
                                                                                }
                                                                              } else {
                                                                                if ((act == ben::String("player:toggle"))) {
                                                                                  player__toggle_play(st.ps, st.current_track, st.has_current);
                                                                                } else {
                                                                                  if ((act == ben::String("player:stop"))) {
                                                                                    st.ps.playing = false;
                                                                                    st.ps.position_sec = static_cast<int64_t>(0LL);
                                                                                    player__stop_audio_proc(st.ps);
                                                                                  } else {
                                                                                    if ((act == ben::String("player:prev"))) {
                                                                                      _step_track(st, (-static_cast<int64_t>(1LL)), false);
                                                                                    } else {
                                                                                      if ((act == ben::String("player:next"))) {
                                                                                        _step_track(st, static_cast<int64_t>(1LL), false);
                                                                                      } else {
                                                                                        if ((act == ben::String("player:shuffle"))) {
                                                                                          player__cycle_shuffle(st.ps);
                                                                                        } else {
                                                                                          if ((act == ben::String("player:repeat"))) {
                                                                                            player__cycle_repeat(st.ps);
                                                                                          } else {
                                                                                            if ((act == ben::String("player:radio"))) {
                                                                                              st.ps.radio_active = (!st.ps.radio_active);
                                                                                            } else {
                                                                                              if ((act == ben::String("player:mute"))) {
                                                                                                st.ps.muted = (!st.ps.muted);
                                                                                              } else {
                                                                                                if ((act == ben::String("player:seek"))) {
                                                                                                  auto r = _node_rect(tree, ben::String("player:seek"));
                                                                                                  if ((((r.w > static_cast<int64_t>(0LL)) && st.has_current) && (st.current_track.duration > static_cast<int64_t>(0LL)))) {
                                                                                                    auto pct = (((mx - r.x) * static_cast<int64_t>(100LL)) / r.w);
                                                                                                    if ((pct < static_cast<int64_t>(0LL))) {
                                                                                                      pct = static_cast<int64_t>(0LL);
                                                                                                    }
                                                                                                    if ((pct > static_cast<int64_t>(100LL))) {
                                                                                                      pct = static_cast<int64_t>(100LL);
                                                                                                    }
                                                                                                    st.ps.position_sec = ((st.current_track.duration * pct) / static_cast<int64_t>(100LL));
                                                                                                  }
                                                                                                } else {
                                                                                                  if ((act == ben::String("player:volume"))) {
                                                                                                    auto r = _node_rect(tree, ben::String("player:volume"));
                                                                                                    if ((r.w > static_cast<int64_t>(0LL))) {
                                                                                                      auto pct = (((mx - r.x) * static_cast<int64_t>(100LL)) / r.w);
                                                                                                      if ((pct < static_cast<int64_t>(0LL))) {
                                                                                                        pct = static_cast<int64_t>(0LL);
                                                                                                      }
                                                                                                      if ((pct > static_cast<int64_t>(100LL))) {
                                                                                                        pct = static_cast<int64_t>(100LL);
                                                                                                      }
                                                                                                      st.ps.volume_pct = ben::move(pct);
                                                                                                      st.ps.muted = false;
                                                                                                    }
                                                                                                  } else {
                                                                                                    if ((act == ben::String("eq:toggle"))) {
                                                                                                      st.ps.eq_enabled = (!st.ps.eq_enabled);
                                                                                                    } else {
                                                                                                      if ((act == ben::String("eq:genre"))) {
                                                                                                        st.ps.eq_track_genre = (!st.ps.eq_track_genre);
                                                                                                      } else {
                                                                                                        if ((act == ben::String("eq:flat"))) {
                                                                                                          player__apply_eq_preset(st.ps, ben::String("Flat"));
                                                                                                        } else {
                                                                                                          if ((act == ben::String("eq:preset"))) {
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
                                                                                                            if ((act == ben::String("eq:canvas"))) {
                                                                                                              auto r = _node_rect(tree, ben::String("eq:canvas"));
                                                                                                              if (((r.w > static_cast<int64_t>(40LL)) && (r.h > static_cast<int64_t>(40LL)))) {
                                                                                                                auto col_w = ((r.w - static_cast<int64_t>(32LL)) / static_cast<int64_t>(10LL));
                                                                                                                auto band_i = ((mx - (r.x + static_cast<int64_t>(16LL))) / col_w);
                                                                                                                if ((band_i < static_cast<int64_t>(0LL))) {
                                                                                                                  band_i = static_cast<int64_t>(0LL);
                                                                                                                }
                                                                                                                if ((band_i > static_cast<int64_t>(9LL))) {
                                                                                                                  band_i = static_cast<int64_t>(9LL);
                                                                                                                }
                                                                                                                auto track_y0 = (r.y + static_cast<int64_t>(18LL));
                                                                                                                auto track_h = (r.h - static_cast<int64_t>(46LL));
                                                                                                                auto db = (static_cast<int64_t>(12LL) - (((my - track_y0) * static_cast<int64_t>(24LL)) / track_h));
                                                                                                                if ((db > static_cast<int64_t>(12LL))) {
                                                                                                                  db = static_cast<int64_t>(12LL);
                                                                                                                }
                                                                                                                if ((db < (-static_cast<int64_t>(12LL)))) {
                                                                                                                  db = (-static_cast<int64_t>(12LL));
                                                                                                                }
                                                                                                                st.ps.eq_bands.set(band_i, db);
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
  BEN_TRACE_LINE(485);
  return false;
}

int64_t _run_background_tray(const LibraryStore& store) {
  BEN_TRACE_FN("_run_background_tray", "src/main.ben", 487);
  BEN_TRACE_LINE(488);
  env__set_env(ben::String("KOG_START_HIDDEN"), ben::String("1"));
  BEN_TRACE_LINE(489);
  (void)(process__run_cmd(ben::String("gdbus"), ben::make_arr_or_tup(ben::String("call"), ben::String("--session"), ben::String("--dest"), ben::String("org.kde.StatusNotifierWatcher"), ben::String("--object-path"), ben::String("/StatusNotifierWatcher"), ben::String("--method"), ben::String("org.freedesktop.DBus.Peer.Ping"))));
  BEN_TRACE_LINE(495);
  auto pls = library__load_playlists(store);
  BEN_TRACE_LINE(496);
  ben::print((ben::String("kog: started hidden in tray (") + ben::to_str(__ben_field_or_len(pls)) + ben::String(" playlist(s), db=") + ben::to_str(store.db_path) + ben::String(")")));
  BEN_TRACE_LINE(497);
  return static_cast<int64_t>(0LL);
}

int64_t main_run() {
  BEN_TRACE_FN("main_run", "src/main.ben", 499);
  BEN_TRACE_LINE(500);
  auto args = ben::cli_args();
  BEN_TRACE_LINE(501);
  auto want_gui = false;
  BEN_TRACE_LINE(502);
  auto want_tui = false;
  BEN_TRACE_LINE(503);
  auto want_server = false;
  BEN_TRACE_LINE(504);
  auto want_bg = false;
  BEN_TRACE_LINE(505);
  auto shot_arg = ben::String("");
  BEN_TRACE_LINE(506);
  ben::Array<ben::String> file_args;
  BEN_TRACE_LINE(508);
  int64_t ai = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(509);
  while ((ai < __ben_field_or_len(args))) {
    auto a = args[ai];
    if (((a == ben::String("--help")) || (a == ben::String("-h")))) {
      _print_help();
      return static_cast<int64_t>(0LL);
    } else {
      if (((a == ben::String("--version")) || (a == ben::String("-V")))) {
        ben::print(ben::String("Kog 0.11.4"));
        return static_cast<int64_t>(0LL);
      } else {
        if ((a == ben::String("--gui"))) {
          want_gui = true;
        } else {
          if ((a == ben::String("--tui"))) {
            want_tui = true;
          } else {
            if ((a == ben::String("--server"))) {
              want_server = true;
            } else {
              if ((a == ben::String("--background"))) {
                want_bg = true;
              } else {
                if ((a == ben::String("--screenshot"))) {
                  if (((ai + static_cast<int64_t>(1LL)) < __ben_field_or_len(args))) {
                    shot_arg = args[(ai + static_cast<int64_t>(1LL))];
                    ai += static_cast<int64_t>(1LL);
                  }
                } else {
                  if ((!ben::str_starts_with(a, ben::String("-")))) {
                    file_args.push_back(a);
                  }
                }
              }
            }
          }
        }
      }
    }
    ai += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(533);
  int64_t mode_cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(534);
  if (want_gui) {
    mode_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(536);
  if (want_tui) {
    mode_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(538);
  if (want_server) {
    mode_cnt += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(540);
  if ((mode_cnt > static_cast<int64_t>(1LL))) {
    ben::print(ben::String("kog: choose only one of --gui, --tui, or --server"));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(544);
  if (((want_tui || want_server) && (__ben_field_or_len(file_args) > static_cast<int64_t>(0LL)))) {
    ben::print(ben::String("kog: files can only be opened in the desktop app (--gui)"));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(548);
  if (want_tui) {
    return tui__run_tui();
  }
  BEN_TRACE_LINE(551);
  if (want_server) {
    auto listen_env = ben::or_else(ben::env_get(ben::String("KOG_LISTEN")), ben::String(""));
    return server__run_server(listen_env);
  }
  BEN_TRACE_LINE(555);
  auto store = library__open_library();
  BEN_TRACE_LINE(556);
  if (want_bg) {
    return _run_background_tray(store);
  }
  BEN_TRACE_LINE(559);
  ben::Array<Track> extra_tracks;
  BEN_TRACE_LINE(560);
  { auto __ben_iter = file_args;
  for (const auto& raw_f : __ben_iter) {
    auto p = _decode_file_uri(raw_f);
    if ((!fs__path_exists(p))) {
      ben::print((ben::String("kog: can't find ") + ben::to_str(p)));
    } else {
      extra_tracks.push_back(Track{p, fs__basename(p), ben::String("Local File"), fs__basename(fs__parent_dir(p)), ben::String(""), library__codec_for_path(p), static_cast<int64_t>(160LL), p, false});
    }
  } }
  BEN_TRACE_LINE(567);
  auto st = _init_state(store, extra_tracks);
  BEN_TRACE_LINE(568);
  if (((__ben_field_or_len(extra_tracks) > static_cast<int64_t>(0LL)) && st.has_current)) {
    player__start_track_audio(st.ps, st.current_track);
  }
  BEN_TRACE_LINE(570);
  if ((!ben::or_else(ben::env_get(ben::String("KOG_OPEN_MENU")), ben::String("")).empty())) {
    st.show_menu = true;
  }
  BEN_TRACE_LINE(572);
  if ((!ben::or_else(ben::env_get(ben::String("KOG_OPEN_SORT")), ben::String("")).empty())) {
    st.show_sort_menu = true;
  }
  BEN_TRACE_LINE(574);
  auto ktab = ben::or_else(ben::env_get(ben::String("KOG_TAB")), ben::String(""));
  BEN_TRACE_LINE(575);
  if (((((ktab == ben::String("home")) || (ktab == ben::String("queue"))) || (ktab == ben::String("equalizer"))) || (ktab == ben::String("inspector")))) {
    st.active_tab = ben::move(ktab);
  } else {
    if ((ktab == ben::String("mml"))) {
      st.active_tab = ben::String("inspector");
      st.insp_mode = ben::String("mml");
    }
  }
  BEN_TRACE_LINE(580);
  auto kview = ben::or_else(ben::env_get(ben::String("KOG_VIEW")), ben::String(""));
  BEN_TRACE_LINE(581);
  if (((((kview == ben::String("rows")) || (kview == ben::String("details"))) || (kview == ben::String("grid"))) || (kview == ben::String("flow")))) {
    st.view_mode = ben::move(kview);
  }
  BEN_TRACE_LINE(583);
  if ((!ben::or_else(ben::env_get(ben::String("KOG_MINI")), ben::String("")).empty())) {
    st.mini_mode = true;
    st.win_w = static_cast<int64_t>(520LL);
    st.win_h = static_cast<int64_t>(80LL);
  }
  BEN_TRACE_LINE(587);
  auto kmodal = ben::or_else(ben::env_get(ben::String("KOG_MODAL")), ben::String(""));
  BEN_TRACE_LINE(588);
  if ((!kmodal.empty())) {
    st.modal = ben::move(kmodal);
  }
  BEN_TRACE_LINE(591);
  if ((!shot_arg.empty())) {
    auto c = ui__canvas_new(st.win_w, st.win_h);
    auto tree = ui_app__build_tree(st);
    ui_app__render_with_overlays(c, tree, st, ben::String(""));
    (void)(ui__save_ppm(c, shot_arg));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(598);
  auto is_shot = (!ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String("")).empty());
  BEN_TRACE_LINE(599);
  auto quit = false;
  BEN_TRACE_LINE(601);
  if (ui__window_open_app(ben::String("Kog"), ben::String("org.kog.player"), true)) {
    auto init_w = ui__window_width();
    auto init_h = ui__window_height();
    if (((init_w >= static_cast<int64_t>(480LL)) && (init_h >= static_cast<int64_t>(360LL)))) {
      st.win_w = ben::move(init_w);
      st.win_h = ben::move(init_h);
    }
    auto canvas = ui__canvas_new(st.win_w, st.win_h);
    auto dirty = true;
    auto hovered = ben::String("");
    auto tree = ui_app__build_tree(st);
    int64_t tick_ms = static_cast<int64_t>(0LL);
    while ((!quit)) {
      if (dirty) {
        tree = ui_app__build_tree(st);
        if ((!st.mini_mode)) {
          st.scroll_y = ui__ui_scroll_value(tree);
        }
        ui_app__render_with_overlays(canvas, tree, st, hovered);
        (void)(ui__window_present(canvas));
        dirty = false;
      }
      int64_t ev = (-static_cast<int64_t>(1LL));
      if (is_shot) {
        ev = ui__window_wait_event();
      } else {
        ev = ui__window_wait_event_timeout(static_cast<int64_t>(200LL));
      }
      if ((ev == static_cast<int64_t>(0LL))) {
        if ((st.ps.playing && st.has_current)) {
          st.ps.wave_tick += static_cast<int64_t>(1LL);
          tick_ms += static_cast<int64_t>(200LL);
          if ((tick_ms >= static_cast<int64_t>(1000LL))) {
            tick_ms = static_cast<int64_t>(0LL);
            st.ps.position_sec += static_cast<int64_t>(1LL);
            if (((st.current_track.duration > static_cast<int64_t>(0LL)) && (st.ps.position_sec >= st.current_track.duration))) {
              _step_track(st, static_cast<int64_t>(1LL), true);
            }
          }
          dirty = true;
        }
      } else {
        if ((ev < static_cast<int64_t>(0LL))) {
          quit = true;
        } else {
          if ((ev == static_cast<int64_t>(1LL))) {
            auto mx = ui__mouse_x();
            auto my = ui__mouse_y();
            auto act = ui__hit_test(tree, mx, my);
            if (((((act != ben::String("input:playlist_search")) && (act != ben::String("input:file_search"))) && (act != ben::String("ico:edit-find-light:input:playlist_search"))) && (act != ben::String("ico:edit-find-light:input:file_search")))) {
              st.focus_input = ben::String("");
            }
            if (_dispatch(st, store, tree, act, mx, my)) {
              quit = true;
            }
            dirty = true;
          } else {
            if ((ev == static_cast<int64_t>(2LL))) {
              auto nw = ui__window_width();
              auto nh = ui__window_height();
              if (((nw >= static_cast<int64_t>(420LL)) && (nh >= static_cast<int64_t>(120LL)))) {
                st.win_w = nw;
                st.win_h = nh;
                ui__canvas_resize(canvas, st.win_w, st.win_h);
                dirty = true;
              }
            } else {
              if ((ev == static_cast<int64_t>(3LL))) {
                st.scroll_y += ui__ui_scroll_dy();
                if ((st.scroll_y < static_cast<int64_t>(0LL))) {
                  st.scroll_y = static_cast<int64_t>(0LL);
                }
                dirty = true;
              } else {
                if ((ev == static_cast<int64_t>(4LL))) {
                  auto kc = ui__key_code();
                  auto ch = ui__key_char();
                  if ((kc == static_cast<int64_t>(1LL))) {
                    if ((((st.show_menu || st.show_sort_menu) || (!st.modal.empty())) || (!st.focus_input.empty()))) {
                      st.show_menu = false;
                      st.show_sort_menu = false;
                      st.modal = ben::String("");
                      st.focus_input = ben::String("");
                    } else {
                      if ((st.opened_album_idx >= static_cast<int64_t>(0LL))) {
                        st.opened_album_idx = (-static_cast<int64_t>(1LL));
                        st.scroll_y = static_cast<int64_t>(0LL);
                      }
                    }
                    dirty = true;
                  } else {
                    if (((((kc == static_cast<int64_t>(14LL)) && (st.opened_album_idx >= static_cast<int64_t>(0LL))) && st.modal.empty()) && st.focus_input.empty())) {
                      st.opened_album_idx = (-static_cast<int64_t>(1LL));
                      st.scroll_y = static_cast<int64_t>(0LL);
                      dirty = true;
                    } else {
                      if ((((!st.modal.empty()) && (st.modal != ben::String("about"))) && (st.modal != ben::String("prefs")))) {
                        if ((kc == static_cast<int64_t>(28LL))) {
                          (void)(_dispatch(st, store, tree, ben::String("modal:submit"), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
                        } else {
                          st.modal_input = ui__key_edit(st.modal_input, kc, ch);
                        }
                        dirty = true;
                      } else {
                        if ((st.focus_input == ben::String("input:playlist_search"))) {
                          st.playlist_search = ui__key_edit(st.playlist_search, kc, ch);
                          dirty = true;
                        } else {
                          if ((st.focus_input == ben::String("input:file_search"))) {
                            st.file_search = ui__key_edit(st.file_search, kc, ch);
                            _refresh_dirs(st);
                            dirty = true;
                          } else {
                            if ((kc == static_cast<int64_t>(57LL))) {
                              (void)(_dispatch(st, store, tree, ben::String("player:toggle"), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
                              dirty = true;
                            }
                          }
                        }
                      }
                    }
                  }
                } else {
                  if ((ev == static_cast<int64_t>(5LL))) {
                    auto nhov = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                    if ((nhov != hovered)) {
                      hovered = nhov;
                      dirty = true;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
    player__stop_audio_proc(st.ps);
  } else {
    ben::print((ben::String("kog-ben: ready (") + ben::to_str(__ben_field_or_len(st.playlists)) + ben::String(" playlist(s), ") + ben::to_str(__ben_field_or_len(st.tracks)) + ben::String(" tracks)")));
  }
  BEN_TRACE_LINE(703);
  return static_cast<int64_t>(0LL);
}

