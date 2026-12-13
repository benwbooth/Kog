#include "ben_common.hpp"

bool library__is_audio_ext(const ben::String& name) {
  BEN_TRACE_FN("library__is_audio_ext", "src/library.ben", 47);
  BEN_TRACE_LINE(48);
  auto low = string__to_ascii_lower(name);
  BEN_TRACE_LINE(49);
  auto exts = ben::make_arr_or_tup(ben::String(".vgm"), ben::String(".vgz"), ben::String(".spc"), ben::String(".nsf"), ben::String(".nsfe"), ben::String(".sid"), ben::String(".gym"), ben::String(".hes"), ben::String(".kss"), ben::String(".ay"), ben::String(".gbs"), ben::String(".sap"), ben::String(".mid"), ben::String(".midi"), ben::String(".mod"), ben::String(".xm"), ben::String(".it"), ben::String(".s3m"), ben::String(".fur"), ben::String(".ahx"), ben::String(".hvl"), ben::String(".psf"), ben::String(".usf"), ben::String(".gsf"), ben::String(".2sf"), ben::String(".mp3"), ben::String(".flac"), ben::String(".ogg"), ben::String(".opus"), ben::String(".wav"), ben::String(".m4a"), ben::String(".aac"), ben::String(".m3u"));
  BEN_TRACE_LINE(50);
  { auto __ben_iter = exts;
  for (const auto& e : __ben_iter) {
    if (ben::str_ends_with(low, e)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(53);
  return false;
}

ben::String library__codec_for_path(const ben::String& path) {
  BEN_TRACE_FN("library__codec_for_path", "src/library.ben", 55);
  BEN_TRACE_LINE(56);
  auto low = string__to_ascii_lower(path);
  BEN_TRACE_LINE(57);
  if ((ben::str_ends_with(low, ben::String(".vgm")) || ben::str_ends_with(low, ben::String(".vgz")))) {
    return ben::String("VGM");
  } else {
    if (ben::str_ends_with(low, ben::String(".spc"))) {
      return ben::String("SPC");
    } else {
      if ((ben::str_ends_with(low, ben::String(".nsf")) || ben::str_ends_with(low, ben::String(".nsfe")))) {
        return ben::String("NSF");
      } else {
        if (ben::str_ends_with(low, ben::String(".sid"))) {
          return ben::String("SID");
        } else {
          if ((ben::str_ends_with(low, ben::String(".mid")) || ben::str_ends_with(low, ben::String(".midi")))) {
            return ben::String("MIDI");
          } else {
            if ((((ben::str_ends_with(low, ben::String(".mod")) || ben::str_ends_with(low, ben::String(".xm"))) || ben::str_ends_with(low, ben::String(".it"))) || ben::str_ends_with(low, ben::String(".s3m")))) {
              return ben::String("MOD");
            } else {
              if (ben::str_ends_with(low, ben::String(".fur"))) {
                return ben::String("FUR");
              } else {
                if (ben::str_ends_with(low, ben::String(".flac"))) {
                  return ben::String("FLAC");
                } else {
                  if (ben::str_ends_with(low, ben::String(".mp3"))) {
                    return ben::String("MP3");
                  } else {
                    if ((ben::str_ends_with(low, ben::String(".ogg")) || ben::str_ends_with(low, ben::String(".opus")))) {
                      return ben::String("OGG");
                    } else {
                      if (ben::str_ends_with(low, ben::String(".wav"))) {
                        return ben::String("WAV");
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
  BEN_TRACE_LINE(79);
  return ben::String("CHIP");
}

ben::String library__default_music_dir() {
  BEN_TRACE_FN("library__default_music_dir", "src/library.ben", 81);
  BEN_TRACE_LINE(82);
  auto home = ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(83);
  auto cfg = (ben::to_str(home) + ben::String("/.config/kog/music-directory"));
  BEN_TRACE_LINE(84);
  if (fs__path_exists(cfg)) {
    auto txt = ben::or_else(fs__read_text(cfg), ben::String("")).trim();
    if (((!txt.empty()) && fs__path_exists(txt))) {
      return txt;
    }
  }
  BEN_TRACE_LINE(88);
  if (fs__path_exists(ben::String("/mnt/stuff/Music"))) {
    return ben::String("/mnt/stuff/Music");
  }
  BEN_TRACE_LINE(90);
  if (fs__path_exists((ben::to_str(home) + ben::String("/Music")))) {
    return (ben::to_str(home) + ben::String("/Music"));
  }
  BEN_TRACE_LINE(92);
  return home;
}

LibraryStore library__open_library() {
  BEN_TRACE_FN("library__open_library", "src/library.ben", 94);
  BEN_TRACE_LINE(95);
  auto home = ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/home/ben"));
  BEN_TRACE_LINE(96);
  auto custom_dir = ben::or_else(ben::env_get(ben::String("KOG_DATA_DIR")), ben::String(""));
  BEN_TRACE_LINE(97);
  auto mdir = library__default_music_dir();
  BEN_TRACE_LINE(98);
  if ((!custom_dir.empty())) {
    (void)(fs__mkdir_p(custom_dir));
    auto dbp = (ben::to_str(custom_dir) + ben::String("/kog.db"));
    auto db = sqlite__open(dbp);
    if (sqlite__is_open(db)) {
      (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS playlists (id INTEGER PRIMARY KEY AUTOINCREMENT, name TEXT NOT NULL UNIQUE, position INTEGER NOT NULL);")));
      (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS playlist_entries (id INTEGER PRIMARY KEY AUTOINCREMENT, playlist_id INTEGER NOT NULL, position INTEGER NOT NULL, kind TEXT NOT NULL, path TEXT NOT NULL, entry TEXT NOT NULL DEFAULT '', fragment TEXT);")));
      (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS stars (locator TEXT PRIMARY KEY, kind TEXT NOT NULL DEFAULT '', path TEXT NOT NULL DEFAULT '', entry TEXT NOT NULL DEFAULT '', fragment TEXT, starred_at INTEGER NOT NULL DEFAULT 0);")));
    }
    return LibraryStore{ben::move(dbp), mdir, ben::move(db), false};
  }
  BEN_TRACE_LINE(108);
  auto real_dbp = (ben::to_str(home) + ben::String("/.local/share/kog/kog.db"));
  BEN_TRACE_LINE(109);
  if (fs__path_exists(real_dbp)) {
    auto db = sqlite__open(real_dbp);
    return LibraryStore{ben::move(real_dbp), mdir, ben::move(db), true};
  }
  BEN_TRACE_LINE(113);
  auto local_dir = (ben::to_str(home) + ben::String("/.local/share/kog-ben"));
  BEN_TRACE_LINE(114);
  (void)(fs__mkdir_p(local_dir));
  BEN_TRACE_LINE(115);
  auto dbp = (ben::to_str(local_dir) + ben::String("/kog.db"));
  BEN_TRACE_LINE(116);
  auto db = sqlite__open(dbp);
  BEN_TRACE_LINE(117);
  return LibraryStore{ben::move(dbp), ben::move(mdir), ben::move(db), false};
}

ben::Array<Playlist> library__fallback_playlists() {
  BEN_TRACE_FN("library__fallback_playlists", "src/library.ben", 119);
  BEN_TRACE_LINE(120);
  return ben::make_arr_or_tup(Playlist{(-static_cast<int64_t>(1LL)), ben::String("favorites"), ben::String("Favorites"), static_cast<int64_t>(19LL), ben::String("special")}, Playlist{(-static_cast<int64_t>(2LL)), ben::String("history"), ben::String("History"), static_cast<int64_t>(192LL), ben::String("special")}, Playlist{static_cast<int64_t>(1LL), ben::String("pl:1"), ben::String("Arcade Classics"), static_cast<int64_t>(1018LL), ben::String("user")}, Playlist{static_cast<int64_t>(2LL), ben::String("pl:2"), ben::String("Chip - MSX (PSG, SCC+)"), static_cast<int64_t>(3865LL), ben::String("user")}, Playlist{static_cast<int64_t>(3LL), ben::String("pl:3"), ben::String("Chip - Yamaha FM (Genesis)"), static_cast<int64_t>(676LL), ben::String("user")}, Playlist{static_cast<int64_t>(4LL), ben::String("pl:4"), ben::String("Commodore 64 Classics"), static_cast<int64_t>(1000LL), ben::String("user")}, Playlist{static_cast<int64_t>(5LL), ben::String("pl:5"), ben::String("Composer - Hiroki Kikuta"), static_cast<int64_t>(124LL), ben::String("user")}, Playlist{static_cast<int64_t>(6LL), ben::String("pl:6"), ben::String("Composer - Michiru Yamane"), static_cast<int64_t>(729LL), ben::String("user")}, Playlist{static_cast<int64_t>(7LL), ben::String("pl:7"), ben::String("Composer - Nobuo Uematsu"), static_cast<int64_t>(1292LL), ben::String("user")}, Playlist{static_cast<int64_t>(8LL), ben::String("pl:8"), ben::String("Composer - Yuzo Koshiro"), static_cast<int64_t>(825LL), ben::String("user")}, Playlist{static_cast<int64_t>(9LL), ben::String("pl:9"), ben::String("Era - 16-bit"), static_cast<int64_t>(583LL), ben::String("user")}, Playlist{static_cast<int64_t>(10LL), ben::String("pl:10"), ben::String("Era - 8-bit"), static_cast<int64_t>(1483LL), ben::String("user")}, Playlist{static_cast<int64_t>(11LL), ben::String("pl:11"), ben::String("Game Boy Classics"), static_cast<int64_t>(1021LL), ben::String("user")}, Playlist{static_cast<int64_t>(12LL), ben::String("pl:12"), ben::String("NES Classics"), static_cast<int64_t>(1007LL), ben::String("user")}, Playlist{static_cast<int64_t>(13LL), ben::String("pl:13"), ben::String("SNES Classics"), static_cast<int64_t>(1017LL), ben::String("user")});
}

ben::Array<Playlist> library__load_playlists(const LibraryStore& store) {
  BEN_TRACE_FN("library__load_playlists", "src/library.ben", 138);
  BEN_TRACE_LINE(139);
  if ((!sqlite__is_open(store.db))) {
    return library__fallback_playlists();
  }
  BEN_TRACE_LINE(141);
  ben::Array<Playlist> out;
  BEN_TRACE_LINE(142);
  int64_t fav_cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(143);
  auto fav_rows = sqlite__query(store.db, ben::String("SELECT COUNT(*) FROM stars;"));
  BEN_TRACE_LINE(144);
  if (((__ben_field_or_len(fav_rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(fav_rows)) > static_cast<int64_t>(0LL)))) {
    fav_cnt = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(ben::get_idx<0>(fav_rows)))), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(146);
  out.push_back(Playlist{(-static_cast<int64_t>(1LL)), ben::String("favorites"), ben::String("Favorites"), fav_cnt, ben::String("special")});
  BEN_TRACE_LINE(148);
  int64_t hist_cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(149);
  auto hist_rows = sqlite__query(store.db, ben::String("SELECT COUNT(*) FROM plays;"));
  BEN_TRACE_LINE(150);
  if (((__ben_field_or_len(hist_rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(hist_rows)) > static_cast<int64_t>(0LL)))) {
    hist_cnt = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(ben::get_idx<0>(hist_rows)))), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(152);
  out.push_back(Playlist{(-static_cast<int64_t>(2LL)), ben::String("history"), ben::String("History"), hist_cnt, ben::String("special")});
  BEN_TRACE_LINE(154);
  auto pl_rows = sqlite__query(store.db, ben::String("SELECT p.id, p.name, (SELECT COUNT(*) FROM playlist_entries e WHERE e.playlist_id = p.id) FROM playlists p ORDER BY p.position, p.id LIMIT 42;"));
  BEN_TRACE_LINE(155);
  { auto __ben_iter = pl_rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(3LL))) {
      auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(r))), static_cast<int64_t>(0LL));
      auto pname = ben::get_idx<1>(r);
      auto cnt = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<2>(r))), static_cast<int64_t>(0LL));
      out.push_back(Playlist{pid, (ben::String("pl:") + ben::to_str(pid)), pname, cnt, ben::String("user")});
    }
  } }
  BEN_TRACE_LINE(162);
  if ((__ben_field_or_len(out) <= static_cast<int64_t>(2LL))) {
    return library__fallback_playlists();
  }
  BEN_TRACE_LINE(164);
  return out;
}

ben::Array<Track> library__fallback_tracks() {
  BEN_TRACE_FN("library__fallback_tracks", "src/library.ben", 166);
  BEN_TRACE_LINE(167);
  return ben::make_arr_or_tup(Track{ben::String("t1"), ben::String("Streets of Rage — Moon Beach"), ben::String("Yuzo Koshiro"), ben::String("Bare Knuckle (YM2612)"), ben::String("Yuzo Koshiro"), ben::String("VGM"), static_cast<int64_t>(152LL), ben::String("/mnt/stuff/Music/Chiptune/BareKnuckle/03_Moon_Beach.vgz"), true}, Track{ben::String("t2"), ben::String("Green Hill Zone (Act 1)"), ben::String("Masato Nakamura"), ben::String("Sonic the Hedgehog"), ben::String("Masato Nakamura"), ben::String("VGM"), static_cast<int64_t>(118LL), ben::String("/mnt/stuff/Music/Chiptune/Sonic/01_Green_Hill.vgz"), true}, Track{ben::String("t3"), ben::String("Dr. Wily Stage 1"), ben::String("Takashi Tateishi"), ben::String("Mega Man 2 (2A03)"), ben::String("Takashi Tateishi"), ben::String("NSF"), static_cast<int64_t>(134LL), ben::String("/mnt/stuff/Music/Chiptune/MegaMan2/08_Wily1.nsf"), false}, Track{ben::String("t4"), ben::String("Corridors of Time"), ben::String("Yasunori Mitsuda"), ben::String("Chrono Trigger (SPC700)"), ben::String("Yasunori Mitsuda"), ben::String("SPC"), static_cast<int64_t>(181LL), ben::String("/mnt/stuff/Music/Soundtracks/ChronoTrigger/22_Corridors_of_Time.spc"), true}, Track{ben::String("t5"), ben::String("Monty on the Run (Main)"), ben::String("Rob Hubbard"), ben::String("C64 SID Collection"), ben::String("Rob Hubbard"), ben::String("SID"), static_cast<int64_t>(196LL), ben::String("/mnt/stuff/Music/Chiptune/C64/Monty_on_the_Run.sid"), true}, Track{ben::String("t6"), ben::String("Space Manbow — Level 1"), ben::String("Konami Kukeiha Club"), ben::String("MSX2 SCC+ Classics"), ben::String("Tsuyoshi Sekito"), ben::String("VGM"), static_cast<int64_t>(145LL), ben::String("/mnt/stuff/Music/Chiptune/MSX/Space_Manbow_01.vgz"), false}, Track{ben::String("t7"), ben::String("Bloody Tears"), ben::String("Kenichi Matsubara"), ben::String("Castlevania II"), ben::String("Kenichi Matsubara"), ben::String("NSF"), static_cast<int64_t>(109LL), ben::String("/mnt/stuff/Music/Chiptune/Castlevania2/03_Bloody_Tears.nsf"), true}, Track{ben::String("t8"), ben::String("Stickerbrush Symphony"), ben::String("David Wise"), ben::String("Donkey Kong Country 2"), ben::String("David Wise"), ben::String("SPC"), static_cast<int64_t>(224LL), ben::String("/mnt/stuff/Music/Soundtracks/DKC2/17_Stickerbrush.spc"), true}, Track{ben::String("t9"), ben::String("OutRun — Magical Sound Shower"), ben::String("Hiroshi Kawaguchi"), ben::String("Sega Arcade YM2151"), ben::String("Hiroshi Kawaguchi"), ben::String("VGM"), static_cast<int64_t>(173LL), ben::String("/mnt/stuff/Music/Chiptune/Arcade/OutRun_01.vgz"), false}, Track{ben::String("t10"), ben::String("Terra's Theme"), ben::String("Nobuo Uematsu"), ben::String("Final Fantasy VI"), ben::String("Nobuo Uematsu"), ben::String("SPC"), static_cast<int64_t>(215LL), ben::String("/mnt/stuff/Music/Soundtracks/FF6/02_Terras_Theme.spc"), true});
}

Track library___track_from_path(const ben::String& path, bool starred) {
  BEN_TRACE_FN("library___track_from_path", "src/library.ben", 180);
  BEN_TRACE_LINE(181);
  auto base = fs__basename(path);
  BEN_TRACE_LINE(182);
  auto title = base;
  BEN_TRACE_LINE(183);
  auto dot = ben::str_rfind(base, ben::String("."));
  BEN_TRACE_LINE(184);
  if ((dot > static_cast<int64_t>(0LL))) {
    title = ben::ben_slice(base, static_cast<int64_t>(0LL), dot);
  }
  BEN_TRACE_LINE(186);
  title = string__replace(title, ben::make_arr_or_tup(ben::String("_"), ben::String(" ")));
  BEN_TRACE_LINE(187);
  auto parent = fs__basename(fs__parent_dir(path));
  BEN_TRACE_LINE(188);
  auto album = ben::move(parent);
  BEN_TRACE_LINE(189);
  if ((album.empty() || (album == ben::String(".")))) {
    album = ben::String("Local Folder");
  }
  BEN_TRACE_LINE(191);
  auto codec = library__codec_for_path(path);
  BEN_TRACE_LINE(192);
  return Track{path, ben::move(title), ben::String("Chiptune / Local"), ben::move(album), ben::String(""), ben::move(codec), static_cast<int64_t>(148LL), path, starred};
}

ben::Array<Track> library__load_playlist_tracks(const LibraryStore& store, const ben::String& pl_key) {
  BEN_TRACE_FN("library__load_playlist_tracks", "src/library.ben", 194);
  BEN_TRACE_LINE(195);
  if ((!sqlite__is_open(store.db))) {
    return library__fallback_tracks();
  }
  BEN_TRACE_LINE(197);
  ben::Array<Track> out;
  BEN_TRACE_LINE(198);
  if ((pl_key == ben::String("favorites"))) {
    auto rows = sqlite__query(store.db, ben::String("SELECT path, entry FROM stars ORDER BY starred_at DESC LIMIT 80;"));
    { auto __ben_iter = rows;
    for (const auto& r : __ben_iter) {
      if (((__ben_field_or_len(r) >= static_cast<int64_t>(1LL)) && (!ben::get_idx<0>(r).empty()))) {
        auto p = ben::get_idx<0>(r);
        if (((__ben_field_or_len(r) >= static_cast<int64_t>(2LL)) && (!ben::get_idx<1>(r).empty()))) {
          p = (ben::to_str(ben::get_idx<0>(r)) + ben::String(" :: ") + ben::to_str(ben::get_idx<1>(r)));
        }
        out.push_back(library___track_from_path(p, true));
      }
    } }
  } else {
    if ((pl_key == ben::String("history"))) {
      auto rows = sqlite__query(store.db, ben::String("SELECT path, title, artist, album, codec, length_ms FROM plays ORDER BY played_at DESC LIMIT 80;"));
      { auto __ben_iter = rows;
      for (const auto& r : __ben_iter) {
        if ((__ben_field_or_len(r) >= static_cast<int64_t>(6LL))) {
          auto p = ben::get_idx<0>(r);
          auto title = ben::get_idx<1>(r);
          if (title.empty()) {
            title = fs__basename(p);
          }
          auto artist = ben::get_idx<2>(r);
          if (artist.empty()) {
            artist = ben::String("Unknown Artist");
          }
          auto album = ben::get_idx<3>(r);
          if (album.empty()) {
            album = fs__basename(fs__parent_dir(p));
          }
          auto codec = ben::get_idx<4>(r);
          if (codec.empty()) {
            codec = library__codec_for_path(p);
          }
          auto dur = (ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<5>(r))), static_cast<int64_t>(120000LL)) / static_cast<int64_t>(1000LL));
          out.push_back(Track{p, title, artist, album, artist, codec, dur, p, false});
        }
      } }
    } else {
      if (ben::str_starts_with(pl_key, ben::String("pl:"))) {
        auto pid = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(pl_key, static_cast<int64_t>(3LL), static_cast<int64_t>(pl_key.size())))), static_cast<int64_t>(0LL));
        auto rows = sqlite__query(store.db, (ben::String("SELECT path, entry FROM playlist_entries WHERE playlist_id = ") + ben::to_str(pid) + ben::String(" ORDER BY position LIMIT 80;")));
        { auto __ben_iter = rows;
        for (const auto& r : __ben_iter) {
          if (((__ben_field_or_len(r) >= static_cast<int64_t>(1LL)) && (!ben::get_idx<0>(r).empty()))) {
            auto p = ben::get_idx<0>(r);
            if (((__ben_field_or_len(r) >= static_cast<int64_t>(2LL)) && (!ben::get_idx<1>(r).empty()))) {
              p = (ben::to_str(ben::get_idx<0>(r)) + ben::String(" :: ") + ben::to_str(ben::get_idx<1>(r)));
            }
            out.push_back(library___track_from_path(p, false));
          }
        } }
      }
    }
  }
  BEN_TRACE_LINE(234);
  if (out.empty()) {
    return library__fallback_tracks();
  }
  BEN_TRACE_LINE(236);
  return out;
}

ben::Array<AlbumGroup> library__group_albums(const ben::Array<Track>& tracks) {
  BEN_TRACE_FN("library__group_albums", "src/library.ben", 238);
  BEN_TRACE_LINE(239);
  ben::Array<AlbumGroup> albums;
  BEN_TRACE_LINE(240);
  ben::Array<ben::String> keys;
  BEN_TRACE_LINE(241);
  { auto __ben_iter = tracks;
  for (const auto& t : __ben_iter) {
    auto aname = t.album;
    if (aname.empty()) {
      aname = ben::String("Unknown Album");
    }
    int64_t found_idx = (-static_cast<int64_t>(1LL));
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(keys))) {
      if ((keys[i] == aname)) {
        found_idx = i;
        break;
      }
      i += static_cast<int64_t>(1LL);
    }
    if ((found_idx < static_cast<int64_t>(0LL))) {
      keys.push_back(aname);
      albums.push_back(AlbumGroup{aname, ben::String("1 song"), t.codec, static_cast<int64_t>(1LL), (ben::to_str(aname) + ben::String(":") + ben::to_str(t.title)), [&]() { auto _v0 = t; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()});
    } else {
      auto g = albums[found_idx];
      g.count = (ben::RsValue::field_or_count(g) + static_cast<int64_t>(1LL));
      g.tracks.push_back(t);
      if ((ben::RsValue::field_or_count(g) == static_cast<int64_t>(1LL))) {
        g.subtitle = ben::String("1 song");
      } else {
        g.subtitle = (ben::to_str(ben::RsValue::field_or_count(g)) + ben::String(" songs"));
      }
      albums.set(found_idx, g);
    }
  } }
  BEN_TRACE_LINE(264);
  return albums;
}

ben::Array<DirEntry> library__scan_dir(const ben::String& dir, const ben::String& filter_q, const ben::Array<ben::String>& expanded_dirs) {
  BEN_TRACE_FN("library__scan_dir", "src/library.ben", 266);
  BEN_TRACE_LINE(267);
  ben::Array<DirEntry> out;
  BEN_TRACE_LINE(268);
  out.push_back(DirEntry{ben::String(".."), fs__parent_dir(dir), true, static_cast<int64_t>(0LL), false});
  BEN_TRACE_LINE(269);
  if ((!fs__path_exists(dir))) {
    return out;
  }
  BEN_TRACE_LINE(271);
  auto names = fs__list_dir(dir);
  BEN_TRACE_LINE(272);
  auto q = string__to_ascii_lower(filter_q.trim());
  BEN_TRACE_LINE(273);
  ben::Array<ben::String> dirs;
  BEN_TRACE_LINE(274);
  ben::Array<ben::String> files;
  BEN_TRACE_LINE(275);
  { auto __ben_iter = names;
  for (const auto& n : __ben_iter) {
    if (ben::str_starts_with(n, ben::String("."))) {
      continue;
    }
    if (((!q.empty()) && (!ben::contains_any(string__to_ascii_lower(n), q)))) {
      continue;
    }
    auto full = (ben::to_str(dir) + ben::String("/") + ben::to_str(n));
    if (fs_is_dir(full)) {
      dirs.push_back(n);
    } else {
      if (library__is_audio_ext(n)) {
        files.push_back(n);
      }
    }
  } }
  BEN_TRACE_LINE(285);
  int64_t cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(286);
  { auto __ben_iter = dirs;
  for (const auto& d : __ben_iter) {
    if ((cnt >= static_cast<int64_t>(24LL))) {
      break;
    }
    auto full = (ben::to_str(dir) + ben::String("/") + ben::to_str(d));
    auto exp = false;
    { auto __ben_iter = expanded_dirs;
    for (const auto& ex : __ben_iter) {
      if ((ex == full)) {
        exp = true;
        break;
      }
    } }
    out.push_back(DirEntry{d, full, true, static_cast<int64_t>(0LL), exp});
    cnt += static_cast<int64_t>(1LL);
    if (exp) {
      auto sub_names = fs__list_dir(full);
      int64_t sc = static_cast<int64_t>(0LL);
      { auto __ben_iter = sub_names;
      for (const auto& sn : __ben_iter) {
        if ((ben::str_starts_with(sn, ben::String(".")) || (sc >= static_cast<int64_t>(10LL)))) {
          continue;
        }
        auto sfull = (ben::to_str(full) + ben::String("/") + ben::to_str(sn));
        if ((fs_is_dir(sfull) || library__is_audio_ext(sn))) {
          out.push_back(DirEntry{sn, sfull, fs_is_dir(sfull), static_cast<int64_t>(1LL), false});
          sc += static_cast<int64_t>(1LL);
        }
      } }
    }
  } }
  BEN_TRACE_LINE(307);
  { auto __ben_iter = files;
  for (const auto& f : __ben_iter) {
    if ((cnt >= static_cast<int64_t>(34LL))) {
      break;
    }
    out.push_back(DirEntry{f, (ben::to_str(dir) + ben::String("/") + ben::to_str(f)), false, static_cast<int64_t>(0LL), false});
    cnt += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(312);
  return out;
}

