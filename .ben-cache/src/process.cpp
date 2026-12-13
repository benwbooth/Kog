#include "ben_common.hpp"

ben::Result<ben::String, ProcessError> process__run_cmd(const ben::String& cmd, const ben::Array<ben::String>& args) {
  BEN_TRACE_FN("process__run_cmd", "/home/ben/src/benos/benlang/stdlib/process.ben", 7);
  BEN_TRACE_LINE(8);
  auto __try_out = ben::proc_exec(cmd, args);
  if (!__try_out) return __ben_try_err(__try_out.error());
  auto out = ben::move(*__try_out);
  BEN_TRACE_LINE(9);
  return out;
}

ben::Result<ben::String, ProcessError> process__run_sh(const ben::String& script) {
  BEN_TRACE_FN("process__run_sh", "/home/ben/src/benos/benlang/stdlib/process.ben", 12);
  BEN_TRACE_LINE(13);
  auto __try_out = ben::proc_exec(ben::String("/bin/sh"), ben::make_arr_or_tup(ben::String("-e"), ben::String("-c"), script));
  if (!__try_out) return __ben_try_err(__try_out.error());
  auto out = ben::move(*__try_out);
  BEN_TRACE_LINE(14);
  return out;
}

ben::String process__which(const ben::String& name) {
  BEN_TRACE_FN("process__which", "/home/ben/src/benos/benlang/stdlib/process.ben", 17);
  BEN_TRACE_LINE(18);
  return ben::or_else(ben::proc_exec(ben::String("which"), [&]() { auto _v0 = name; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()), ben::String("")).trim();
}

ben::String process__os_name() {
  BEN_TRACE_FN("process__os_name", "/home/ben/src/benos/benlang/stdlib/process.ben", 20);
  BEN_TRACE_LINE(20);
  return ben::platform_os();
}

ben::String process__cpu_arch() {
  BEN_TRACE_FN("process__cpu_arch", "/home/ben/src/benos/benlang/stdlib/process.ben", 21);
  BEN_TRACE_LINE(21);
  return ben::platform_arch();
}

ben::Result<ben::Unit, IoError> process__mkdir_p(const ben::String& p) {
  BEN_TRACE_FN("process__mkdir_p", "/home/ben/src/benos/benlang/stdlib/process.ben", 23);
  BEN_TRACE_LINE(23);
  return fs__mkdir_p(p);
}

ben::Result<ben::Unit, IoError> process__copy_file(const ben::String& src, const ben::String& dst) {
  BEN_TRACE_FN("process__copy_file", "/home/ben/src/benos/benlang/stdlib/process.ben", 24);
  BEN_TRACE_LINE(24);
  return fs__copy_file(src, dst);
}

