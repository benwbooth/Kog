#include "ben_common.hpp"

bool server___isatty(int64_t fd) {
  BEN_TRACE_FN("server___isatty", "src/server.ben", 17);
  BEN_TRACE_LINE(18);
  auto ok = false;
  BEN_TRACE_LINE(19);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_it = ben::ffi_dlsym(h, ben::String("isatty"));
    if ((fn_it != static_cast<int64_t>(0LL))) {
      ok = (ben::ffi_call1(fn_it, fd) != static_cast<int64_t>(0LL));
    }
  }
  BEN_TRACE_LINE(24);
  return ok;
}

int64_t server___bound_port(int64_t fd) {
  BEN_TRACE_FN("server___bound_port", "src/server.ben", 26);
  BEN_TRACE_LINE(27);
  auto h = ben::ffi_dlopen(ben::String(""));
  auto fn_gsn = ben::ffi_dlsym(h, ben::String("getsockname"));
  if ((fn_gsn == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  auto addr = ben::ffi_alloc(static_cast<int64_t>(16LL));
  auto len_p = ben::ffi_alloc(static_cast<int64_t>(8LL));
  ben::ffi_memset(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
  ben::ffi_write_i32(len_p, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
  auto rc = ben::ffi_call3(fn_gsn, fd, addr, len_p);
  int64_t port = static_cast<int64_t>(0LL);
  if ((rc == static_cast<int64_t>(0LL))) {
    auto hi = ben::ffi_read_u8(addr, static_cast<int64_t>(2LL));
    auto lo = ben::ffi_read_u8(addr, static_cast<int64_t>(3LL));
    port = ((hi * static_cast<int64_t>(256LL)) + lo);
  }
  ben::ffi_free(addr);
  ben::ffi_free(len_p);
  return port;
}

ben::String server__find_web_dir() {
  BEN_TRACE_FN("server__find_web_dir", "src/server.ben", 46);
  BEN_TRACE_LINE(47);
  auto kw = ben::or_else(ben::env_get(ben::String("KOG_WEB_DIR")), ben::String(""));
  BEN_TRACE_LINE(48);
  if ((!kw.empty())) {
    return kw;
  }
  BEN_TRACE_LINE(50);
  auto cands = ben::make_arr_or_tup(ben::String("/home/ben/src/kog-ben/out/web"), ben::String("/home/ben/src/kog-ben/dist"), ben::String("out/web"), ben::String("dist"), ben::String("web"));
  BEN_TRACE_LINE(57);
  { auto __ben_iter = cands;
  for (const auto& c : __ben_iter) {
    if (fs__path_exists((ben::to_str(c) + ben::String("/index.html")))) {
      return c;
    }
  } }
  BEN_TRACE_LINE(60);
  return ben::String("/home/ben/src/kog-ben/out/web");
}

ben::Array<ben::String> server___parse_listen(const ben::String& addr) {
  BEN_TRACE_FN("server___parse_listen", "src/server.ben", 62);
  BEN_TRACE_LINE(63);
  auto host = ben::String("127.0.0.1");
  BEN_TRACE_LINE(64);
  auto port_s = ben::String("8420");
  BEN_TRACE_LINE(65);
  auto parts = ben::str_split(addr.trim(), ben::String(":"));
  BEN_TRACE_LINE(66);
  if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
    if ((!ben::get_idx<0>(parts).empty())) {
      host = ben::get_idx<0>(parts);
    }
    if ((!ben::get_idx<1>(parts).empty())) {
      port_s = ben::get_idx<1>(parts);
    }
  }
  BEN_TRACE_LINE(71);
  return ben::make_arr_or_tup(ben::move(host), ben::move(port_s));
}

ben::String server___track_json(const Track& t) {
  BEN_TRACE_FN("server___track_json", "src/server.ben", 73);
  BEN_TRACE_LINE(74);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), t.id), json__kv(ben::String("title"), t.title), json__kv(ben::String("artist"), t.artist), json__kv(ben::String("album"), t.album), json__kv(ben::String("composer"), t.composer), json__kv(ben::String("codec"), t.codec), json__kv_int(ben::String("duration"), t.duration), json__kv(ben::String("path"), t.path), json__kv_bool(ben::String("starred"), t.starred)));
}

ben::String server___tracks_json(const ben::Array<Track>& trs) {
  BEN_TRACE_FN("server___tracks_json", "src/server.ben", 86);
  BEN_TRACE_LINE(87);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(88);
  { auto __ben_iter = trs;
  for (const auto& t : __ben_iter) {
    items.push_back(server___track_json(t));
  } }
  BEN_TRACE_LINE(90);
  return json__arr(items);
}

ben::String server___cover_svg(const ben::String& seed) {
  BEN_TRACE_FN("server___cover_svg", "src/server.ben", 92);
  BEN_TRACE_LINE(93);
  auto h = theme__str_hash(seed);
  BEN_TRACE_LINE(94);
  auto c1 = theme__swatch(h);
  BEN_TRACE_LINE(95);
  auto c2 = theme__swatch((h + static_cast<int64_t>(3LL)));
  BEN_TRACE_LINE(96);
  auto lbl = theme__truncate_text(string__replace(seed, ben::make_arr_or_tup(ben::String("<"), string__replace(ben::String(""), {}), ben::String(">"), string__replace(ben::String(""), {}), ben::String("&"), ben::String(""))), static_cast<int64_t>(16LL));
  BEN_TRACE_LINE(97);
  return (ben::String("<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 240 240\"><defs><linearGradient id=\"g\" x1=\"0\" y1=\"0\" x2=\"0\" y2=\"1\"><stop offset=\"0%\" stop-color=\"rgb(") + ben::to_str(c1.r) + ben::String(",") + ben::to_str(c1.g) + ben::String(",") + ben::to_str(c1.b) + ben::String(")\"/><stop offset=\"100%\" stop-color=\"rgb(") + ben::to_str(c2.r) + ben::String(",") + ben::to_str(c2.g) + ben::String(",") + ben::to_str(c2.b) + ben::String(")\"/></linearGradient></defs><rect width=\"240\" height=\"240\" rx=\"20\" fill=\"url(#g)\"/><circle cx=\"120\" cy=\"108\" r=\"46\" fill=\"rgba(255,255,255,0.16)\"/><text x=\"120\" y=\"120\" text-anchor=\"middle\" font-family=\"sans-serif\" font-size=\"42\" font-weight=\"800\" fill=\"#ffffff\">♪</text><text x=\"120\" y=\"208\" text-anchor=\"middle\" font-family=\"sans-serif\" font-size=\"14\" font-weight=\"600\" fill=\"rgba(255,255,255,0.9)\">") + ben::to_str(lbl) + ben::String("</text></svg>"));
}

ben::String server___handle_api(const LibraryStore& store, const PlayerState& ps, const ben::String& path, const ben::String& body) {
  BEN_TRACE_FN("server___handle_api", "src/server.ben", 99);
  BEN_TRACE_LINE(100);
  if ((path == ben::String("/api/health"))) {
    return json__obj(ben::make_arr_or_tup(json__kv(ben::String("status"), ben::String("ok")), json__kv(ben::String("app"), ben::String("kog-server")), json__kv(ben::String("version"), ben::String("0.11.4")), json__kv(ben::String("db"), store.db_path)));
  } else {
    if ((path == ben::String("/api/playlists"))) {
      auto pls = library__load_playlists(store);
      ben::Array<ben::String> pj;
      { auto __ben_iter = pls;
      for (const auto& p : __ben_iter) {
        pj.push_back(json__obj(ben::make_arr_or_tup(json__kv_int(ben::String("id"), p.id), json__kv(ben::String("key"), p.key), json__kv(ben::String("name"), p.name), json__kv_int(ben::String("count"), ben::RsValue::field_or_count(p)), json__kv(ben::String("kind"), p.kind))));
      } }
      return json__arr(pj);
    } else {
      if ((((path == ben::String("/api/library")) || (path == ben::String("/api/tracks"))) || (path == ben::String("/api/radio")))) {
        auto trs = library__load_playlist_tracks(store, ben::String("favorites"));
        return json__obj(ben::make_arr_or_tup(json__kv(ben::String("musicDir"), store.music_dir), (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs)))));
      } else {
        if ((path == ben::String("/api/discover"))) {
          auto trs = library__load_playlist_tracks(store, ben::String("favorites"));
          auto albs = library__group_albums(trs);
          ben::Array<ben::String> aj;
          int64_t ai = static_cast<int64_t>(0LL);
          while (((ai < __ben_field_or_len(albs)) && (ai < static_cast<int64_t>(24LL)))) {
            auto ag = albs[ai];
            aj.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("title"), ag.title), json__kv(ben::String("subtitle"), ag.subtitle), json__kv(ben::String("codec"), ag.codec), json__kv_int(ben::String("count"), ben::RsValue::field_or_count(ag)), json__kv(ben::String("coverUrl"), (ben::String("/api/cover/") + ben::to_str(ag.title) + ben::String(".svg"))))));
            ai += static_cast<int64_t>(1LL);
          }
          auto mixes = ben::make_arr_or_tup(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("nes")), json__kv(ben::String("title"), ben::String("8-Bit NES & GB")), json__kv(ben::String("subtitle"), ben::String("2A03 · DMG")))), json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("genesis")), json__kv(ben::String("title"), ben::String("16-Bit FM Genesis")), json__kv(ben::String("subtitle"), ben::String("YM2612 · SN76489")))), json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("snes")), json__kv(ben::String("title"), ben::String("SNES SPC700")), json__kv(ben::String("subtitle"), ben::String("BRR Echo · Mitsuda")))), json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), ben::String("c64")), json__kv(ben::String("title"), ben::String("C64 SID & Demo")), json__kv(ben::String("subtitle"), ben::String("6581 · Hubbard")))));
          return json__obj(ben::make_arr_or_tup((ben::String("\"mixes\":") + ben::to_str(json__arr(mixes))), (ben::String("\"albums\":") + ben::to_str(json__arr(aj)))));
        } else {
          if (((path == ben::String("/api/stream")) || ben::str_starts_with(path, ben::String("/api/stream/")))) {
            auto trs = library__load_playlist_tracks(store, ben::String("favorites"));
            auto t = ben::get_idx<0>(trs);
            return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), t.id), json__kv(ben::String("title"), t.title), json__kv(ben::String("codec"), t.codec), json__kv_int(ben::String("sampleRate"), static_cast<int64_t>(48000LL)), json__kv_int(ben::String("channels"), static_cast<int64_t>(2LL)), json__kv(ben::String("lufs"), player__loudness_lufs(t))));
          } else {
            if (ben::str_starts_with(path, ben::String("/api/playlist/"))) {
              auto key = ben::ben_slice(path, static_cast<int64_t>(14LL), static_cast<int64_t>(path.size()));
              auto trs = library__load_playlist_tracks(store, key);
              return json__obj(ben::make_arr_or_tup(json__kv(ben::String("key"), key), (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs)))));
            } else {
              if ((path == ben::String("/api/eq"))) {
                ben::Array<ben::String> bj;
                { auto __ben_iter = ps.eq_bands;
                for (const auto& b : __ben_iter) {
                  bj.push_back(ben::to_str(b));
                } }
                return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("enabled"), ps.eq_enabled), json__kv(ben::String("preset"), ps.eq_preset), (ben::String("\"bands\":") + ben::to_str(json__arr(bj)))));
              } else {
                if ((path == ben::String("/api/mml"))) {
                  auto trs = library__fallback_tracks();
                  ben::Array<ben::String> mlines;
                  { auto __ben_iter = player__mml_lines(ben::get_idx<0>(trs));
                  for (const auto& ln : __ben_iter) {
                    mlines.push_back(json__quote(ln));
                  } }
                  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("title"), ben::get_idx<0>(trs).title), (ben::String("\"lines\":") + ben::to_str(json__arr(mlines)))));
                } else {
                  if ((path == ben::String("/api/inspection"))) {
                    auto trs = library__fallback_tracks();
                    auto chs = player__snapshot_channels(ps, ben::get_idx<0>(trs));
                    ben::Array<ben::String> cj;
                    { auto __ben_iter = chs;
                    for (const auto& ch : __ben_iter) {
                      cj.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("name"), ch.name), json__kv(ben::String("chip"), ch.chip), json__kv(ben::String("note"), ch.note_label), json__kv_int(ben::String("midi"), ch.note_midi), json__kv(ben::String("instrument"), ch.instrument), json__kv_int(ben::String("volume"), ch.volume_pct))));
                    } }
                    return json__obj([&]() { auto _v0 = (ben::String("\"channels\":") + ben::to_str(json__arr(cj))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(200);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("status"), ben::String("ok")), json__kv(ben::String("path"), path), json__kv_int(ben::String("bodyLen"), __ben_field_or_len(body))));
}

void server___handle_conn(const LibraryStore& store, const PlayerState& ps, const ben::String& web_dir, int64_t cfd) {
  BEN_TRACE_FN("server___handle_conn", "src/server.ben", 202);
  BEN_TRACE_LINE(203);
  auto raw = net__net_read(cfd, static_cast<int64_t>(16384LL));
  BEN_TRACE_LINE(204);
  if (raw.empty()) {
    net__net_close(cfd);
    return;
  }
  BEN_TRACE_LINE(207);
  auto req = http__http_parse_request(raw);
  BEN_TRACE_LINE(208);
  auto path = req.path;
  BEN_TRACE_LINE(209);
  auto qsplit = ben::str_split(path, ben::String("?"));
  BEN_TRACE_LINE(210);
  path = ben::get_idx<0>(qsplit);
  BEN_TRACE_LINE(212);
  auto resp = http__http_text(static_cast<int64_t>(404LL), ben::String("Not Found"));
  BEN_TRACE_LINE(213);
  if (((path == ben::String("/")) || (path == ben::String("/index.html")))) {
    auto idx_path = (ben::to_str(web_dir) + ben::String("/index.html"));
    if (fs__path_exists(idx_path)) {
      auto html = ben::or_else(fs__read_text(idx_path), ben::String("<h1>Kog Web</h1>"));
      resp = http__http_html(static_cast<int64_t>(200LL), html);
    } else {
      resp = http__http_html(static_cast<int64_t>(200LL), ben::String("<!doctype html><html><body style=\"background:#0a0d14;color:#eef2f9;font-family:sans-serif;padding:32px\"><h1>Kog Web</h1><p>Native BenLang Kog server running.</p></body></html>"));
    }
  } else {
    if ((path == ben::String("/api/ui"))) {
      auto trs = library__load_playlist_tracks(store, ben::String("favorites"));
      ben::Array<El> rows = ben::make_arr_or_tup(ui__Label(ben::String("Kog Web UI (BenUI HTML)"), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")), ui__Label((ben::to_str(__ben_field_or_len(trs)) + ben::String(" tracks in library")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("")));
      int64_t ti = static_cast<int64_t>(0LL);
      while (((ti < __ben_field_or_len(trs)) && (ti < static_cast<int64_t>(8LL)))) {
        rows.push_back(ui__Button((ben::to_str(trs[ti].title) + ben::String(" [") + ben::to_str(trs[ti].codec) + ben::String("]")), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), (-static_cast<int64_t>(1LL)), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), true, false, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("play:") + ben::to_str(ti))));
        ti += static_cast<int64_t>(1LL);
      }
      auto tree = ui__build(ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, rows), static_cast<int64_t>(900LL), static_cast<int64_t>(600LL));
      resp = http__http_html(static_cast<int64_t>(200LL), ui__render_html(tree, ben::String("Kog Web")));
    } else {
      if (ben::str_starts_with(path, ben::String("/api/cover/"))) {
        auto seed = string__replace(ben::ben_slice(path, static_cast<int64_t>(11LL), static_cast<int64_t>(path.size())), ben::make_arr_or_tup(ben::String(".svg"), ben::String("")));
        resp = HttpResponse{static_cast<int64_t>(200LL), ben::String("image/svg+xml; charset=utf-8"), server___cover_svg(seed)};
      } else {
        if (ben::str_starts_with(path, ben::String("/api/"))) {
          auto out_json = server___handle_api(store, ps, path, req.body);
          resp = http__http_json(static_cast<int64_t>(200LL), out_json);
        }
      }
    }
  }
  BEN_TRACE_LINE(239);
  (void)(net__net_write(cfd, http__http_format_response(resp)));
  BEN_TRACE_LINE(240);
  net__net_close(cfd);
}

int64_t server__run_server(const ben::String& listen_addr) {
  BEN_TRACE_FN("server__run_server", "src/server.ben", 242);
  BEN_TRACE_LINE(243);
  auto store = library__open_library();
  BEN_TRACE_LINE(244);
  auto ps = player__init_player();
  BEN_TRACE_LINE(245);
  auto web_dir = server__find_web_dir();
  BEN_TRACE_LINE(246);
  auto explicit_ = (!listen_addr.trim().empty());
  BEN_TRACE_LINE(247);
  auto addr = listen_addr.trim();
  BEN_TRACE_LINE(248);
  if (addr.empty()) {
    if ((server___isatty(static_cast<int64_t>(0LL)) && server___isatty(static_cast<int64_t>(1LL)))) {
      addr = ben::String("127.0.0.1:8420");
    } else {
      addr = ben::String("127.0.0.1:0");
    }
  }
  BEN_TRACE_LINE(254);
  auto hp = server___parse_listen(addr);
  BEN_TRACE_LINE(255);
  auto host = ben::get_idx<0>(hp);
  BEN_TRACE_LINE(256);
  auto req_port = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(hp))), static_cast<int64_t>(8420LL));
  BEN_TRACE_LINE(258);
  auto lfd = ben::or_else(net__net_listen(host, req_port), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(259);
  if ((lfd < static_cast<int64_t>(0LL))) {
    ben::print((ben::String("kog-server: failed to bind ") + ben::to_str(addr)));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(263);
  auto actual_port = req_port;
  BEN_TRACE_LINE(264);
  if ((actual_port == static_cast<int64_t>(0LL))) {
    auto bp = server___bound_port(lfd);
    if ((bp > static_cast<int64_t>(0LL))) {
      actual_port = ben::move(bp);
    }
  }
  BEN_TRACE_LINE(269);
  ben::print((ben::String("kog-server: listening on http://") + ben::to_str(host) + ben::String(":") + ben::to_str(actual_port) + ben::String(" (web=") + ben::to_str(web_dir) + ben::String(", db=") + ben::to_str(store.db_path) + ben::String(")")));
  BEN_TRACE_LINE(271);
  auto hold = ben::or_else(ben::env_get(ben::String("KOG_SERVER_HOLD")), ben::String(""));
  BEN_TRACE_LINE(272);
  if ((((!explicit_) && (req_port == static_cast<int64_t>(0LL))) && hold.empty())) {
    net__net_close(lfd);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(276);
  while (true) {
    auto cfd = ben::or_else(net__net_accept(lfd), (-static_cast<int64_t>(1LL)));
    if ((cfd < static_cast<int64_t>(0LL))) {
      break;
    }
    server___handle_conn(store, ps, web_dir, cfd);
  }
  BEN_TRACE_LINE(281);
  net__net_close(lfd);
  BEN_TRACE_LINE(282);
  return static_cast<int64_t>(0LL);
}

