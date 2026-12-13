#include "ben_common.hpp"

bool Lib__is_loaded(const Lib& self) {
  BEN_TRACE_FN("Lib__is_loaded", "/home/ben/src/benos/benlang/stdlib/ffi.ben", 13);
  BEN_TRACE_LINE(14);
  return (self.handle != static_cast<int64_t>(0LL));
}

int64_t Lib__sym(const Lib& self, const ben::String& name) {
  BEN_TRACE_FN("Lib__sym", "/home/ben/src/benos/benlang/stdlib/ffi.ben", 16);
  BEN_TRACE_LINE(17);
  return ben::ffi_dlsym(self.handle, name);
}

void Lib__close(const Lib& self) {
  BEN_TRACE_FN("Lib__close", "/home/ben/src/benos/benlang/stdlib/ffi.ben", 20);
  BEN_TRACE_LINE(21);
  {
    ben::ffi_dlclose(self.handle);
  }
}

