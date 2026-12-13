#include "ben_common.hpp"

bool WlClient__connect_default(const WlClient& self) {
  BEN_TRACE_FN("WlClient__connect_default", "/home/ben/src/benos/benlang/stdlib/wayland.ben", 958);
  BEN_TRACE_LINE(959);
  return wayland__connect_default(self.p);
}

