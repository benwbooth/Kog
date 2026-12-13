#include "ben_common.hpp"

ben::Option<ben::String> env__get_env(const ben::String& key) {
  BEN_TRACE_FN("env__get_env", "/home/ben/src/benos/benlang/stdlib/env.ben", 7);
  BEN_TRACE_LINE(7);
  return ben::env_get(key);
}

ben::String env__get_env_or(const ben::String& key, const ben::String& fallback) {
  BEN_TRACE_FN("env__get_env_or", "/home/ben/src/benos/benlang/stdlib/env.ben", 10);
  BEN_TRACE_LINE(11);
  return ben::or_else(ben::env_get(key), fallback);
}

bool env__has_env(const ben::String& key) {
  BEN_TRACE_FN("env__has_env", "/home/ben/src/benos/benlang/stdlib/env.ben", 14);
  BEN_TRACE_LINE(15);
  auto val = env__get_env_or(key, ben::String(""));
  BEN_TRACE_LINE(16);
  return (!val.empty());
}

void env__set_env(const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("env__set_env", "/home/ben/src/benos/benlang/stdlib/env.ben", 19);
  BEN_TRACE_LINE(20);
  {
    auto h = ben::ffi_dlopen(ben::String(""));
    auto fn_setenv = ben::ffi_dlsym(h, ben::String("setenv"));
    (void)(ben::ffi_call3(fn_setenv, ben::ffi_cstr(key), ben::ffi_cstr(val), static_cast<int64_t>(1LL)));
  }
}

void env__prepend_path(const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("env__prepend_path", "/home/ben/src/benos/benlang/stdlib/env.ben", 26);
  BEN_TRACE_LINE(27);
  auto prev = env__get_env_or(key, ben::String(""));
  BEN_TRACE_LINE(28);
  if (prev.empty()) {
    env__set_env(key, val);
  } else {
    env__set_env(key, (ben::to_str(val) + ben::String(":") + ben::to_str(prev)));
  }
}

void env__prepend_env(const ben::String& key, const ben::String& val) {
  BEN_TRACE_FN("env__prepend_env", "/home/ben/src/benos/benlang/stdlib/env.ben", 34);
  BEN_TRACE_LINE(35);
  env__prepend_path(key, val);
}

ben::Result<ben::String, IoError> env__current_dir() {
  BEN_TRACE_FN("env__current_dir", "/home/ben/src/benos/benlang/stdlib/env.ben", 38);
  BEN_TRACE_LINE(39);
  auto __try_d = ben::env_cwd();
  if (!__try_d) return __ben_try_err(__try_d.error());
  auto d = ben::move(*__try_d);
  BEN_TRACE_LINE(40);
  return d;
}

