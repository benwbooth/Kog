#!/usr/bin/env python3
"""End-to-end feature test suite for Kog (BenLang + BenUI).

Exercises CLI modes and live GUI flows via UIPROBE_SCRIPT/UIPROBE_OUT in an
isolated temporary XDG/HOME environment. Exits 0 only if 100% of checks pass.
"""

import json
import os
import subprocess
import sys
import tempfile
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parent.parent
KOG_BIN = REPO_ROOT / "out" / "kog"


def find_nodes(node, pred, out=None):
    if out is None:
        out = []
    if pred(node):
        out.append(node)
    for child in node.get("c", []):
        find_nodes(child, pred, out)
    return out


def all_texts(dump):
    out = []
    for win in dump:
        for n in find_nodes(win["root"], lambda x: bool(x.get("text"))):
            out.append(n["text"])
    return out


def node_content_y(dump, node_id):
    for win in dump:
        ns = find_nodes(
            win["root"], lambda x: x.get("id") == node_id and "contentY" in x
        )
        if ns:
            return ns[0]["contentY"]
    return None


def view_mode_checked(dump):
    for win in dump:
        rows = find_nodes(win["root"], lambda x: x.get("id") == "viewModeRow")
        if rows:
            btns = [c for c in rows[0].get("c", []) if "checked" in c]
            return [bool(b.get("checked")) for b in btns]
    return []


def clickable_by_label(clickables, label):
    for c in clickables:
        if c.get("label") == label:
            return c
    return None


def clickable_by_path_suffix(clickables, suffix):
    matches = [c for c in clickables if c.get("path", "").endswith(suffix)]
    return matches


def make_isolated_env(td: Path, extra=None):
    for sub in ("cfg", "data", "cache", "state", "out", "home/Music"):
        (td / sub).mkdir(parents=True, exist_ok=True)
    env = os.environ.copy()
    env.update(
        {
            "HOME": str(td / "home"),
            "XDG_CONFIG_HOME": str(td / "cfg"),
            "XDG_DATA_HOME": str(td / "data"),
            "XDG_CACHE_HOME": str(td / "cache"),
            "XDG_STATE_HOME": str(td / "state"),
            "BEN_NO_CRASH_UI": "1",
            "BEN_UI_PERF": "1",
            "KOG_NO_AUDIO": "1",
        }
    )
    if extra:
        env.update(extra)
    return env


def run_cli_checks(td: Path):
    results = []
    env = make_isolated_env(td)

    def check_cli(name, args, must_contain, must_not_contain=()):
        r = subprocess.run(
            [str(KOG_BIN), *args],
            env=env,
            capture_output=True,
            text=True,
            timeout=30,
        )
        combined = r.stdout + "\n" + r.stderr
        ok = r.returncode == 0
        missing = [s for s in must_contain if s not in combined]
        bad = [s for s in must_not_contain if s in combined]
        if missing or bad:
            ok = False
        detail = f"rc={r.returncode}"
        if missing:
            detail += f" missing={missing}"
        if bad:
            detail += f" forbidden={bad}"
        results.append((name, ok, detail))

    check_cli("cli_version", ["--version"], ["Kog 0.11.4"])
    check_cli(
        "cli_help",
        ["--help"],
        ["Usage: kog", "--gui", "--tui", "--server", "--background"],
    )
    check_cli(
        "cli_test_dispatch",
        ["--test-dispatch"],
        ["dispatch-tests: passed=16 failed=0"],
        ["FAIL", "panic"],
    )
    check_cli(
        "cli_test_tui",
        ["--test-tui"],
        ["TUI:home", "TUI:queue", "TUI:equalizer", "TUI:inspector", "tui_test: ok"],
        ["FAIL", "panic"],
    )
    check_cli(
        "cli_test_server",
        ["--test-server"],
        ["server_test: ok"],
        ["FAIL", "panic"],
    )
    return results


def run_gui_checks(td: Path):
    results = []
    env = make_isolated_env(td)
    music_dir = td / "home" / "Music"
    for i in range(1, 25):
        (music_dir / f"album-{i:02d}").mkdir(exist_ok=True)
    (music_dir / "zebra-synthwave").mkdir(exist_ok=True)

    out_dir = td / "out"

    def run_probe(script_name: str, lines):
        sp = td / script_name
        sp.write_text("\n".join(lines) + "\n", encoding="utf-8")
        p_env = env.copy()
        p_env["UIPROBE_SCRIPT"] = str(sp)
        p_env["UIPROBE_OUT"] = str(out_dir)
        return subprocess.run(
            [str(KOG_BIN)],
            env=p_env,
            capture_output=True,
            text=True,
            timeout=60,
        )

    def load_json(name: str):
        return json.loads((out_dir / f"{name}.json").read_text(encoding="utf-8"))

    # Pass 1: Discover initial clickables & geometry dynamically
    r0 = run_probe(
        "probe_init.txt",
        [
            "size 1120 700",
            "wait 500",
            "dump init",
            "clickables init_clickables",
            "quit",
        ],
    )
    if r0.returncode != 0:
        return [("gui_startup", False, f"initial probe rc={r0.returncode}")]

    d_init = load_json("init")
    c_init = load_json("init_clickables")

    # Resolve coordinates from live UI tree/clickables
    btn_details = clickable_by_label(c_init, "Show as List")
    btn_rows = clickable_by_label(c_init, "Show as Rows")
    btn_grid = clickable_by_label(c_init, "Show as Cover Grid")
    btn_flow = clickable_by_label(c_init, "Show as Cover Flow")
    btn_appmenu = clickable_by_label(c_init, "Kog menu")
    add_matches = clickable_by_path_suffix(c_init, "MouseArea#addMouse")
    btn_add_pl = add_matches[0] if add_matches else None
    chrome_btns = clickable_by_path_suffix(c_init, "ChromeButtons#wc/Item#b/MouseArea#area")
    chrome_btns.sort(key=lambda c: c["x"])
    btn_close = chrome_btns[-1] if len(chrome_btns) >= 3 else None

    text_fields = clickable_by_path_suffix(c_init, "TextField#control")
    file_search_tf = min(text_fields, key=lambda c: c["x"]) if text_fields else None
    pl_search_tf = max(text_fields, key=lambda c: c["x"]) if len(text_fields) >= 2 else None

    tree_nodes = find_nodes(d_init[0]["root"], lambda x: x.get("id") == "directoryTree")
    tree_x = int(tree_nodes[0]["x"] + tree_nodes[0]["w"] / 2) if tree_nodes else 140
    tree_y = int(tree_nodes[0]["y"] + tree_nodes[0]["h"] / 2) if tree_nodes else 260

    # Check 1: Files + Playlists sidebar
    init_texts = all_texts(d_init)
    sidebar_ok = (
        "Files" in init_texts
        and "Playlists" in init_texts
        and "Favorites" in init_texts
        and "History" in init_texts
        and "+" in init_texts
        and "album-01" in init_texts
        and btn_add_pl is not None
    )
    results.append(
        (
            "sidebar_files_playlists",
            sidebar_ok,
            f"files+playlists+add_btn present (tree_items={sum(1 for t in init_texts if t.startswith('album-'))})",
        )
    )

    if not all([btn_details, btn_rows, btn_grid, btn_flow, btn_appmenu, btn_add_pl, btn_close, file_search_tf, pl_search_tf]):
        results.append(("gui_controls_lookup", False, "missing required clickable controls"))
        return results

    # Pass 2: Exercise all interactive GUI features in one continuous session
    script_lines = [
        "size 1120 700",
        "wait 500",
        "dump s0_init",
        # Scrolling: wheel over directoryTree
        f"wheel {tree_x} {tree_y} -360",
        "wait 150",
        f"wheel {tree_x} {tree_y} -360",
        "wait 150",
        "dump s1_scroll",
        # View mode segmented pill buttons (4 modes)
        f"click {btn_rows['x']} {btn_rows['y']}",
        "wait 180",
        "dump s2_mode_rows",
        f"click {btn_grid['x']} {btn_grid['y']}",
        "wait 180",
        "dump s2_mode_grid",
        f"click {btn_flow['x']} {btn_flow['y']}",
        "wait 180",
        "dump s2_mode_flow",
        f"click {btn_details['x']} {btn_details['y']}",
        "wait 180",
        "dump s2_mode_details",
        # '+' New Playlist -> Save Playlist dialog
        f"click {btn_add_pl['x']} {btn_add_pl['y']}",
        "wait 220",
        "type My Mix",
        "wait 150",
        "dump s3_save_pl_open",
        "clickables s3_save_pl_clickables",
        "shot s3_save_pl_open",
        "key Escape",
        "wait 180",
        "dump s3_save_pl_closed",
        # File search filter
        f"click {file_search_tf['x']} {file_search_tf['y']}",
        "wait 100",
        "type zebra",
        "wait 450",
        "dump s4_file_search",
        # Clear file search via its '×' button (right side of treeSearchField)
        f"click 261 {file_search_tf['y']}",
        "wait 300",
        "dump s4_file_search_cleared",
        # Playlist search filter
        f"click {pl_search_tf['x']} {pl_search_tf['y']}",
        "wait 100",
        "type chiptune",
        "wait 200",
        "dump s5_pl_search",
        # AppMenu
        f"click {btn_appmenu['x']} {btn_appmenu['y']}",
        "wait 220",
        "dump s6_appmenu_open",
        "shot s6_appmenu_open",
        "key Escape",
        "wait 180",
        "dump s6_appmenu_closed",
        # Titlebar drag on empty toolbar space between sidebar toggle and search bar
        "press 220 24",
        "move 270 34",
        "move 320 44",
        "release 320 44",
        "wait 150",
        "dump s7_titlebar_drag",
        # Window close via ChromeButtons Close
        f"click {btn_close['x']} {btn_close['y']}",
        "wait 200",
        "dump s8_after_close",
        "quit",
    ]

    r1 = run_probe("probe_features.txt", script_lines)
    if r1.returncode != 0:
        results.append(("gui_probe_exit", False, f"rc={r1.returncode}"))
        return results

    # Assert Scrolling
    d_s0 = load_json("s0_init")
    d_s1 = load_json("s1_scroll")
    cy0 = node_content_y(d_s0, "directoryTree")
    cy1 = node_content_y(d_s1, "directoryTree")
    scroll_ok = cy0 == 0 and cy1 is not None and cy1 > 0
    results.append(("wheel_scroll", scroll_ok, f"directoryTree contentY: {cy0} -> {cy1}"))

    # Assert 4 View-Mode Segmented Pill Buttons
    m_rows = view_mode_checked(load_json("s2_mode_rows"))
    m_grid = view_mode_checked(load_json("s2_mode_grid"))
    m_flow = view_mode_checked(load_json("s2_mode_flow"))
    m_det = view_mode_checked(load_json("s2_mode_details"))
    modes_ok = (
        m_rows == [False, True, False, False]
        and m_grid == [False, False, True, False]
        and m_flow == [False, False, False, True]
        and m_det == [True, False, False, False]
    )
    results.append(
        (
            "view_mode_pills",
            modes_ok,
            f"rows={m_rows} grid={m_grid} flow={m_flow} details={m_det}",
        )
    )

    # Assert '+' New Playlist -> Save Playlist dialog with header + OK/Cancel
    d_pl_open = load_json("s3_save_pl_open")
    c_pl_open = load_json("s3_save_pl_clickables")
    d_pl_closed = load_json("s3_save_pl_closed")
    pl_open_texts = all_texts(d_pl_open)
    pl_open_labels = [c.get("label", "") for c in c_pl_open]
    has_ok = "OK" in pl_open_texts or "OK" in pl_open_labels
    has_cancel = "Cancel" in pl_open_texts or "Cancel" in pl_open_labels
    pl_closed_texts = all_texts(d_pl_closed)
    new_pl_ok = (
        "Save Playlist" in pl_open_texts
        and has_ok
        and has_cancel
        and "Save Playlist" not in pl_closed_texts
    )
    results.append(
        (
            "new_playlist_dialog",
            new_pl_ok,
            f"header={'Save Playlist' in pl_open_texts} ok={has_ok} cancel={has_cancel} closed={'Save Playlist' not in pl_closed_texts}",
        )
    )

    # Assert Search filter (file tree live filtering + playlist search input)
    d_fs = load_json("s4_file_search")
    d_fs_clr = load_json("s4_file_search_cleared")
    t_fs = all_texts(d_fs)
    t_fs_clr = all_texts(d_fs_clr)
    t_ps = all_texts(load_json("s5_pl_search"))
    dt_fs = find_nodes(d_fs[0]["root"], lambda x: x.get("id") == "directoryTree")
    dt_clr = find_nodes(d_fs_clr[0]["root"], lambda x: x.get("id") == "directoryTree")
    fs_delegates = find_nodes(dt_fs[0], lambda x: x.get("id") == "treeDelegate") if dt_fs else []
    clr_delegates = find_nodes(dt_clr[0], lambda x: x.get("id") == "treeDelegate") if dt_clr else []
    fs_rows = len(fs_delegates)
    clr_rows = len(clr_delegates)
    has_zebra = any("zebra" in t and "synthwave" in t for t in t_fs)
    file_filtered = (fs_rows == 1) and has_zebra and ("album-01" not in t_fs)
    file_restored = (clr_rows >= 25) and ("album-01" in t_fs_clr)
    pl_entered = "chiptune" in t_ps
    search_ok = file_filtered and file_restored and pl_entered
    results.append(
        (
            "search_filter",
            search_ok,
            f"file_filtered={file_filtered} (rows={fs_rows}) file_restored={file_restored} (rows={clr_rows}) pl_entered={pl_entered}",
        )
    )

    # Assert AppMenu
    t_am_open = all_texts(load_json("s6_appmenu_open"))
    t_am_closed = all_texts(load_json("s6_appmenu_closed"))
    expected_menu = ["Add Files…", "Edit", "View", "Playback", "About Kog…", "Preferences…", "Quit Kog"]
    menu_present = all(item in t_am_open for item in expected_menu)
    menu_closed = "Quit Kog" not in t_am_closed
    results.append(
        (
            "app_menu",
            menu_present and menu_closed,
            f"items_present={menu_present} closed_on_esc={menu_closed}",
        )
    )

    # Assert Titlebar drag (window remains single visible main window & responsive)
    d_drag = load_json("s7_titlebar_drag")
    drag_ok = len(d_drag) == 1 and d_drag[0].get("title") == "Kog"
    results.append(
        (
            "titlebar_drag",
            drag_ok,
            f"windows={len(d_drag)} title={d_drag[0].get('title') if d_drag else None!r}",
        )
    )

    # Assert Close (main window becomes non-visible; visible_windows falls back to all alive windows or 0)
    d_close = load_json("s8_after_close")
    close_ok = (len(d_close) != 1) and (r1.returncode == 0)
    results.append(
        (
            "window_close",
            close_ok,
            f"post_close_dump_windows={len(d_close)} exit_code={r1.returncode}",
        )
    )

    return results


def main():
    if not KOG_BIN.exists():
        print(f"FAIL: binary not found at {KOG_BIN}", file=sys.stderr)
        return 1

    with tempfile.TemporaryDirectory(prefix="kog_feat_") as td_str:
        td = Path(td_str)
        all_results = []
        all_results.extend(run_cli_checks(td))
        all_results.extend(run_gui_checks(td))

    passed = sum(1 for _, ok, _ in all_results if ok)
    total = len(all_results)
    print(f"=== Kog Feature Test Suite ({passed}/{total} passed) ===")
    for name, ok, detail in all_results:
        status = "PASS" if ok else "FAIL"
        print(f"  [{status}] {name}: {detail}")

    return 0 if passed == total else 1


if __name__ == "__main__":
    sys.exit(main())
