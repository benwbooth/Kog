#include "ben_common.hpp"

int64_t net___libc(const ben::String& sym) {
  BEN_TRACE_FN("net___libc", "/home/ben/src/benos/benlang/stdlib/net.ben", 6);
  BEN_TRACE_LINE(7);
  auto h = ben::ffi_dlopen(ben::String(""));
  return ben::ffi_dlsym(h, sym);
}

int64_t net___i32_sext(int64_t v) {
  BEN_TRACE_FN("net___i32_sext", "/home/ben/src/benos/benlang/stdlib/net.ben", 11);
  BEN_TRACE_LINE(12);
  auto u = (v & static_cast<int64_t>(4294967295LL));
  BEN_TRACE_LINE(13);
  if ((u >= static_cast<int64_t>(2147483648LL))) {
    return (u - static_cast<int64_t>(4294967296LL));
  }
  BEN_TRACE_LINE(15);
  return u;
}

ben::Result<int64_t, IoError> net__net_listen(const ben::String& host, int64_t port) {
  BEN_TRACE_FN("net__net_listen", "/home/ben/src/benos/benlang/stdlib/net.ben", 17);
  BEN_TRACE_LINE(18);
  auto fn_socket = net___libc(ben::String("socket"));
  auto fn_setsockopt = net___libc(ben::String("setsockopt"));
  auto fn_inet_pton = net___libc(ben::String("inet_pton"));
  auto fn_bind = net___libc(ben::String("bind"));
  auto fn_listen = net___libc(ben::String("listen"));
  auto fn_close = net___libc(ben::String("close"));
  auto fd = net___i32_sext(ben::ffi_call3(fn_socket, static_cast<int64_t>(2LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL)));
  if ((fd < static_cast<int64_t>(0LL))) {
    return __ben_try_err(ben::String("socket() failed"));
  }
  auto opt = ben::ffi_alloc(static_cast<int64_t>(8LL));
  ben::ffi_write_i32(opt, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  (void)(ben::ffi_call5(fn_setsockopt, fd, static_cast<int64_t>(1LL), static_cast<int64_t>(2LL), opt, static_cast<int64_t>(4LL)));
  ben::ffi_free(opt);
  auto addr = ben::ffi_alloc(static_cast<int64_t>(16LL));
  ben::ffi_memset(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(2LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(2LL), ((port >> static_cast<int64_t>(8LL)) & static_cast<int64_t>(255LL)));
  ben::ffi_write_u8(addr, static_cast<int64_t>(3LL), (port & static_cast<int64_t>(255LL)));
  if (((__ben_field_or_len(host) > static_cast<int64_t>(0LL)) && (host != ben::String("0.0.0.0")))) {
    auto hptr = ben::ffi_cstr(host);
    (void)(ben::ffi_call3(fn_inet_pton, static_cast<int64_t>(2LL), hptr, (addr + static_cast<int64_t>(4LL))));
  }
  auto br = net___i32_sext(ben::ffi_call3(fn_bind, fd, addr, static_cast<int64_t>(16LL)));
  ben::ffi_free(addr);
  if ((br < static_cast<int64_t>(0LL))) {
    (void)(ben::ffi_call1(fn_close, fd));
    return __ben_try_err(ben::String("bind() failed"));
  }
  auto lr = net___i32_sext(ben::ffi_call2(fn_listen, fd, static_cast<int64_t>(64LL)));
  if ((lr < static_cast<int64_t>(0LL))) {
    (void)(ben::ffi_call1(fn_close, fd));
    return __ben_try_err(ben::String("listen() failed"));
  }
  return fd;
}

ben::Result<int64_t, IoError> net__net_accept(int64_t listen_fd) {
  BEN_TRACE_FN("net__net_accept", "/home/ben/src/benos/benlang/stdlib/net.ben", 54);
  BEN_TRACE_LINE(55);
  auto fn_accept = net___libc(ben::String("accept"));
  auto cfd = net___i32_sext(ben::ffi_call3(fn_accept, listen_fd, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)));
  if ((cfd < static_cast<int64_t>(0LL))) {
    return __ben_try_err(ben::String("accept() failed"));
  }
  return cfd;
}

ben::String net__net_read(int64_t fd, int64_t max_bytes) {
  BEN_TRACE_FN("net__net_read", "/home/ben/src/benos/benlang/stdlib/net.ben", 62);
  BEN_TRACE_LINE(63);
  if ((max_bytes <= static_cast<int64_t>(0LL))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(65);
  auto fn_read = net___libc(ben::String("read"));
  auto buf = ben::ffi_alloc((max_bytes + static_cast<int64_t>(1LL)));
  auto n = ben::ffi_call3(fn_read, fd, buf, max_bytes);
  if ((n <= static_cast<int64_t>(0LL))) {
    ben::ffi_free(buf);
    return ben::String("");
  }
  auto out = ben::String("");
  int64_t i = static_cast<int64_t>(0LL);
  while ((i < n)) {
    out += ben::str_from_byte(ben::ffi_read_u8(buf, i));
    i += static_cast<int64_t>(1LL);
  }
  ben::ffi_free(buf);
  return out;
}

int64_t net__net_write(int64_t fd, const ben::String& data) {
  BEN_TRACE_FN("net__net_write", "/home/ben/src/benos/benlang/stdlib/net.ben", 80);
  BEN_TRACE_LINE(81);
  auto fn_write = net___libc(ben::String("write"));
  auto n = __ben_field_or_len(data);
  if ((n == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  auto buf = ben::ffi_alloc(n);
  int64_t i = static_cast<int64_t>(0LL);
  while ((i < n)) {
    ben::ffi_write_u8(buf, i, ben::str_byte_at(data, i));
    i += static_cast<int64_t>(1LL);
  }
  auto written = ben::ffi_call3(fn_write, fd, buf, n);
  ben::ffi_free(buf);
  return written;
}

void net__net_close(int64_t fd) {
  BEN_TRACE_FN("net__net_close", "/home/ben/src/benos/benlang/stdlib/net.ben", 95);
  BEN_TRACE_LINE(96);
  if ((fd >= static_cast<int64_t>(0LL))) {
    {
      auto fn_close = net___libc(ben::String("close"));
      (void)(ben::ffi_call1(fn_close, fd));
    }
  }
}

int64_t net__unix_connect(const ben::String& path, int64_t timeout_ms) {
  BEN_TRACE_FN("net__unix_connect", "/home/ben/src/benos/benlang/stdlib/net.ben", 101);
  BEN_TRACE_LINE(102);
  auto fn_socket = net___libc(ben::String("socket"));
  auto fn_setsockopt = net___libc(ben::String("setsockopt"));
  auto fn_connect = net___libc(ben::String("connect"));
  auto fn_close = net___libc(ben::String("close"));
  auto fd = net___i32_sext(ben::ffi_call3(fn_socket, static_cast<int64_t>(1LL), static_cast<int64_t>(524289LL), static_cast<int64_t>(0LL)));
  if ((fd < static_cast<int64_t>(0LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  if ((timeout_ms > static_cast<int64_t>(0LL))) {
    auto tv = ben::ffi_alloc(static_cast<int64_t>(16LL));
    ben::ffi_write_i64(tv, static_cast<int64_t>(0LL), (timeout_ms / static_cast<int64_t>(1000LL)));
    ben::ffi_write_i64(tv, static_cast<int64_t>(8LL), ((timeout_ms % static_cast<int64_t>(1000LL)) * static_cast<int64_t>(1000LL)));
    (void)(ben::ffi_call5(fn_setsockopt, fd, static_cast<int64_t>(1LL), static_cast<int64_t>(20LL), tv, static_cast<int64_t>(16LL)));
    (void)(ben::ffi_call5(fn_setsockopt, fd, static_cast<int64_t>(1LL), static_cast<int64_t>(21LL), tv, static_cast<int64_t>(16LL)));
    ben::ffi_free(tv);
  }
  auto addr = ben::ffi_alloc(static_cast<int64_t>(110LL));
  ben::ffi_memset(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(110LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(1LL));
  ben::ffi_write_u8(addr, static_cast<int64_t>(1LL), static_cast<int64_t>(0LL));
  auto plen = __ben_field_or_len(path);
  if ((plen > static_cast<int64_t>(107LL))) {
    plen = static_cast<int64_t>(107LL);
  }
  int64_t i = static_cast<int64_t>(0LL);
  while ((i < plen)) {
    ben::ffi_write_u8(addr, (static_cast<int64_t>(2LL) + i), ben::str_byte_at(path, i));
    i += static_cast<int64_t>(1LL);
  }
  auto cr = net___i32_sext(ben::ffi_call3(fn_connect, fd, addr, static_cast<int64_t>(110LL)));
  ben::ffi_free(addr);
  if ((cr != static_cast<int64_t>(0LL))) {
    (void)(ben::ffi_call1(fn_close, fd));
    return (-static_cast<int64_t>(1LL));
  }
  return fd;
}

int64_t net__unix_write(int64_t fd, const ben::String& data) {
  BEN_TRACE_FN("net__unix_write", "/home/ben/src/benos/benlang/stdlib/net.ben", 137);
  BEN_TRACE_LINE(138);
  if ((fd < static_cast<int64_t>(0LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(140);
  auto fn_write = net___libc(ben::String("write"));
  auto n = __ben_field_or_len(data);
  auto buf = ben::ffi_alloc((n + static_cast<int64_t>(1LL)));
  int64_t i = static_cast<int64_t>(0LL);
  while ((i < n)) {
    ben::ffi_write_u8(buf, i, ben::str_byte_at(data, i));
    i += static_cast<int64_t>(1LL);
  }
  int64_t sent = static_cast<int64_t>(0LL);
  while ((sent < n)) {
    auto w = ben::ffi_call3(fn_write, fd, (buf + sent), (n - sent));
    if ((w <= static_cast<int64_t>(0LL))) {
      ben::ffi_free(buf);
      return (-static_cast<int64_t>(1LL));
    }
    sent += w;
  }
  ben::ffi_free(buf);
  return sent;
}

bool net__unix_write_u32_le(int64_t fd, int64_t val) {
  BEN_TRACE_FN("net__unix_write_u32_le", "/home/ben/src/benos/benlang/stdlib/net.ben", 158);
  BEN_TRACE_LINE(159);
  if ((fd < static_cast<int64_t>(0LL))) {
    return false;
  }
  BEN_TRACE_LINE(161);
  auto fn_write = net___libc(ben::String("write"));
  auto buf = ben::ffi_alloc(static_cast<int64_t>(4LL));
  ben::ffi_write_u8(buf, static_cast<int64_t>(0LL), (val & static_cast<int64_t>(255LL)));
  ben::ffi_write_u8(buf, static_cast<int64_t>(1LL), ((val >> static_cast<int64_t>(8LL)) & static_cast<int64_t>(255LL)));
  ben::ffi_write_u8(buf, static_cast<int64_t>(2LL), ((val >> static_cast<int64_t>(16LL)) & static_cast<int64_t>(255LL)));
  ben::ffi_write_u8(buf, static_cast<int64_t>(3LL), ((val >> static_cast<int64_t>(24LL)) & static_cast<int64_t>(255LL)));
  auto w = ben::ffi_call3(fn_write, fd, buf, static_cast<int64_t>(4LL));
  ben::ffi_free(buf);
  return (w == static_cast<int64_t>(4LL));
}

int64_t net__unix_read_u32_le(int64_t fd) {
  BEN_TRACE_FN("net__unix_read_u32_le", "/home/ben/src/benos/benlang/stdlib/net.ben", 172);
  BEN_TRACE_LINE(173);
  if ((fd < static_cast<int64_t>(0LL))) {
    return (-static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(175);
  auto fn_read = net___libc(ben::String("read"));
  auto buf = ben::ffi_alloc(static_cast<int64_t>(4LL));
  int64_t got = static_cast<int64_t>(0LL);
  while ((got < static_cast<int64_t>(4LL))) {
    auto n = ben::ffi_call3(fn_read, fd, (buf + got), (static_cast<int64_t>(4LL) - got));
    if ((n <= static_cast<int64_t>(0LL))) {
      ben::ffi_free(buf);
      return (-static_cast<int64_t>(1LL));
    }
    got += n;
  }
  auto b0 = ben::ffi_read_u8(buf, static_cast<int64_t>(0LL));
  auto b1 = ben::ffi_read_u8(buf, static_cast<int64_t>(1LL));
  auto b2 = ben::ffi_read_u8(buf, static_cast<int64_t>(2LL));
  auto b3 = ben::ffi_read_u8(buf, static_cast<int64_t>(3LL));
  ben::ffi_free(buf);
  return (((b0 | (b1 << static_cast<int64_t>(8LL))) | (b2 << static_cast<int64_t>(16LL))) | (b3 << static_cast<int64_t>(24LL)));
}

ben::String net__unix_read_n(int64_t fd, int64_t count) {
  BEN_TRACE_FN("net__unix_read_n", "/home/ben/src/benos/benlang/stdlib/net.ben", 192);
  BEN_TRACE_LINE(193);
  if (((fd < static_cast<int64_t>(0LL)) || (count <= static_cast<int64_t>(0LL)))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(195);
  auto cap = count;
  BEN_TRACE_LINE(196);
  if ((cap > static_cast<int64_t>(16777216LL))) {
    cap = static_cast<int64_t>(16777216LL);
  }
  BEN_TRACE_LINE(198);
  auto fn_read = net___libc(ben::String("read"));
  auto buf = ben::ffi_alloc((cap + static_cast<int64_t>(1LL)));
  int64_t got = static_cast<int64_t>(0LL);
  while ((got < cap)) {
    auto n = ben::ffi_call3(fn_read, fd, (buf + got), (cap - got));
    if ((n <= static_cast<int64_t>(0LL))) {
      break;
    }
    got += n;
  }
  auto out = ben::String("");
  int64_t i = static_cast<int64_t>(0LL);
  while ((i < got)) {
    out += ben::str_from_byte(ben::ffi_read_u8(buf, i));
    i += static_cast<int64_t>(1LL);
  }
  ben::ffi_free(buf);
  return out;
}

void net__unix_close(int64_t fd) {
  BEN_TRACE_FN("net__unix_close", "/home/ben/src/benos/benlang/stdlib/net.ben", 215);
  BEN_TRACE_LINE(216);
  net__net_close(fd);
}

