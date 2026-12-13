#include "ben_common.hpp"

El ui_app___icon_btn(const ben::String& iname, const ben::String& action, int64_t sz, const Color& bg) {
  BEN_TRACE_FN("ui_app___icon_btn", "src/ui_app.ben", 50);
  BEN_TRACE_LINE(51);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), sz, sz, static_cast<int64_t>(0LL), (sz / static_cast<int64_t>(2LL)), true, bg, (ben::String("ico:") + ben::to_str(iname) + ben::String(":") + ben::to_str(action)), {});
}

El ui_app___chrome_buttons(const KogTheme& th) {
  BEN_TRACE_FN("ui_app___chrome_buttons", "src/ui_app.ben", 53);
  BEN_TRACE_LINE(54);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(78LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("⌄"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), static_cast<int64_t>(12LL), true, false, true, true, th.transparent, true, th.text, ben::String("window:minimize")), ui__Button(ben::String("⌃"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), static_cast<int64_t>(12LL), true, false, true, true, th.transparent, true, th.text, ben::String("window:maximize")), ui__Button(ben::String("×"), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(11LL), static_cast<int64_t>(13LL), true, false, true, true, th.transparent, true, th.text, ben::String("window:close"))));
}

El ui_app___menu_item(const ben::String& label, const ben::String& action, bool checked, const ben::String& shortcut, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___menu_item", "src/ui_app.ben", 60);
  BEN_TRACE_LINE(61);
  auto mark = ben::String(" ");
  BEN_TRACE_LINE(62);
  if (checked) {
    mark = ben::String("✓");
  }
  BEN_TRACE_LINE(64);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Label(mark, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(16LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.accent, action), ui__Label(label, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, action));
  BEN_TRACE_LINE(68);
  if ((!shortcut.empty())) {
    kids.push_back(ui__Label(shortcut, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_faint, action));
  }
  BEN_TRACE_LINE(70);
  return ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(5LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), true, th.transparent, action, kids);
}

El ui_app___build_header(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_header", "src/ui_app.ben", 72);
  BEN_TRACE_LINE(73);
  auto sb_bg = th.transparent;
  BEN_TRACE_LINE(74);
  if (st.sidebar_visible) {
    sb_bg = th.surface_raised;
  }
  BEN_TRACE_LINE(76);
  auto sp_txt = st.playlist_search;
  BEN_TRACE_LINE(77);
  auto sp_fg = th.text;
  BEN_TRACE_LINE(78);
  if (sp_txt.empty()) {
    sp_txt = ben::String("Search playlist");
    sp_fg = th.text_faint;
  }
  BEN_TRACE_LINE(82);
  auto r_bg = th.transparent;
  BEN_TRACE_LINE(83);
  auto d_bg = th.transparent;
  BEN_TRACE_LINE(84);
  auto g_bg = th.transparent;
  BEN_TRACE_LINE(85);
  auto f_bg = th.transparent;
  BEN_TRACE_LINE(86);
  if ((st.view_mode == ben::String("rows"))) {
    r_bg = th.surface_hover;
  } else {
    if ((st.view_mode == ben::String("details"))) {
      d_bg = th.surface_hover;
    } else {
      if ((st.view_mode == ben::String("grid"))) {
        g_bg = th.surface_hover;
      } else {
        f_bg = th.surface_hover;
      }
    }
  }
  BEN_TRACE_LINE(95);
  int64_t m_w = static_cast<int64_t>(340LL);
  BEN_TRACE_LINE(96);
  if ((st.win_w < static_cast<int64_t>(900LL))) {
    m_w = static_cast<int64_t>(220LL);
  }
  BEN_TRACE_LINE(99);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), static_cast<int64_t>(50LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.header, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("brand:logo"), {}), ui__Label(ben::String("Kog"), static_cast<int64_t>(15LL), true, false, static_cast<int64_t>(38LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("window:drag")), ui_app___icon_btn(ben::String("application-menu-light"), ben::String("menu:toggle"), static_cast<int64_t>(28LL), th.transparent), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, sb_bg, ben::String("ico:view-list-tree-light:view:sidebar"), {}), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(32LL), m_w, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), true, th.surface, ben::String("input:playlist_search"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("ico:edit-find-light:input:playlist_search"), {}), ui__Label(sp_txt, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), sp_fg, ben::String("")))), ui__Spacer(static_cast<int64_t>(1LL)), ui__Row(static_cast<int64_t>(2LL), static_cast<int64_t>(3LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, th.surface, ben::String("mode:bar"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, r_bg, ben::String("ico:view-list-rows-light:mode:rows"), {}), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, d_bg, ben::String("ico:view-list-details-light:mode:details"), {}), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, g_bg, ben::String("ico:view-grid-light:mode:grid"), {}), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, f_bg, ben::String("ico:view-coverflow-light:mode:flow"), {}))), ui_app___chrome_buttons(th)));
}

El ui_app___build_sidebar(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_sidebar", "src/ui_app.ben", 119);
  BEN_TRACE_LINE(120);
  ben::Array<El> kids;
  BEN_TRACE_LINE(121);
  auto f_arrow = ben::String("▾");
  BEN_TRACE_LINE(122);
  if ((!st.files_expanded)) {
    f_arrow = ben::String("▸");
  }
  BEN_TRACE_LINE(124);
  kids.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(2LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("sec:files"), [&]() { auto _v0 = ui__Label((ben::to_str(f_arrow) + ben::String(" FILES")), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
  BEN_TRACE_LINE(128);
  if (st.files_expanded) {
    kids.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___icon_btn(ben::String("folder-open-light"), ben::String("dir:home"), static_cast<int64_t>(22LL), th.transparent), ui_app___icon_btn(ben::String("view-refresh-light"), ben::String("dir:refresh"), static_cast<int64_t>(22LL), th.transparent), ui__Label(theme__truncate_text(st.current_dir, static_cast<int64_t>(24LL)), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")))));
    auto fs_txt = st.file_search;
    auto fs_fg = th.text;
    if (fs_txt.empty()) {
      fs_txt = ben::String("Search files and folders...");
      fs_fg = th.text_faint;
    }
    kids.push_back(ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(6LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), true, th.surface, ben::String("input:file_search"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("ico:edit-find-light:input:file_search"), {}), ui__Label(fs_txt, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fs_fg, ben::String("")))));
    int64_t fi = static_cast<int64_t>(0LL);
    int64_t max_dirs = static_cast<int64_t>(12LL);
    if ((st.win_h > static_cast<int64_t>(850LL))) {
      max_dirs = static_cast<int64_t>(16LL);
    }
    while (((fi < __ben_field_or_len(st.dir_entries)) && (fi < max_dirs))) {
      auto de = st.dir_entries[fi];
      int64_t indent_w = static_cast<int64_t>(4LL);
      if ((de.depth > static_cast<int64_t>(0LL))) {
        indent_w = static_cast<int64_t>(18LL);
      }
      auto tri = ben::String("▸");
      if (de.expanded) {
        tri = ben::String("▾");
      }
      if ((!de.is_dir)) {
        tri = ben::String(" ");
      }
      auto ico_n = ben::String("folder-light");
      if ((!de.is_dir)) {
        ico_n = ben::String("kog-format-chip-light");
      }
      auto fg_c = th.text_muted;
      if (de.is_dir) {
        fg_c = th.text;
      }
      kids.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(2LL), static_cast<int64_t>(21LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(5LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("dir:item:") + ben::to_str(fi)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), indent_w, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}), ui__Label(tri, static_cast<int64_t>(10LL), false, false, static_cast<int64_t>(10LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("ico:") + ben::to_str(ico_n) + ben::String(":dir:item:") + ben::to_str(fi)), {}), ui__Label(theme__truncate_text(de.name, static_cast<int64_t>(22LL)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg_c, ben::String("")))));
      fi += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(171);
  kids.push_back(ui__Divider());
  BEN_TRACE_LINE(173);
  auto p_arrow = ben::String("▾");
  BEN_TRACE_LINE(174);
  if ((!st.playlists_expanded)) {
    p_arrow = ben::String("▸");
  }
  BEN_TRACE_LINE(176);
  kids.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(2LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::to_str(p_arrow) + ben::String(" PLAYLISTS")), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("sec:playlists")), ui__Button(ben::String("+"), static_cast<int64_t>(22LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(5LL), static_cast<int64_t>(13LL), true, false, true, true, th.transparent, true, th.text, ben::String("pl:new")))));
  BEN_TRACE_LINE(181);
  if (st.playlists_expanded) {
    int64_t pi = static_cast<int64_t>(0LL);
    int64_t max_pl = static_cast<int64_t>(14LL);
    if ((st.win_h > static_cast<int64_t>(850LL))) {
      max_pl = static_cast<int64_t>(24LL);
    }
    while (((pi < __ben_field_or_len(st.playlists)) && (pi < max_pl))) {
      auto pl = st.playlists[pi];
      auto is_sel = (st.active_playlist_key == pl.key);
      auto rbg = th.transparent;
      auto rfg = th.text_muted;
      if (is_sel) {
        rbg = th.surface_raised;
        rfg = th.text;
      }
      kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(4LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, rbg, (ben::String("pl:sel:") + ben::to_str(pl.key)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(3LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("plbadge:") + ben::to_str(pl.key)), {}), ui__Label(theme__truncate_text(pl.name, static_cast<int64_t>(21LL)), static_cast<int64_t>(12LL), is_sel, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), rfg, ben::String("")), ui__Label(ben::to_str(ben::RsValue::field_or_count(pl)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(38LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_faint, ben::String("")))));
      pi += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(201);
  return ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(10LL), static_cast<int64_t>(248LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, kids);
}

El ui_app___tab_btn(const ben::String& label, const ben::String& action, bool active, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___tab_btn", "src/ui_app.ben", 203);
  BEN_TRACE_LINE(204);
  auto bg = th.transparent;
  BEN_TRACE_LINE(205);
  auto fg = th.text_muted;
  BEN_TRACE_LINE(206);
  if (active) {
    bg = th.surface_raised;
    fg = th.text;
  }
  BEN_TRACE_LINE(209);
  return ui__Button(label, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(14LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), active, false, true, true, bg, true, fg, action);
}

El ui_app___build_workspace_tabs(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_workspace_tabs", "src/ui_app.ben", 211);
  BEN_TRACE_LINE(212);
  auto q_lbl = ben::String("Play Queue");
  BEN_TRACE_LINE(213);
  if (((!st.active_playlist_name.empty()) && (st.active_playlist_key != ben::String("queue")))) {
    q_lbl = st.active_playlist_name;
  }
  BEN_TRACE_LINE(215);
  return ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(8LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.bg, ben::String(""), ben::make_arr_or_tup(ui_app___tab_btn(ben::String("Home"), ben::String("tab:home"), (st.active_tab == ben::String("home")), th), ui_app___tab_btn(q_lbl, ben::String("tab:queue"), (st.active_tab == ben::String("queue")), th), ui_app___tab_btn(ben::String("Equalizer"), ben::String("tab:equalizer"), (st.active_tab == ben::String("equalizer")), th), ui_app___tab_btn(ben::String("Inspector"), ben::String("tab:inspector"), (st.active_tab == ben::String("inspector")), th), ui__Spacer(static_cast<int64_t>(1LL))));
}

ben::Array<Track> ui_app___filtered_tracks(const AppState& st) {
  BEN_TRACE_FN("ui_app___filtered_tracks", "src/ui_app.ben", 223);
  BEN_TRACE_LINE(224);
  auto q = string__to_ascii_lower(st.playlist_search.trim());
  BEN_TRACE_LINE(225);
  if (q.empty()) {
    return st.tracks;
  }
  BEN_TRACE_LINE(227);
  ben::Array<Track> out;
  BEN_TRACE_LINE(228);
  { auto __ben_iter = st.tracks;
  for (const auto& t : __ben_iter) {
    if ((((ben::contains_any(string__to_ascii_lower(t.title), q) || ben::contains_any(string__to_ascii_lower(t.artist), q)) || ben::contains_any(string__to_ascii_lower(t.album), q)) || ben::contains_any(string__to_ascii_lower(t.codec), q))) {
      out.push_back(t);
    }
  } }
  BEN_TRACE_LINE(231);
  return out;
}

ben::Array<El> ui_app___build_home_view(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_home_view", "src/ui_app.ben", 233);
  BEN_TRACE_LINE(234);
  ben::Array<El> kids;
  BEN_TRACE_LINE(235);
  kids.push_back(ui__Label(ben::String("Good afternoon"), static_cast<int64_t>(24LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
  BEN_TRACE_LINE(236);
  kids.push_back(ui__Label((ben::to_str(__ben_field_or_len(st.tracks)) + ben::String(" tracks ready · ") + ben::to_str(__ben_field_or_len(st.playlists)) + ben::String(" playlists · Native BenLang chiptune & PCM engine")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")));
  BEN_TRACE_LINE(239);
  kids.push_back(ui__Label(ben::String("Chiptune & Retro Mixes"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
  BEN_TRACE_LINE(240);
  auto mix_titles = ben::make_arr_or_tup(ben::String("8-Bit NES & GB"), ben::String("16-Bit FM Genesis"), ben::String("SNES SPC700"), ben::String("C64 SID & Demo"));
  BEN_TRACE_LINE(241);
  auto mix_subs = ben::make_arr_or_tup(ben::String("2A03 · DMG"), ben::String("YM2612 · SN76489"), ben::String("BRR Echo · Mitsuda"), ben::String("6581 · Hubbard"));
  BEN_TRACE_LINE(242);
  ben::Array<El> mrow;
  BEN_TRACE_LINE(243);
  int64_t mi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(244);
  while ((mi < static_cast<int64_t>(4LL))) {
    mrow.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(92LL), static_cast<int64_t>(1LL), static_cast<int64_t>(12LL), th.surface, th.border, (ben::String("mix:") + ben::to_str(mi)), ben::make_arr_or_tup(ui__Label(mix_titles[mi], static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.white, ben::String("")), ui__Label(mix_subs[mi], static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
    mi += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(250);
  kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), mrow));
  BEN_TRACE_LINE(252);
  kids.push_back(ui__Label(ben::String("Recently Played"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
  BEN_TRACE_LINE(253);
  int64_t ti = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(254);
  while (((ti < __ben_field_or_len(st.tracks)) && (ti < static_cast<int64_t>(8LL)))) {
    auto t = st.tracks[ti];
    auto is_cur = (st.has_current && (st.current_track.id == t.id));
    auto rbg = th.surface;
    auto tfg = th.text;
    if (is_cur) {
      rbg = th.card_selected_bg;
      tfg = th.accent_hover;
    }
    kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(48LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, rbg, (ben::String("play:idx:") + ben::to_str(ti)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("trcover:") + ben::to_str(ti) + ben::String(":") + ben::to_str(t.album) + ben::String(":") + ben::to_str(t.codec)), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(t.title, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), tfg, ben::String("")), ui__Label((ben::to_str(t.artist) + ben::String(" · ") + ben::to_str(t.album)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))), ui__Button(t.codec, static_cast<int64_t>(52LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_raised, true, th.accent2, (ben::String("play:idx:") + ben::to_str(ti))), ui__Label(theme__format_duration(t.duration), static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(46LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")))));
    ti += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(272);
  return kids;
}

El ui_app___build_album_card(const AlbumGroup& ag, int64_t idx, bool selected, int64_t card_w, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_album_card", "src/ui_app.ben", 274);
  BEN_TRACE_LINE(275);
  auto bg = th.transparent;
  BEN_TRACE_LINE(276);
  auto bd = th.transparent;
  BEN_TRACE_LINE(277);
  if (selected) {
    bg = th.card_selected_bg;
    bd = th.accent;
  }
  BEN_TRACE_LINE(280);
  auto art_sz = (card_w - static_cast<int64_t>(18LL));
  BEN_TRACE_LINE(281);
  return ui__Card(static_cast<int64_t>(9LL), static_cast<int64_t>(6LL), card_w, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), bg, bd, (ben::String("album:sel:") + ben::to_str(idx)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), art_sz, art_sz, static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("albcover:") + ben::to_str(idx) + ben::String(":") + ben::to_str(ag.seed) + ben::String(":") + ben::to_str(ag.codec)), {}), ui__Label(theme__truncate_text(ag.title, static_cast<int64_t>(21LL)), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ag.subtitle, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String(""))));
}

ben::Array<El> ui_app___build_queue_view(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_queue_view", "src/ui_app.ben", 287);
  BEN_TRACE_LINE(288);
  ben::Array<El> kids;
  BEN_TRACE_LINE(289);
  auto dir_sym = ben::String("▼");
  BEN_TRACE_LINE(290);
  if ((!st.sort_asc)) {
    dir_sym = ben::String("▲");
  }
  BEN_TRACE_LINE(292);
  auto vis_tracks = ui_app___filtered_tracks(st);
  BEN_TRACE_LINE(293);
  kids.push_back(ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(2LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Sort by"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(48LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Button((ben::to_str(st.sort_field) + ben::String(" ▾")), static_cast<int64_t>(96LL), static_cast<int64_t>(24LL), static_cast<int64_t>(8LL), static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface, true, th.text, ben::String("sort:menu")), ui__Button(dir_sym, static_cast<int64_t>(26LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, th.transparent, true, th.text, ben::String("sort:dir")), ui__Spacer(static_cast<int64_t>(1LL)), ui__Label((ben::to_str(__ben_field_or_len(vis_tracks)) + ben::String(" tracks")), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(72LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_faint, ben::String("")))));
  BEN_TRACE_LINE(301);
  if ((st.view_mode == ben::String("grid"))) {
    auto albs = library__group_albums(vis_tracks);
    if (((st.opened_album_idx >= static_cast<int64_t>(0LL)) && (st.opened_album_idx < __ben_field_or_len(albs)))) {
      auto ag = albs[st.opened_album_idx];
      kids.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("← Back to Grid"), static_cast<int64_t>(116LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_raised, true, th.text, ben::String("album:back")), ui__Spacer(static_cast<int64_t>(1LL)))));
      kids.push_back(ui__Row(static_cast<int64_t>(18LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), true, th.surface, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(160LL), static_cast<int64_t>(160LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("albcover:") + ben::to_str(st.opened_album_idx) + ben::String(":") + ben::to_str(ag.seed) + ben::String(":") + ben::to_str(ag.codec)), {}), ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ag.title, static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label((ben::to_str(ag.subtitle) + ben::String(" · ") + ben::to_str(ag.codec)), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), [&]() { auto _v0 = ui__Button(ben::String("▶ Play Album"), static_cast<int64_t>(118LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("album:play:") + ben::to_str(st.opened_album_idx))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()))))));
      int64_t ati = static_cast<int64_t>(0LL);
      while ((ati < __ben_field_or_len(ag.tracks))) {
        auto at = ag.tracks[ati];
        auto is_acur = (st.has_current && (st.current_track.id == at.id));
        auto abg = th.transparent;
        auto afg = th.text;
        if (is_acur) {
          abg = th.card_selected_bg;
          afg = th.accent_hover;
        }
        kids.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, abg, (ben::String("album:track:") + ben::to_str(st.opened_album_idx) + ben::String(":") + ben::to_str(ati)), ben::make_arr_or_tup(ui__Label(ben::to_str((ati + static_cast<int64_t>(1LL))), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(24LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.text_faint, ben::String("")), ui__Label(at.title, static_cast<int64_t>(13LL), is_acur, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), afg, ben::String("")), ui__Label(at.artist, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(150LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Label(at.codec, static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(46LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.accent2, ben::String("")), ui__Label(theme__format_duration(at.duration), static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")))));
        ati += static_cast<int64_t>(1LL);
      }
      return kids;
    }
    auto main_w = (st.win_w - static_cast<int64_t>(40LL));
    if (st.sidebar_visible) {
      main_w = (st.win_w - static_cast<int64_t>(290LL));
    }
    int64_t cols = static_cast<int64_t>(4LL);
    if ((main_w < static_cast<int64_t>(680LL))) {
      cols = static_cast<int64_t>(3LL);
    } else {
      if ((main_w > static_cast<int64_t>(1020LL))) {
        cols = static_cast<int64_t>(5LL);
      }
    }
    int64_t card_w = static_cast<int64_t>(186LL);
    if ((main_w > static_cast<int64_t>(300LL))) {
      auto cw = ((main_w - ((cols - static_cast<int64_t>(1LL)) * static_cast<int64_t>(14LL))) / cols);
      if (((cw >= static_cast<int64_t>(148LL)) && (cw <= static_cast<int64_t>(215LL)))) {
        card_w = ben::move(cw);
      }
    }
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(albs))) {
      ben::Array<El> row_cards;
      int64_t c = static_cast<int64_t>(0LL);
      while (((c < cols) && ((i + c) < __ben_field_or_len(albs)))) {
        auto ai = (i + c);
        row_cards.push_back(ui_app___build_album_card(albs[ai], ai, (st.selected_album_idx == ai), card_w, th));
        c += static_cast<int64_t>(1LL);
      }
      kids.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), row_cards));
      i += cols;
    }
  } else {
    if ((st.view_mode == ben::String("flow"))) {
      auto albs = library__group_albums(vis_tracks);
      auto sel_i = st.selected_album_idx;
      if (((sel_i < static_cast<int64_t>(0LL)) || (sel_i >= __ben_field_or_len(albs)))) {
        sel_i = static_cast<int64_t>(0LL);
      }
      if ((__ben_field_or_len(albs) > static_cast<int64_t>(0LL))) {
        auto ag = albs[sel_i];
        kids.push_back(ui__Row(static_cast<int64_t>(16LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), true, th.surface, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(176LL), static_cast<int64_t>(176LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("albcover:") + ben::to_str(sel_i) + ben::String(":") + ben::to_str(ag.seed) + ben::String(":") + ben::to_str(ag.codec)), {}), ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ag.title, static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label((ben::to_str(ag.subtitle) + ben::String(" · ") + ben::to_str(ag.codec)), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Button(ben::String("Play Album"), static_cast<int64_t>(110LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, (ben::String("album:play:") + ben::to_str(sel_i))), ui__Button(ben::String("Next Album"), static_cast<int64_t>(104LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_raised, true, th.text, ben::String("album:next")))))))));
      }
      int64_t ti = static_cast<int64_t>(0LL);
      while ((ti < __ben_field_or_len(vis_tracks))) {
        auto t = vis_tracks[ti];
        auto is_cur = (st.has_current && (st.current_track.id == t.id));
        auto rbg = th.transparent;
        if (is_cur) {
          rbg = th.card_selected_bg;
        }
        kids.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(6LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, rbg, (ben::String("play:idx:") + ben::to_str(ti)), ben::make_arr_or_tup(ui__Label(ben::to_str((ti + static_cast<int64_t>(1LL))), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(24LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.text_faint, ben::String("")), ui__Label(t.title, static_cast<int64_t>(13LL), is_cur, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(t.codec, static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(46LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.accent2, ben::String("")), ui__Label(theme__format_duration(t.duration), static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")))));
        ti += static_cast<int64_t>(1LL);
      }
    } else {
      int64_t row_h = static_cast<int64_t>(52LL);
      if ((st.view_mode == ben::String("rows"))) {
        row_h = static_cast<int64_t>(30LL);
      }
      int64_t ti = static_cast<int64_t>(0LL);
      while ((ti < __ben_field_or_len(vis_tracks))) {
        auto t = vis_tracks[ti];
        auto is_cur = (st.has_current && (st.current_track.id == t.id));
        auto rbg = th.transparent;
        auto tfg = th.text;
        if (is_cur) {
          rbg = th.card_selected_bg;
          tfg = th.accent_hover;
        } else {
          if ((st.selected_track_idx == ti)) {
            rbg = th.surface_raised;
          }
        }
        auto star_ico = ben::String("star-outline");
        if (t.starred) {
          star_ico = ben::String("star-filled");
        }
        if ((st.view_mode == ben::String("rows"))) {
          kids.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(4LL), row_h, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, rbg, (ben::String("play:idx:") + ben::to_str(ti)), ben::make_arr_or_tup(ui__Label(ben::to_str((ti + static_cast<int64_t>(1LL))), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(26LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.text_faint, ben::String("")), ui__Label(t.title, static_cast<int64_t>(12LL), is_cur, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), tfg, ben::String("")), ui__Label(t.artist, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(150LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Label(t.album, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(160LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")), ui__Label(t.codec, static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.accent2, ben::String("")), ui__Label(theme__format_duration(t.duration), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")), ui_app___icon_btn(star_ico, (ben::String("track:star:") + ben::to_str(ti)), static_cast<int64_t>(22LL), th.transparent))));
        } else {
          kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), row_h, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, rbg, (ben::String("play:idx:") + ben::to_str(ti)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("trcover:") + ben::to_str(ti) + ben::String(":") + ben::to_str(t.album) + ben::String(":") + ben::to_str(t.codec)), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(t.title, static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), tfg, ben::String("")), ui__Label((ben::to_str(t.artist) + ben::String(" · ") + ben::to_str(t.album)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(15LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))), ui__Button(t.codec, static_cast<int64_t>(50LL), static_cast<int64_t>(22LL), static_cast<int64_t>(4LL), static_cast<int64_t>(6LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_raised, true, th.accent2, (ben::String("play:idx:") + ben::to_str(ti))), ui_app___icon_btn(star_ico, (ben::String("track:star:") + ben::to_str(ti)), static_cast<int64_t>(24LL), th.transparent), ui__Label(theme__format_duration(t.duration), static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")))));
        }
        ti += static_cast<int64_t>(1LL);
      }
    }
  }
  BEN_TRACE_LINE(433);
  return kids;
}

ben::Array<El> ui_app___build_equalizer_view(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_equalizer_view", "src/ui_app.ben", 435);
  BEN_TRACE_LINE(436);
  ben::Array<El> kids;
  BEN_TRACE_LINE(437);
  kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("10-Band Equalizer"), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Checkbox(ben::String("Enabled"), st.ps.eq_enabled, static_cast<int64_t>(0LL), ben::String("eq:toggle")), ui__Checkbox(ben::String("Track genre"), st.ps.eq_track_genre, static_cast<int64_t>(0LL), ben::String("eq:genre")), ui__Button(ben::String("Flatten EQ"), static_cast<int64_t>(94LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_raised, true, th.text, ben::String("eq:flat")), ui__Button((ben::String("Preset: ") + ben::to_str(st.ps.eq_preset)), static_cast<int64_t>(165LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("eq:preset")))));
  BEN_TRACE_LINE(444);
  kids.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(240LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("eq:canvas"), {}));
  BEN_TRACE_LINE(445);
  kids.push_back(ui__Label(ben::String("Click preset to cycle curves (Flat, Chiptune Crisp, Bass Boost, FM Warmth, Retro Arcade) or click bands to adjust gain."), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")));
  BEN_TRACE_LINE(446);
  return kids;
}

ben::Array<El> ui_app___build_inspector_view(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_inspector_view", "src/ui_app.ben", 448);
  BEN_TRACE_LINE(449);
  ben::Array<El> kids;
  BEN_TRACE_LINE(450);
  auto t = ben::get_idx<0>(library__fallback_tracks());
  BEN_TRACE_LINE(451);
  if (st.has_current) {
    t = st.current_track;
  }
  BEN_TRACE_LINE(453);
  kids.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Channel Inspector & MML Score — ") + ben::to_str(t.title) + ben::String(" [") + ben::to_str(t.codec) + ben::String("]")), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui_app___tab_btn(ben::String("Keyboards + Tracker"), ben::String("insp:mode:kbd"), (st.insp_mode != ben::String("mml")), th), ui_app___tab_btn(ben::String("MML Score"), ben::String("insp:mode:mml"), (st.insp_mode == ben::String("mml")), th))));
  BEN_TRACE_LINE(459);
  if ((st.insp_mode == ben::String("mml"))) {
    auto lines = player__mml_lines(t);
    ben::Array<El> mrows;
    { auto __ben_iter = lines;
    for (const auto& ln : __ben_iter) {
      mrows.push_back(ui__Label(ln, static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.accent2, ben::String("")));
    } }
    kids.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), th.surface, th.border, ben::String(""), mrows));
  } else {
    auto chs = player__snapshot_channels(st.ps, t);
    int64_t ci = static_cast<int64_t>(0LL);
    while ((ci < __ben_field_or_len(chs))) {
      auto ch = chs[ci];
      kids.push_back(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(50LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, th.surface, ben::String(""), ben::make_arr_or_tup(ui__Label(ch.name, static_cast<int64_t>(12LL), true, true, static_cast<int64_t>(52LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.accent2, ben::String("")), ui__Label(ch.chip, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(62LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")), ui__Label(ch.note_label, static_cast<int64_t>(12LL), true, true, static_cast<int64_t>(44LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ch.instrument, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(92LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(4LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, (ben::String("insp:piano:") + ben::to_str(ci) + ben::String(":") + ben::to_str(ch.note_midi)), {}))));
      ci += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(478);
  return kids;
}

El ui_app___build_player_bar(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_player_bar", "src/ui_app.ben", 480);
  BEN_TRACE_LINE(481);
  auto np_title = ben::String("Kog");
  BEN_TRACE_LINE(482);
  auto np_sub = ben::String("");
  BEN_TRACE_LINE(483);
  int64_t dur = static_cast<int64_t>(17LL);
  BEN_TRACE_LINE(484);
  if (st.has_current) {
    np_title = st.current_track.title;
    np_sub = (ben::to_str(st.current_track.artist) + ben::String(" · ") + ben::to_str(st.current_track.codec));
    dur = st.current_track.duration;
  }
  BEN_TRACE_LINE(488);
  if ((dur <= static_cast<int64_t>(0LL))) {
    dur = static_cast<int64_t>(17LL);
  }
  BEN_TRACE_LINE(491);
  auto play_ico = ben::String("media-playback-start-light");
  BEN_TRACE_LINE(492);
  if (st.ps.playing) {
    play_ico = ben::String("media-playback-pause-light");
  }
  BEN_TRACE_LINE(495);
  int64_t total_secs = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(496);
  { auto __ben_iter = st.tracks;
  for (const auto& tr : __ben_iter) {
    total_secs += tr.duration;
  } }
  BEN_TRACE_LINE(498);
  auto sum_txt = (ben::to_str(__ben_field_or_len(st.tracks)) + ben::String(" songs · ") + ben::to_str(theme__format_duration(total_secs)));
  BEN_TRACE_LINE(500);
  auto shuf_bg = th.transparent;
  BEN_TRACE_LINE(501);
  if ((st.ps.shuffle_mode != ben::String("Off"))) {
    shuf_bg = ui__rgba(static_cast<int64_t>(59LL), static_cast<int64_t>(130LL), static_cast<int64_t>(246LL), static_cast<int64_t>(42LL));
  }
  BEN_TRACE_LINE(503);
  auto rep_bg = th.transparent;
  BEN_TRACE_LINE(504);
  if ((st.ps.repeat_mode != ben::String("Off"))) {
    rep_bg = ui__rgba(static_cast<int64_t>(59LL), static_cast<int64_t>(130LL), static_cast<int64_t>(246LL), static_cast<int64_t>(42LL));
  }
  BEN_TRACE_LINE(506);
  auto rad_bg = th.transparent;
  BEN_TRACE_LINE(507);
  if (st.ps.radio_active) {
    rad_bg = ui__rgba(static_cast<int64_t>(59LL), static_cast<int64_t>(130LL), static_cast<int64_t>(246LL), static_cast<int64_t>(42LL));
  }
  BEN_TRACE_LINE(509);
  auto mute_bg = th.transparent;
  BEN_TRACE_LINE(510);
  if (st.ps.muted) {
    mute_bg = ui__rgba(static_cast<int64_t>(248LL), static_cast<int64_t>(113LL), static_cast<int64_t>(113LL), static_cast<int64_t>(42LL));
  }
  BEN_TRACE_LINE(513);
  return ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), static_cast<int64_t>(76LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.header, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(52LL), static_cast<int64_t>(250LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(48LL), static_cast<int64_t>(48LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:cover"), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(theme__truncate_text(np_title, static_cast<int64_t>(28LL)), static_cast<int64_t>(13LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(theme__truncate_text(np_sub, static_cast<int64_t>(30LL)), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))))), ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_app___icon_btn(ben::String("media-playlist-shuffle-light"), ben::String("player:shuffle"), static_cast<int64_t>(28LL), shuf_bg), ui_app___icon_btn(ben::String("media-skip-backward-light"), ben::String("player:prev"), static_cast<int64_t>(28LL), th.transparent), ui_app___icon_btn(play_ico, ben::String("player:toggle"), static_cast<int64_t>(36LL), th.white), ui_app___icon_btn(ben::String("media-playback-stop-light"), ben::String("player:stop"), static_cast<int64_t>(28LL), th.transparent), ui_app___icon_btn(ben::String("media-skip-forward-light"), ben::String("player:next"), static_cast<int64_t>(28LL), th.transparent), ui_app___icon_btn(ben::String("media-playlist-repeat-light"), ben::String("player:repeat"), static_cast<int64_t>(28LL), rep_bg), ui_app___icon_btn(ben::String("media-playlist-random-light"), ben::String("player:radio"), static_cast<int64_t>(28LL), rad_bg), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(theme__format_duration(st.ps.position_sec), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(38LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:seek"), {}), ui__Label(theme__format_duration(dur), static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(38LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))))), ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(230LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(sum_txt, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_faint, ben::String("")), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_app___icon_btn(ben::String("view-list-details-light"), ben::String("tab:inspector"), static_cast<int64_t>(24LL), th.transparent), ui_app___icon_btn(ben::String("gear-light"), ben::String("tab:equalizer"), static_cast<int64_t>(24LL), th.transparent), ui_app___icon_btn(ben::String("audio-volume-high-light"), ben::String("player:mute"), static_cast<int64_t>(24LL), mute_bg), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(90LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:volume"), {})))))));
}

El ui_app___build_menu_popup(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_menu_popup", "src/ui_app.ben", 554);
  BEN_TRACE_LINE(555);
  return ui__Popup(static_cast<int64_t>(82LL), static_cast<int64_t>(50LL), static_cast<int64_t>(240LL), ben::String("menu:close"), [&]() { auto _v0 = ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), ui__rgba(static_cast<int64_t>(26LL), static_cast<int64_t>(30LL), static_cast<int64_t>(42LL), static_cast<int64_t>(226LL)), ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(46LL)), ben::String("menu:panel"), ben::make_arr_or_tup(ui_app___menu_item(ben::String("Home Overview"), ben::String("tab:home"), (st.active_tab == ben::String("home")), ben::String(""), th), ui_app___menu_item(ben::String("Play Queue"), ben::String("tab:queue"), (st.active_tab == ben::String("queue")), ben::String(""), th), ui__MenuSeparator(), ui_app___menu_item(ben::String("Equalizer…"), ben::String("tab:equalizer"), (st.active_tab == ben::String("equalizer")), ben::String(""), th), ui_app___menu_item(ben::String("Channel Inspector…"), ben::String("tab:inspector"), ((st.active_tab == ben::String("inspector")) && (st.insp_mode != ben::String("mml"))), ben::String(""), th), ui_app___menu_item(ben::String("MML Score…"), ben::String("insp:mode:mml"), ((st.active_tab == ben::String("inspector")) && (st.insp_mode == ben::String("mml"))), ben::String(""), th), ui__MenuSeparator(), ui_app___menu_item(ben::String("Play / Pause"), ben::String("player:toggle"), st.ps.playing, ben::String("Space"), th), ui_app___menu_item(ben::String("Random Radio"), ben::String("player:radio"), st.ps.radio_active, ben::String(""), th), ui__MenuSeparator(), ui_app___menu_item(ben::String("Mini Player Mode"), ben::String("view:mini"), st.mini_mode, ben::String(""), th), ui_app___menu_item(ben::String("Preferences…"), ben::String("modal:prefs"), false, ben::String(""), th), ui_app___menu_item(ben::String("About Kog"), ben::String("modal:about"), false, ben::String(""), th), ui_app___menu_item(ben::String("Quit Kog"), ben::String("app:quit"), false, ben::String(""), th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_app___build_sort_popup(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_sort_popup", "src/ui_app.ben", 574);
  BEN_TRACE_LINE(575);
  int64_t sx = static_cast<int64_t>(315LL);
  BEN_TRACE_LINE(576);
  if ((!st.sidebar_visible)) {
    sx = static_cast<int64_t>(72LL);
  }
  BEN_TRACE_LINE(578);
  return ui__Popup(sx, static_cast<int64_t>(132LL), static_cast<int64_t>(168LL), ben::String("sort:close"), [&]() { auto _v0 = ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), ui__rgba(static_cast<int64_t>(26LL), static_cast<int64_t>(30LL), static_cast<int64_t>(42LL), static_cast<int64_t>(226LL)), ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(46LL)), ben::String("menu:panel"), ben::make_arr_or_tup(ui_app___menu_item(ben::String("Title"), ben::String("sort:set:Title"), (st.sort_field == ben::String("Title")), ben::String(""), th), ui_app___menu_item(ben::String("Artist"), ben::String("sort:set:Artist"), (st.sort_field == ben::String("Artist")), ben::String(""), th), ui_app___menu_item(ben::String("Album"), ben::String("sort:set:Album"), (st.sort_field == ben::String("Album")), ben::String(""), th), ui_app___menu_item(ben::String("Codec"), ben::String("sort:set:Codec"), (st.sort_field == ben::String("Codec")), ben::String(""), th), ui_app___menu_item(ben::String("Duration"), ben::String("sort:set:Duration"), (st.sort_field == ben::String("Duration")), ben::String(""), th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_app___build_modal(const AppState& st, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___build_modal", "src/ui_app.ben", 588);
  BEN_TRACE_LINE(589);
  if ((st.modal == ben::String("about"))) {
    return ui__Sheet([&]() { auto _v0 = ui__Card(static_cast<int64_t>(22LL), static_cast<int64_t>(12LL), static_cast<int64_t>(400LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), ui__rgba(static_cast<int64_t>(22LL), static_cast<int64_t>(28LL), static_cast<int64_t>(44LL), static_cast<int64_t>(246LL)), ui__rgba(static_cast<int64_t>(120LL), static_cast<int64_t>(165LL), static_cast<int64_t>(255LL), static_cast<int64_t>(70LL)), ben::String("modal:card"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("brand:logo"), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Kog 0.11.4 (Pure BenLang)"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ben::String("Local-first chiptune & retro audio player"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))))), ui__WrapLabel(ben::String("Supports VGM, SPC, NSF, SID, MOD, XM, IT, Furnace, MIDI, FLAC, MP3, and OGG with BenUI, TUI, and HTTP Web server modes."), static_cast<int64_t>(12LL), false, th.text_muted), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Close"), static_cast<int64_t>(88LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("modal:close")))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(606);
  if ((st.modal == ben::String("prefs"))) {
    return ui__Sheet([&]() { auto _v0 = ui__Card(static_cast<int64_t>(22LL), static_cast<int64_t>(12LL), static_cast<int64_t>(430LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), ui__rgba(static_cast<int64_t>(22LL), static_cast<int64_t>(28LL), static_cast<int64_t>(44LL), static_cast<int64_t>(246LL)), ui__rgba(static_cast<int64_t>(120LL), static_cast<int64_t>(165LL), static_cast<int64_t>(255LL), static_cast<int64_t>(70LL)), ben::String("modal:card"), ben::make_arr_or_tup(ui__Label(ben::String("Preferences"), static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label((ben::String("Music Directory: ") + ben::to_str(theme__truncate_text(st.current_dir, static_cast<int64_t>(38LL)))), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Playback Shuffle: ") + ben::to_str(st.ps.shuffle_mode)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Button(ben::String("Cycle"), static_cast<int64_t>(72LL), static_cast<int64_t>(24LL), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_raised, true, th.text, ben::String("player:shuffle")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Playback Repeat: ") + ben::to_str(st.ps.repeat_mode)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Button(ben::String("Cycle"), static_cast<int64_t>(72LL), static_cast<int64_t>(24LL), static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface_raised, true, th.text, ben::String("player:repeat")))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), [&]() { auto _v0 = ui__Checkbox(ben::String("Enable 10-Band Equalizer"), st.ps.eq_enabled, static_cast<int64_t>(0LL), ben::String("eq:toggle")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Done"), static_cast<int64_t>(88LL), static_cast<int64_t>(30LL), static_cast<int64_t>(14LL), static_cast<int64_t>(15LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("modal:close")))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(628);
  return ui__Sheet([&]() { auto _v0 = ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(12LL), static_cast<int64_t>(380LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), ui__rgba(static_cast<int64_t>(22LL), static_cast<int64_t>(28LL), static_cast<int64_t>(44LL), static_cast<int64_t>(246LL)), ui__rgba(static_cast<int64_t>(120LL), static_cast<int64_t>(165LL), static_cast<int64_t>(255LL), static_cast<int64_t>(70LL)), ben::String("modal:card"), ben::make_arr_or_tup(ui__Label(ben::String("New Playlist"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__TextField(st.modal_input, ben::String("Playlist name…"), true, static_cast<int64_t>(340LL), ben::String("modal:input"), ben::String(""), static_cast<int64_t>(0LL)), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui__Button(ben::String("Cancel"), static_cast<int64_t>(80LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_raised, true, th.text, ben::String("modal:close")), ui__Button(ben::String("Create"), static_cast<int64_t>(84LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, true, true, false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, false, Color{static_cast<int64_t>(235LL), static_cast<int64_t>(235LL), static_cast<int64_t>(240LL), static_cast<int64_t>(255LL)}, ben::String("modal:submit")))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

UiTree ui_app__build_tree(const AppState& st) {
  BEN_TRACE_FN("ui_app__build_tree", "src/ui_app.ben", 640);
  BEN_TRACE_LINE(641);
  auto th = theme__dark_theme();
  BEN_TRACE_LINE(642);
  if (st.mini_mode) {
    auto np_t = ben::String("Kog");
    if (st.has_current) {
      np_t = st.current_track.title;
    }
    auto play_ico = ben::String("media-playback-start-light");
    if (st.ps.playing) {
      play_ico = ben::String("media-playback-pause-light");
    }
    auto mini_root = ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.header, [&]() { auto _v0 = ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(48LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(44LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:cover"), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(np_t, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ben::String("Kog Mini Player"), static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))), ui_app___icon_btn(ben::String("media-skip-backward-light"), ben::String("player:prev"), static_cast<int64_t>(28LL), th.transparent), ui_app___icon_btn(play_ico, ben::String("player:toggle"), static_cast<int64_t>(34LL), th.white), ui_app___icon_btn(ben::String("media-skip-forward-light"), ben::String("player:next"), static_cast<int64_t>(28LL), th.transparent), ui__Button(ben::String("Restore"), static_cast<int64_t>(72LL), static_cast<int64_t>(28LL), static_cast<int64_t>(10LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), true, false, true, true, th.surface_raised, true, th.text, ben::String("view:mini")))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
    return ui__build(mini_root, st.win_w, st.win_h);
  }
  BEN_TRACE_LINE(664);
  ben::Array<El> body_kids;
  BEN_TRACE_LINE(665);
  if (st.sidebar_visible) {
    body_kids.push_back(ui_app___build_sidebar(st, th));
    body_kids.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.border, ben::String(""), {}));
  }
  BEN_TRACE_LINE(669);
  ben::Array<El> content_kids;
  BEN_TRACE_LINE(670);
  if ((st.active_tab == ben::String("home"))) {
    content_kids = ui_app___build_home_view(st, th);
  } else {
    if ((st.active_tab == ben::String("equalizer"))) {
      content_kids = ui_app___build_equalizer_view(st, th);
    } else {
      if ((st.active_tab == ben::String("inspector"))) {
        content_kids = ui_app___build_inspector_view(st, th);
      } else {
        content_kids = ui_app___build_queue_view(st, th);
      }
    }
  }
  BEN_TRACE_LINE(679);
  auto right_col = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.bg, ben::make_arr_or_tup(ui_app___build_workspace_tabs(st, th), ui__Scroll(st.scroll_y, static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), static_cast<int64_t>(1LL), content_kids)));
  BEN_TRACE_LINE(683);
  body_kids.push_back(ben::move(right_col));
  BEN_TRACE_LINE(685);
  ben::Array<El> root_kids = ben::make_arr_or_tup(ui_app___build_header(st, th), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), body_kids), ui_app___build_player_bar(st, th));
  BEN_TRACE_LINE(690);
  if (st.show_menu) {
    root_kids.push_back(ui_app___build_menu_popup(st, th));
  }
  BEN_TRACE_LINE(692);
  if (st.show_sort_menu) {
    root_kids.push_back(ui_app___build_sort_popup(st, th));
  }
  BEN_TRACE_LINE(694);
  if ((!st.modal.empty())) {
    root_kids.push_back(ui_app___build_modal(st, th));
  }
  BEN_TRACE_LINE(697);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.bg, root_kids);
  BEN_TRACE_LINE(698);
  return ui__build(root, st.win_w, st.win_h);
}

void ui_app___draw_playlist_badge(int64_t c, const UiNode& n, const ben::String& key) {
  BEN_TRACE_FN("ui_app___draw_playlist_badge", "src/ui_app.ben", 702);
  BEN_TRACE_LINE(703);
  auto r = n.rect;
  BEN_TRACE_LINE(704);
  if ((key == ben::String("favorites"))) {
    (void)(icons__draw_svg(c, ben::String("star-filled"), r.x, r.y, r.w, ui__rgb(static_cast<int64_t>(250LL), static_cast<int64_t>(204LL), static_cast<int64_t>(21LL)), false));
  } else {
    if ((key == ben::String("history"))) {
      (void)(icons__draw_svg(c, ben::String("history-light"), r.x, r.y, r.w, ui__rgb(static_cast<int64_t>(144LL), static_cast<int64_t>(156LL), static_cast<int64_t>(180LL)), false));
    } else {
      icons__draw_cover(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(3LL), key, ben::String("CHIP"));
    }
  }
}

void ui_app___draw_icon_node(int64_t c, const UiNode& n, const AppState& st, const ben::String& hovered, const KogTheme& th) {
  BEN_TRACE_FN("ui_app___draw_icon_node", "src/ui_app.ben", 711);
  BEN_TRACE_LINE(712);
  auto r = n.rect;
  BEN_TRACE_LINE(713);
  auto rest = ben::ben_slice(n.action, static_cast<int64_t>(4LL), static_cast<int64_t>(n.action.size()));
  BEN_TRACE_LINE(714);
  auto parts = ben::str_split(rest, ben::String(":"));
  BEN_TRACE_LINE(715);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(1LL))) {
    return;
  }
  BEN_TRACE_LINE(717);
  auto iname = ben::get_idx<0>(parts);
  BEN_TRACE_LINE(718);
  auto isz = static_cast<int64_t>(16LL);
  BEN_TRACE_LINE(719);
  if ((r.w >= static_cast<int64_t>(34LL))) {
    isz = static_cast<int64_t>(18LL);
  } else {
    if ((r.w <= static_cast<int64_t>(18LL))) {
      isz = static_cast<int64_t>(13LL);
    }
  }
  BEN_TRACE_LINE(723);
  auto ic_col = th.text_muted;
  BEN_TRACE_LINE(724);
  if ((iname == ben::String("star-filled"))) {
    ic_col = th.warning;
  } else {
    if (((iname == ben::String("media-playback-start-light")) || (iname == ben::String("media-playback-pause-light")))) {
      if ((r.w >= static_cast<int64_t>(32LL))) {
        ic_col = th.header;
      }
    } else {
      if (((iname == ben::String("media-playlist-shuffle-light")) && (st.ps.shuffle_mode != ben::String("Off")))) {
        ic_col = th.accent;
      } else {
        if (((iname == ben::String("media-playlist-repeat-light")) && (st.ps.repeat_mode != ben::String("Off")))) {
          ic_col = th.accent;
        } else {
          if (((iname == ben::String("media-playlist-random-light")) && st.ps.radio_active)) {
            ic_col = th.accent;
          } else {
            if (((((hovered == n.action) || (iname == ben::String("media-skip-backward-light"))) || (iname == ben::String("media-skip-forward-light"))) || (iname == ben::String("media-playback-stop-light")))) {
              ic_col = th.text;
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(737);
  auto ix = (r.x + ((r.w - isz) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(738);
  auto iy = (r.y + ((r.h - isz) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(739);
  (void)(icons__draw_svg(c, iname, ix, iy, isz, ic_col, false));
}

void ui_app__render_with_overlays(int64_t c, const UiTree& tree, const AppState& st, const ben::String& hovered) {
  BEN_TRACE_FN("ui_app__render_with_overlays", "src/ui_app.ben", 741);
  BEN_TRACE_LINE(742);
  ui__render_tree_hovered(c, tree, hovered);
  BEN_TRACE_LINE(743);
  auto th = theme__dark_theme();
  BEN_TRACE_LINE(745);
  auto has_scroll = false;
  BEN_TRACE_LINE(746);
  auto srect = Rect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), st.win_w, st.win_h};
  BEN_TRACE_LINE(747);
  int64_t popup_id = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(748);
  int64_t sheet_id = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(749);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((n.kind == ben::String("scroll"))) {
      has_scroll = true;
      srect = n.rect;
    } else {
      if ((n.kind == ben::String("popup"))) {
        popup_id = n.id;
      } else {
        if ((n.kind == ben::String("center"))) {
          sheet_id = n.id;
        }
      }
    }
  } }
  BEN_TRACE_LINE(759);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    auto r = n.rect;
    if (((r.w <= static_cast<int64_t>(0LL)) || (r.h <= static_cast<int64_t>(0LL)))) {
      continue;
    }
    if ((n.action == ben::String("brand:logo"))) {
      icons__draw_kog_badge(c, r.x, r.y, r.w, static_cast<int64_t>(6LL));
    } else {
      if (((n.action == ben::String("input:playlist_search")) || (n.action == ben::String("input:file_search")))) {
        auto bc = th.border;
        if ((st.focus_input == n.action)) {
          bc = th.accent;
        }
        ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, n.radius, bc.r, bc.g, bc.b, static_cast<int64_t>(255LL));
      } else {
        if (((n.action == ben::String("mode:bar")) || (n.action == (ben::String("tab:") + ben::to_str(st.active_tab))))) {
          ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, n.radius, th.border.r, th.border.g, th.border.b, static_cast<int64_t>(255LL));
        } else {
          if (ben::str_starts_with(n.action, ben::String("plbadge:"))) {
            ui_app___draw_playlist_badge(c, n, ben::ben_slice(n.action, static_cast<int64_t>(8LL), static_cast<int64_t>(n.action.size())));
          } else {
            if ((n.action == ben::String("player:cover"))) {
              if (st.has_current) {
                icons__draw_cover(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(8LL), (ben::to_str(st.current_track.album) + ben::String(":") + ben::to_str(st.current_track.title)), st.current_track.codec);
              } else {
                icons__draw_kog_badge(c, r.x, r.y, r.w, static_cast<int64_t>(10LL));
              }
            } else {
              if ((n.action == ben::String("player:seek"))) {
                int64_t pct = static_cast<int64_t>(0LL);
                if ((st.has_current && (st.current_track.duration > static_cast<int64_t>(0LL)))) {
                  pct = ((st.ps.position_sec * static_cast<int64_t>(100LL)) / st.current_track.duration);
                }
                icons__draw_slider(c, r.x, r.y, r.w, r.h, pct, (hovered == ben::String("player:seek")), false, th);
              } else {
                if ((n.action == ben::String("player:volume"))) {
                  auto vpct = st.ps.volume_pct;
                  if (st.ps.muted) {
                    vpct = static_cast<int64_t>(0LL);
                  }
                  icons__draw_slider(c, r.x, r.y, r.w, r.h, vpct, (hovered == ben::String("player:volume")), true, th);
                } else {
                  if (ben::str_starts_with(n.action, ben::String("ico:"))) {
                    if ((((has_scroll && (r.x >= srect.x)) && (r.y >= srect.y)) && (r.y < (srect.y + srect.h)))) {
                      continue;
                    }
                    ui_app___draw_icon_node(c, n, st, hovered, th);
                  }
                }
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(795);
  if (has_scroll) {
    ui__ui_clip_set(c, srect.x, srect.y, srect.w, srect.h);
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      auto r = n.rect;
      if (((r.w <= static_cast<int64_t>(0LL)) || (r.h <= static_cast<int64_t>(0LL)))) {
        continue;
      }
      if ((((r.y + r.h) < srect.y) || (r.y > (srect.y + srect.h)))) {
        continue;
      }
      if (ben::str_starts_with(n.action, ben::String("albcover:"))) {
        auto parts = ben::str_split(n.action, ben::String(":"));
        auto seed = n.action;
        auto fmt = ben::String("CHIP");
        if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
          seed = ben::get_idx<2>(parts);
        }
        if ((__ben_field_or_len(parts) >= static_cast<int64_t>(4LL))) {
          fmt = ben::get_idx<3>(parts);
        }
        icons__draw_cover(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(8LL), seed, fmt);
      } else {
        if (ben::str_starts_with(n.action, ben::String("trcover:"))) {
          auto parts = ben::str_split(n.action, ben::String(":"));
          auto seed = n.action;
          auto fmt = ben::String("CHIP");
          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
            seed = ben::get_idx<2>(parts);
          }
          if ((__ben_field_or_len(parts) >= static_cast<int64_t>(4LL))) {
            fmt = ben::get_idx<3>(parts);
          }
          icons__draw_cover(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(6LL), seed, fmt);
        } else {
          if ((n.action == ben::String("eq:canvas"))) {
            icons__draw_eq_graph(c, r.x, r.y, r.w, r.h, st.ps.eq_bands, st.ps.eq_enabled, th);
          } else {
            if (ben::str_starts_with(n.action, ben::String("insp:piano:"))) {
              auto parts = ben::str_split(n.action, ben::String(":"));
              int64_t midi = static_cast<int64_t>(60LL);
              if ((__ben_field_or_len(parts) >= static_cast<int64_t>(4LL))) {
                midi = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<3>(parts))), static_cast<int64_t>(60LL));
              }
              icons__draw_piano_row(c, r.x, r.y, r.w, r.h, midi, th.accent2);
            } else {
              if (ben::str_starts_with(n.action, ben::String("ico:"))) {
                ui_app___draw_icon_node(c, n, st, hovered, th);
              }
            }
          }
        }
      }
    } }
    ui__ui_clip_clear(c);
  }
  BEN_TRACE_LINE(834);
  ui__ui_draw_line(c, static_cast<int64_t>(0LL), static_cast<int64_t>(49LL), st.win_w, static_cast<int64_t>(49LL), th.border.r, th.border.g, th.border.b, static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(835);
  ui__ui_draw_line(c, static_cast<int64_t>(0LL), (st.win_h - static_cast<int64_t>(76LL)), st.win_w, (st.win_h - static_cast<int64_t>(76LL)), th.border.r, th.border.g, th.border.b, static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(838);
  if ((popup_id >= static_cast<int64_t>(0LL))) {
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      if ((n.action == ben::String("menu:panel"))) {
        auto pr = n.rect;
        if (((pr.w > static_cast<int64_t>(0LL)) && (pr.h > static_cast<int64_t>(0LL)))) {
          ui__ui_fill_shadow(c, pr.x, pr.y, pr.w, pr.h, static_cast<int64_t>(12LL), static_cast<int64_t>(18LL), static_cast<int64_t>(135LL));
          ui__ui_fill_rect(c, (pr.x + static_cast<int64_t>(12LL)), (pr.y + static_cast<int64_t>(1LL)), (pr.w - static_cast<int64_t>(24LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(60LL));
        }
        break;
      }
    } }
    ui__ui_render_node(c, tree, popup_id);
    if ((!hovered.empty())) {
      { auto __ben_iter = tree.nodes;
      for (const auto& n : __ben_iter) {
        if ((((n.id > popup_id) && (n.action == hovered)) && (n.action != ben::String("menu:panel")))) {
          auto rr = n.rect;
          if (((rr.w > static_cast<int64_t>(0LL)) && (rr.h > static_cast<int64_t>(0LL)))) {
            ui__ui_fill_rect(c, rr.x, rr.y, rr.w, rr.h, static_cast<int64_t>(7LL), static_cast<int64_t>(59LL), static_cast<int64_t>(130LL), static_cast<int64_t>(246LL), static_cast<int64_t>(95LL));
            ui__ui_render_node(c, tree, n.id);
          }
          break;
        }
      } }
    }
  }
  BEN_TRACE_LINE(855);
  if ((sheet_id >= static_cast<int64_t>(0LL))) {
    ui__ui_render_node(c, tree, sheet_id);
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      if (((n.id > sheet_id) && (n.action == ben::String("brand:logo")))) {
        auto rr = n.rect;
        if (((rr.w > static_cast<int64_t>(0LL)) && (rr.h > static_cast<int64_t>(0LL)))) {
          icons__draw_kog_badge(c, rr.x, rr.y, rr.w, static_cast<int64_t>(8LL));
        }
      }
    } }
  }
}

