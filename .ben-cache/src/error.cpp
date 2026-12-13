#include "ben_common.hpp"

int64_t error__last_errno() {
  BEN_TRACE_FN("error__last_errno", "/home/ben/src/benos/benlang/stdlib/error.ben", 60);
  BEN_TRACE_LINE(61);
  int64_t e = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(62);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_loc = ben::ffi_dlsym(h, ben::String("__errno_location"));
    if ((fn_loc != static_cast<int64_t>(0LL))) {
      auto ptr = ben::ffi_call0(fn_loc);
      if ((ptr != static_cast<int64_t>(0LL))) {
        e = ben::ffi_read_i32(ptr, static_cast<int64_t>(0LL));
      }
    }
  }
  BEN_TRACE_LINE(69);
  return e;
}

IoErrorKind error__kind_from_errno(int64_t errno_code) {
  BEN_TRACE_FN("error__kind_from_errno", "/home/ben/src/benos/benlang/stdlib/error.ben", 72);
  BEN_TRACE_LINE(73);
  if ((errno_code == static_cast<int64_t>(2LL))) {
    return IoErrorKind::NotFound;
  }
  BEN_TRACE_LINE(75);
  if (((errno_code == static_cast<int64_t>(13LL)) || (errno_code == static_cast<int64_t>(1LL)))) {
    return IoErrorKind::PermissionDenied;
  }
  BEN_TRACE_LINE(77);
  if ((errno_code == static_cast<int64_t>(17LL))) {
    return IoErrorKind::AlreadyExists;
  }
  BEN_TRACE_LINE(79);
  if ((errno_code == static_cast<int64_t>(21LL))) {
    return IoErrorKind::IsDirectory;
  }
  BEN_TRACE_LINE(81);
  if ((errno_code == static_cast<int64_t>(20LL))) {
    return IoErrorKind::NotDirectory;
  }
  BEN_TRACE_LINE(83);
  if ((errno_code == static_cast<int64_t>(22LL))) {
    return IoErrorKind::InvalidInput;
  }
  BEN_TRACE_LINE(85);
  if ((errno_code == static_cast<int64_t>(4LL))) {
    return IoErrorKind::Interrupted;
  }
  BEN_TRACE_LINE(87);
  if ((errno_code == static_cast<int64_t>(110LL))) {
    return IoErrorKind::TimedOut;
  }
  BEN_TRACE_LINE(89);
  if ((errno_code == static_cast<int64_t>(32LL))) {
    return IoErrorKind::BrokenPipe;
  }
  BEN_TRACE_LINE(91);
  return IoErrorKind::Other;
}

ben::String error__errno_name(int64_t errno_code) {
  BEN_TRACE_FN("error__errno_name", "/home/ben/src/benos/benlang/stdlib/error.ben", 94);
  BEN_TRACE_LINE(95);
  if ((errno_code == static_cast<int64_t>(2LL))) {
    return ben::String("ENOENT (not found)");
  }
  BEN_TRACE_LINE(97);
  if ((errno_code == static_cast<int64_t>(13LL))) {
    return ben::String("EACCES (permission denied)");
  }
  BEN_TRACE_LINE(99);
  if ((errno_code == static_cast<int64_t>(1LL))) {
    return ben::String("EPERM (operation not permitted)");
  }
  BEN_TRACE_LINE(101);
  if ((errno_code == static_cast<int64_t>(17LL))) {
    return ben::String("EEXIST (already exists)");
  }
  BEN_TRACE_LINE(103);
  if ((errno_code == static_cast<int64_t>(21LL))) {
    return ben::String("EISDIR (is a directory)");
  }
  BEN_TRACE_LINE(105);
  if ((errno_code == static_cast<int64_t>(20LL))) {
    return ben::String("ENOTDIR (not a directory)");
  }
  BEN_TRACE_LINE(107);
  if ((errno_code == static_cast<int64_t>(22LL))) {
    return ben::String("EINVAL (invalid argument)");
  }
  BEN_TRACE_LINE(109);
  if ((errno_code == static_cast<int64_t>(4LL))) {
    return ben::String("EINTR (interrupted)");
  }
  BEN_TRACE_LINE(111);
  if ((errno_code == static_cast<int64_t>(110LL))) {
    return ben::String("ETIMEDOUT (timed out)");
  }
  BEN_TRACE_LINE(113);
  if ((errno_code == static_cast<int64_t>(32LL))) {
    return ben::String("EPIPE (broken pipe)");
  }
  BEN_TRACE_LINE(115);
  return (ben::String("errno ") + ben::to_str(errno_code));
}

IoError error__io_from_errno(int64_t errno_code, const ben::String& op, const ben::String& path) {
  BEN_TRACE_FN("error__io_from_errno", "/home/ben/src/benos/benlang/stdlib/error.ben", 118);
  BEN_TRACE_LINE(119);
  auto ename = error__errno_name(errno_code);
  BEN_TRACE_LINE(120);
  return IoError{error__kind_from_errno(errno_code), errno_code, path, (ben::to_str(op) + ben::String(" failed for '") + ben::to_str(path) + ben::String("': ") + ben::to_str(ename))};
}

IoError error__io_last(const ben::String& op, const ben::String& path) {
  BEN_TRACE_FN("error__io_last", "/home/ben/src/benos/benlang/stdlib/error.ben", 127);
  BEN_TRACE_LINE(128);
  return error__io_from_errno(error__last_errno(), op, path);
}

ProcessError error__process_error(const ben::String& cmd, int64_t exit_code, const ben::String& stderr_msg) {
  BEN_TRACE_FN("error__process_error", "/home/ben/src/benos/benlang/stdlib/error.ben", 131);
  BEN_TRACE_LINE(132);
  return ProcessError{cmd, exit_code, stderr_msg};
}

ParseError error__parse_error(int64_t line, int64_t col, const ben::String& msg) {
  BEN_TRACE_FN("error__parse_error", "/home/ben/src/benos/benlang/stdlib/error.ben", 138);
  BEN_TRACE_LINE(139);
  return ParseError{line, col, msg};
}

AppError error__app_from_io(const IoError& e) {
  BEN_TRACE_FN("error__app_from_io", "/home/ben/src/benos/benlang/stdlib/error.ben", 145);
  BEN_TRACE_LINE(146);
  return AppError{ben::String("io"), e.errno_code, e.path, e.msg};
}

AppError error__app_from_process(const ProcessError& e) {
  BEN_TRACE_FN("error__app_from_process", "/home/ben/src/benos/benlang/stdlib/error.ben", 153);
  BEN_TRACE_LINE(154);
  return AppError{ben::String("process"), e.exit_code, e.cmd, e.stderr_msg};
}

AppError error__app_from_parse(const ParseError& e) {
  BEN_TRACE_FN("error__app_from_parse", "/home/ben/src/benos/benlang/stdlib/error.ben", 161);
  BEN_TRACE_LINE(162);
  return AppError{ben::String("parse"), e.line, ben::String(""), (ben::String("line ") + ben::to_str(e.line) + ben::String(":") + ben::to_str(e.col) + ben::String(": ") + ben::to_str(e.msg))};
}

AppError error__app_from_str(const ben::String& msg) {
  BEN_TRACE_FN("error__app_from_str", "/home/ben/src/benos/benlang/stdlib/error.ben", 169);
  BEN_TRACE_LINE(170);
  return AppError{ben::String("error"), static_cast<int64_t>(1LL), ben::String(""), msg};
}

AnyError error__anyhow(const ben::String& msg) {
  BEN_TRACE_FN("error__anyhow", "/home/ben/src/benos/benlang/stdlib/error.ben", 201);
  BEN_TRACE_LINE(202);
  ben::Array<ben::String> cs;
  BEN_TRACE_LINE(203);
  return AnyError{msg, ben::move(cs), ben::String("anyhow"), static_cast<int64_t>(1LL), __ben_capture_backtrace()};
}

ben::Result<ben::Unit, AnyError> error__bail(const ben::String& msg) {
  BEN_TRACE_FN("error__bail", "/home/ben/src/benos/benlang/stdlib/error.ben", 211);
  BEN_TRACE_LINE(212);
  BEN_TRACE_LINE(212);
  return __ben_try_err(error__anyhow(msg));
}

ben::Result<ben::Unit, AnyError> error__ensure(bool cond, const ben::String& msg) {
  BEN_TRACE_FN("error__ensure", "/home/ben/src/benos/benlang/stdlib/error.ben", 215);
  BEN_TRACE_LINE(216);
  if ((!cond)) {
    return __ben_try_err(error__anyhow(msg));
  }
  BEN_TRACE_LINE(218);
  return ben::Unit{};
}

