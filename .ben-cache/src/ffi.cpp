#include "ben_common.hpp"

Lib ffi__open(const ben::String& name) {
  BEN_TRACE_FN("ffi__open", "/home/ben/src/benos/benlang/stdlib/ffi.ben", 7);
  BEN_TRACE_LINE(8);
  auto h = [&]() { return ben::ffi_dlopen(name);
}();
  BEN_TRACE_LINE(10);
  return Lib{ben::move(h)};
}

bool ffi__write_ppm(const ben::String& path, int64_t w, int64_t h, int64_t data_ptr, int64_t total_bytes, int64_t format, int64_t bpl) {
  BEN_TRACE_FN("ffi__write_ppm", "/home/ben/src/benos/benlang/stdlib/ffi.ben", 25);
  BEN_TRACE_LINE(26);
  if ((((path.empty() || (w <= static_cast<int64_t>(0LL))) || (h <= static_cast<int64_t>(0LL))) || (data_ptr == static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(28);
  auto ok = false;
  BEN_TRACE_LINE(29);
  {
    auto self_h = ben::ffi_dlopen(ben::String(""));
    auto fn_open = ben::ffi_dlsym(self_h, ben::String("open"));
    auto fn_write = ben::ffi_dlsym(self_h, ben::String("write"));
    auto fn_close = ben::ffi_dlsym(self_h, ben::String("close"));
    auto pstr = ben::ffi_cstr(path);
    auto fd_raw = ben::ffi_call3(fn_open, pstr, static_cast<int64_t>(577LL), static_cast<int64_t>(420LL));
    auto fd_u = (fd_raw & static_cast<int64_t>(4294967295LL));
    auto fd = fd_u;
    if ((fd_u >= static_cast<int64_t>(2147483648LL))) {
      fd = (fd_u - static_cast<int64_t>(4294967296LL));
    }
    if ((fd >= static_cast<int64_t>(0LL))) {
      auto hdr = (ben::String("P6\n") + ben::to_str(w) + ben::String(" ") + ben::to_str(h) + ben::String("\n255\n"));
      (void)(ben::ffi_call3(fn_write, fd, ben::ffi_cstr(hdr), __ben_field_or_len(hdr)));
      if ((format == static_cast<int64_t>(1LL))) {
        auto want = ((w * h) * static_cast<int64_t>(3LL));
        if ((want > total_bytes)) {
          want = total_bytes;
        }
        int64_t off = static_cast<int64_t>(0LL);
        while ((off < want)) {
          auto n = ben::ffi_call3(fn_write, fd, (data_ptr + off), (want - off));
          if ((n <= static_cast<int64_t>(0LL))) {
            break;
          }
          off += n;
        }
      } else {
        auto row = ben::ffi_alloc((w * static_cast<int64_t>(3LL)));
        if ((row != static_cast<int64_t>(0LL))) {
          int64_t y = static_cast<int64_t>(0LL);
          while ((y < h)) {
            int64_t x = static_cast<int64_t>(0LL);
            while ((x < w)) {
              auto idx = ((y * bpl) + x);
              int64_t v = static_cast<int64_t>(255LL);
              if (((idx >= static_cast<int64_t>(0LL)) && (idx < total_bytes))) {
                v = ben::ffi_read_u8(data_ptr, idx);
              }
              ben::ffi_write_u8(row, (x * static_cast<int64_t>(3LL)), v);
              ben::ffi_write_u8(row, ((x * static_cast<int64_t>(3LL)) + static_cast<int64_t>(1LL)), v);
              ben::ffi_write_u8(row, ((x * static_cast<int64_t>(3LL)) + static_cast<int64_t>(2LL)), v);
              x += static_cast<int64_t>(1LL);
            }
            (void)(ben::ffi_call3(fn_write, fd, row, (w * static_cast<int64_t>(3LL))));
            y += static_cast<int64_t>(1LL);
          }
          ben::ffi_free(row);
        }
      }
      (void)(ben::ffi_call1(fn_close, fd));
      ok = true;
    }
  }
  BEN_TRACE_LINE(74);
  return ok;
}

