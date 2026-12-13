#include "ben_common.hpp"

ben::Result<ben::String, IoError> fs__read_text(const ben::String& path) {
  BEN_TRACE_FN("fs__read_text", "/home/ben/src/benos/benlang/stdlib/fs.ben", 9);
  BEN_TRACE_LINE(10);
  auto __try_txt = ben::fs_read(path);
  if (!__try_txt) return __ben_try_err(__try_txt.error());
  auto txt = ben::move(*__try_txt);
  BEN_TRACE_LINE(11);
  return txt;
}

ben::Result<ben::Unit, IoError> fs__write_text(const ben::String& path, const ben::String& content) {
  BEN_TRACE_FN("fs__write_text", "/home/ben/src/benos/benlang/stdlib/fs.ben", 14);
  BEN_TRACE_LINE(15);
  (void)((ben::fs_write(path, content)).unwrap());
  BEN_TRACE_LINE(16);
  return ben::Unit{};
}

bool fs__path_exists(const ben::String& path) {
  BEN_TRACE_FN("fs__path_exists", "/home/ben/src/benos/benlang/stdlib/fs.ben", 19);
  BEN_TRACE_LINE(19);
  return ben::fs_exists(path);
}

ben::Result<ben::Unit, IoError> fs__remove_file(const ben::String& path) {
  BEN_TRACE_FN("fs__remove_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 22);
  BEN_TRACE_LINE(23);
  (void)((ben::fs_remove(path)).unwrap());
  BEN_TRACE_LINE(24);
  return ben::Unit{};
}

ben::String fs__parent_dir(const ben::String& path) {
  BEN_TRACE_FN("fs__parent_dir", "/home/ben/src/benos/benlang/stdlib/fs.ben", 27);
  BEN_TRACE_LINE(28);
  auto idx = ben::str_rfind(path, ben::String("/"));
  BEN_TRACE_LINE(29);
  if ((idx <= static_cast<int64_t>(0LL))) {
    return ben::String(".");
  }
  BEN_TRACE_LINE(31);
  return ben::ben_slice(path, static_cast<int64_t>(0LL), idx);
}

ben::String fs__basename(const ben::String& path) {
  BEN_TRACE_FN("fs__basename", "/home/ben/src/benos/benlang/stdlib/fs.ben", 34);
  BEN_TRACE_LINE(35);
  auto idx = ben::str_rfind(path, ben::String("/"));
  BEN_TRACE_LINE(36);
  if ((idx < static_cast<int64_t>(0LL))) {
    return path;
  }
  BEN_TRACE_LINE(38);
  return ben::ben_slice(path, (idx + static_cast<int64_t>(1LL)), static_cast<int64_t>(path.size()));
}

ben::Result<ben::Unit, IoError> fs__install_matching(const ben::String& src, const ben::String& dst_dir, const ben::String& pattern) {
  BEN_TRACE_FN("fs__install_matching", "/home/ben/src/benos/benlang/stdlib/fs.ben", 41);
  BEN_TRACE_LINE(42);
  (void)((fs__mkdir_p(dst_dir)).unwrap());
  BEN_TRACE_LINE(43);
  { auto __ben_iter = fs__glob_files(src, pattern);
  for (const auto& p : __ben_iter) {
    (void)((fs__copy_file(p, (ben::to_str(dst_dir) + ben::String("/") + ben::to_str(fs__basename(p))))).unwrap());
  } }
  BEN_TRACE_LINE(45);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__copy_subdirs(const ben::String& src, const ben::String& dst, const ben::Array<ben::String>& subdirs) {
  BEN_TRACE_FN("fs__copy_subdirs", "/home/ben/src/benos/benlang/stdlib/fs.ben", 48);
  BEN_TRACE_LINE(49);
  (void)((fs__mkdir_p(dst)).unwrap());
  BEN_TRACE_LINE(50);
  { auto __ben_iter = subdirs;
  for (const auto& d : __ben_iter) {
    auto s = (ben::to_str(src) + ben::String("/") + ben::to_str(d));
    if (ben::fs_exists(s)) {
      (void)((fs__copy_tree(s, (ben::to_str(dst) + ben::String("/") + ben::to_str(d)))).unwrap());
    }
  } }
  BEN_TRACE_LINE(54);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__patch_file(const ben::String& path, const ben::String& old, const ben::String& rep) {
  BEN_TRACE_FN("fs__patch_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 57);
  BEN_TRACE_LINE(58);
  auto __try_txt = fs__read_text(path);
  if (!__try_txt) return __ben_try_err(__try_txt.error());
  auto txt = ben::move(*__try_txt);
  BEN_TRACE_LINE(59);
  return fs__write_text(path, string__replace(txt, ben::make_arr_or_tup(old, rep)));
}

ben::Result<ben::Unit, IoError> fs__mkdir_p(const ben::String& path) {
  BEN_TRACE_FN("fs__mkdir_p", "/home/ben/src/benos/benlang/stdlib/fs.ben", 62);
  BEN_TRACE_LINE(63);
  if (path.empty()) {
    return ben::Unit{};
  }
  BEN_TRACE_LINE(65);
  if (ben::fs_exists(path)) {
    return ben::Unit{};
  }
  BEN_TRACE_LINE(67);
  auto failed = false;
  BEN_TRACE_LINE(68);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_mkdir = ben::ffi_dlsym(h, ben::String("mkdir"));
    auto parts = ben::str_split(path, ben::String("/"));
    auto cur = ben::String("");
    if (ben::str_starts_with(path, ben::String("/"))) {
      cur = ben::String("/");
    }
    { auto __ben_iter = parts;
    for (const auto& seg : __ben_iter) {
      if (seg.empty()) {
        continue;
      }
      if ((cur.empty() || (cur == ben::String("/")))) {
        cur = (ben::to_str(cur) + ben::to_str(seg));
      } else {
        cur = (ben::to_str(cur) + ben::String("/") + ben::to_str(seg));
      }
      if ((!ben::fs_exists(cur))) {
        auto rc = (ben::ffi_call2(fn_mkdir, ben::ffi_cstr(cur), static_cast<int64_t>(493LL)) & static_cast<int64_t>(4294967295LL));
        if (((rc != static_cast<int64_t>(0LL)) && (!ben::fs_exists(cur)))) {
          failed = true;
          break;
        }
      }
    } }
  }
  BEN_TRACE_LINE(88);
  if (failed) {
    return __ben_try_err((ben::String("mkdir_p failed: ") + ben::to_str(path)));
  }
  BEN_TRACE_LINE(90);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__chdir(const ben::String& dir) {
  BEN_TRACE_FN("fs__chdir", "/home/ben/src/benos/benlang/stdlib/fs.ben", 93);
  BEN_TRACE_LINE(94);
  auto rc = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(95);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_chdir = ben::ffi_dlsym(h, ben::String("chdir"));
    rc = (ben::ffi_call1(fn_chdir, ben::ffi_cstr(dir)) & static_cast<int64_t>(4294967295LL));
  }
  BEN_TRACE_LINE(99);
  if ((rc != static_cast<int64_t>(0LL))) {
    return __ben_try_err(error__io_last(ben::String("chdir"), dir));
  }
  BEN_TRACE_LINE(101);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__chmod(const ben::String& path, int64_t mode) {
  BEN_TRACE_FN("fs__chmod", "/home/ben/src/benos/benlang/stdlib/fs.ben", 104);
  BEN_TRACE_LINE(105);
  auto rc = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(106);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_chmod = ben::ffi_dlsym(h, ben::String("chmod"));
    rc = (ben::ffi_call2(fn_chmod, ben::ffi_cstr(path), mode) & static_cast<int64_t>(4294967295LL));
  }
  BEN_TRACE_LINE(110);
  if ((rc != static_cast<int64_t>(0LL))) {
    return __ben_try_err((ben::String("chmod failed: ") + ben::to_str(path)));
  }
  BEN_TRACE_LINE(112);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__symlink(const ben::String& target, const ben::String& link_path) {
  BEN_TRACE_FN("fs__symlink", "/home/ben/src/benos/benlang/stdlib/fs.ben", 115);
  BEN_TRACE_LINE(116);
  auto rc = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(117);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_symlink = ben::ffi_dlsym(h, ben::String("symlink"));
    rc = (ben::ffi_call2(fn_symlink, ben::ffi_cstr(target), ben::ffi_cstr(link_path)) & static_cast<int64_t>(4294967295LL));
  }
  BEN_TRACE_LINE(121);
  if ((rc != static_cast<int64_t>(0LL))) {
    return __ben_try_err((ben::String("symlink failed: ") + ben::to_str(link_path) + ben::String(" -> ") + ben::to_str(target)));
  }
  BEN_TRACE_LINE(123);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__copy_file(const ben::String& src, const ben::String& dst) {
  BEN_TRACE_FN("fs__copy_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 126);
  BEN_TRACE_LINE(127);
  (void)((fs__mkdir_p(fs__parent_dir(dst))).unwrap());
  BEN_TRACE_LINE(128);
  auto ok = false;
  BEN_TRACE_LINE(129);
  {
    auto libc = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(libc, ben::String("open"));
    auto fn_read = ben::ffi_dlsym(libc, ben::String("read"));
    auto fn_write = ben::ffi_dlsym(libc, ben::String("write"));
    auto fn_close = ben::ffi_dlsym(libc, ben::String("close"));
    auto fn_access = ben::ffi_dlsym(libc, ben::String("access"));
    if (((((fn_open != static_cast<int64_t>(0LL)) && (fn_read != static_cast<int64_t>(0LL))) && (fn_write != static_cast<int64_t>(0LL))) && (fn_close != static_cast<int64_t>(0LL)))) {
      int64_t mode = static_cast<int64_t>(420LL);
      if (((fn_access != static_cast<int64_t>(0LL)) && (ben::ffi_call2(fn_access, ben::ffi_cstr(src), static_cast<int64_t>(1LL)) == static_cast<int64_t>(0LL)))) {
        mode = static_cast<int64_t>(493LL);
      }
      auto sfd = ben::ffi_call3(fn_open, ben::ffi_cstr(src), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL));
      if ((sfd >= static_cast<int64_t>(0LL))) {
        auto dfd = ben::ffi_call3(fn_open, ben::ffi_cstr(dst), static_cast<int64_t>(577LL), mode);
        if ((dfd >= static_cast<int64_t>(0LL))) {
          auto buf = ben::ffi_alloc(static_cast<int64_t>(65536LL));
          ok = true;
          while (true) {
            auto n = ben::ffi_call3(fn_read, sfd, buf, static_cast<int64_t>(65536LL));
            if ((n <= static_cast<int64_t>(0LL))) {
              break;
            }
            int64_t off = static_cast<int64_t>(0LL);
            while ((off < n)) {
              auto w = ben::ffi_call3(fn_write, dfd, (buf + off), (n - off));
              if ((w <= static_cast<int64_t>(0LL))) {
                ok = false;
                break;
              }
              off += w;
            }
            if ((!ok)) {
              break;
            }
          }
          ben::ffi_free(buf);
          (void)(ben::ffi_call1(fn_close, dfd));
        }
        (void)(ben::ffi_call1(fn_close, sfd));
      }
    }
  }
  BEN_TRACE_LINE(163);
  if ((!ok)) {
    return __ben_try_err((ben::String("copy_file failed: ") + ben::to_str(src) + ben::String(" -> ") + ben::to_str(dst)));
  }
  BEN_TRACE_LINE(165);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__write_file(const ben::String& path, const ben::String& content, int64_t mode) {
  BEN_TRACE_FN("fs__write_file", "/home/ben/src/benos/benlang/stdlib/fs.ben", 168);
  BEN_TRACE_LINE(169);
  (void)((fs__mkdir_p(fs__parent_dir(path))).unwrap());
  BEN_TRACE_LINE(170);
  (void)((fs__write_text(path, content)).unwrap());
  BEN_TRACE_LINE(171);
  return fs__chmod(path, mode);
}

ben::Result<ben::Unit, IoError> fs__write_file_mode(const ben::String& path, const ben::String& content, int64_t mode) {
  BEN_TRACE_FN("fs__write_file_mode", "/home/ben/src/benos/benlang/stdlib/fs.ben", 174);
  BEN_TRACE_LINE(175);
  return fs__write_file(path, content, mode);
}

ben::Result<ben::Unit, IoError> fs__write_exec(const ben::String& path, const ben::String& content) {
  BEN_TRACE_FN("fs__write_exec", "/home/ben/src/benos/benlang/stdlib/fs.ben", 178);
  BEN_TRACE_LINE(179);
  return fs__write_file_mode(path, content, static_cast<int64_t>(493LL));
}

ben::String fs__read_link(const ben::String& path) {
  BEN_TRACE_FN("fs__read_link", "/home/ben/src/benos/benlang/stdlib/fs.ben", 182);
  BEN_TRACE_LINE(183);
  auto target = ben::String("");
  BEN_TRACE_LINE(184);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_rl = ben::ffi_dlsym(h, ben::String("readlink"));
    if ((fn_rl != static_cast<int64_t>(0LL))) {
      auto buf = ben::ffi_alloc(static_cast<int64_t>(4096LL));
      auto n = ben::ffi_call3(fn_rl, ben::ffi_cstr(path), buf, static_cast<int64_t>(4095LL));
      if ((n > static_cast<int64_t>(0LL))) {
        ben::ffi_write_u8(buf, n, static_cast<int64_t>(0LL));
        target = ben::ffi_read_cstr(buf);
      }
      ben::ffi_free(buf);
    }
  }
  BEN_TRACE_LINE(194);
  return target;
}

ben::Result<ben::Unit, IoError> fs__copy_tree(const ben::String& src, const ben::String& dst) {
  BEN_TRACE_FN("fs__copy_tree", "/home/ben/src/benos/benlang/stdlib/fs.ben", 197);
  BEN_TRACE_LINE(198);
  if (fs_is_symlink(src)) {
    auto tgt = fs__read_link(src);
    if ((!tgt.empty())) {
      (void)((fs__mkdir_p(fs__parent_dir(dst))).unwrap());
      if (ben::fs_exists(dst)) {
        (void)((fs__remove_file(dst)).unwrap());
      }
      (void)((fs__symlink(tgt, dst)).unwrap());
    }
    return ben::Unit{};
  }
  BEN_TRACE_LINE(206);
  if (fs_is_dir(src)) {
    (void)((fs__mkdir_p(dst)).unwrap());
    { auto __ben_iter = fs__list_dir(src);
    for (const auto& name : __ben_iter) {
      (void)((fs__copy_tree((ben::to_str(src) + ben::String("/") + ben::to_str(name)), (ben::to_str(dst) + ben::String("/") + ben::to_str(name)))).unwrap());
    } }
    return ben::Unit{};
  }
  BEN_TRACE_LINE(211);
  return fs__copy_file(src, dst);
}

ben::Result<ben::Unit, IoError> fs__remove_tree(const ben::String& path) {
  BEN_TRACE_FN("fs__remove_tree", "/home/ben/src/benos/benlang/stdlib/fs.ben", 214);
  BEN_TRACE_LINE(215);
  (void)((ben::proc_exec(ben::String("rm"), ben::make_arr_or_tup(ben::String("-rf"), path))).unwrap());
  BEN_TRACE_LINE(216);
  return ben::Unit{};
}

ben::Result<ben::Unit, IoError> fs__move_path(const ben::String& src, const ben::String& dst) {
  BEN_TRACE_FN("fs__move_path", "/home/ben/src/benos/benlang/stdlib/fs.ben", 219);
  BEN_TRACE_LINE(220);
  (void)((ben::proc_exec(ben::String("mv"), ben::make_arr_or_tup(src, dst))).unwrap());
  BEN_TRACE_LINE(221);
  return ben::Unit{};
}

ben::Array<ben::String> fs__list_dir(const ben::String& dir) {
  BEN_TRACE_FN("fs__list_dir", "/home/ben/src/benos/benlang/stdlib/fs.ben", 224);
  BEN_TRACE_LINE(225);
  auto out = ben::or_else(ben::proc_exec(ben::String("ls"), ben::make_arr_or_tup(ben::String("-1A"), dir)), ben::String(""));
  BEN_TRACE_LINE(226);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(227);
  { auto __ben_iter = ben::RsValue::field_or_lines(out);
  for (const auto& line : __ben_iter) {
    auto t = line.trim();
    if ((!t.empty())) {
      items.push_back(t);
    }
  } }
  BEN_TRACE_LINE(231);
  return items;
}

ben::Array<ben::String> fs__glob_files(const ben::String& dir, const ben::String& pattern) {
  BEN_TRACE_FN("fs__glob_files", "/home/ben/src/benos/benlang/stdlib/fs.ben", 234);
  BEN_TRACE_LINE(235);
  auto out = ben::or_else(ben::proc_exec(ben::String("find"), ben::make_arr_or_tup(dir, ben::String("-name"), pattern)), ben::String(""));
  BEN_TRACE_LINE(236);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(237);
  { auto __ben_iter = ben::RsValue::field_or_lines(out);
  for (const auto& line : __ben_iter) {
    auto t = line.trim();
    if ((!t.empty())) {
      items.push_back(t);
    }
  } }
  BEN_TRACE_LINE(241);
  return items;
}

Glob fs__glob(const ben::String& pattern) {
  BEN_TRACE_FN("fs__glob", "/home/ben/src/benos/benlang/stdlib/fs.ben", 247);
  BEN_TRACE_LINE(248);
  return Glob{pattern};
}

ben::Array<ben::String> fs__glob_match(const ben::String& dir, const Glob& g) {
  BEN_TRACE_FN("fs__glob_match", "/home/ben/src/benos/benlang/stdlib/fs.ben", 252);
  BEN_TRACE_LINE(253);
  return fs__glob_files(dir, g.pattern);
}

ben::Result<ben::String, IoError> fs__stage_src(const ben::String& src, const ben::String& dst) {
  BEN_TRACE_FN("fs__stage_src", "/home/ben/src/benos/benlang/stdlib/fs.ben", 256);
  BEN_TRACE_LINE(257);
  (void)((fs__copy_tree(src, dst)).unwrap());
  BEN_TRACE_LINE(258);
  (void)((ben::proc_exec(ben::String("chmod"), ben::make_arr_or_tup(ben::String("-R"), ben::String("u+w"), dst))).unwrap());
  BEN_TRACE_LINE(259);
  return dst;
}

ben::Result<ben::Unit, IoError> fs__merge_tree(const ben::String& src_dir, const ben::String& dst_dir) {
  BEN_TRACE_FN("fs__merge_tree", "/home/ben/src/benos/benlang/stdlib/fs.ben", 262);
  BEN_TRACE_LINE(263);
  if ((!ben::fs_exists(src_dir))) {
    return ben::Unit{};
  }
  BEN_TRACE_LINE(265);
  (void)((fs__mkdir_p(dst_dir)).unwrap());
  BEN_TRACE_LINE(266);
  { auto __ben_iter = fs__list_dir(src_dir);
  for (const auto& name : __ben_iter) {
    auto sp = (ben::to_str(src_dir) + ben::String("/") + ben::to_str(name));
    auto dp = (ben::to_str(dst_dir) + ben::String("/") + ben::to_str(name));
    if ((fs_is_dir(sp) && (!fs_is_symlink(sp)))) {
      (void)((fs__merge_tree(sp, dp)).unwrap());
    } else {
      if ((ben::fs_exists(dp) || fs_is_symlink(dp))) {
        (void)((fs__remove_file(dp)).unwrap());
      }
      (void)((fs__symlink(sp, dp)).unwrap());
    }
  } }
  BEN_TRACE_LINE(275);
  return ben::Unit{};
}

