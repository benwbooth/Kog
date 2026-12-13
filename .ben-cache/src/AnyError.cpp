#include "ben_common.hpp"

AnyError AnyError__with_context(const AnyError& self, const ben::String& ctx) {
  BEN_TRACE_FN("AnyError__with_context", "/home/ben/src/benos/benlang/stdlib/error.ben", 222);
  BEN_TRACE_LINE(223);
  ben::Array<ben::String> next_causes;
  BEN_TRACE_LINE(224);
  next_causes.push_back(self.msg);
  BEN_TRACE_LINE(225);
  { auto __ben_iter = self.causes;
  for (const auto& c : __ben_iter) {
    next_causes.push_back(c);
  } }
  BEN_TRACE_LINE(227);
  return AnyError{ctx, ben::move(next_causes), self.cause_type, self.code, self.backtrace};
}

ben::String AnyError__root_cause(const AnyError& self) {
  BEN_TRACE_FN("AnyError__root_cause", "/home/ben/src/benos/benlang/stdlib/error.ben", 235);
  BEN_TRACE_LINE(236);
  if (self.causes.empty()) {
    return self.msg;
  }
  BEN_TRACE_LINE(238);
  return self.causes[(__ben_field_or_len(self.causes) - static_cast<int64_t>(1LL))];
}

ben::Array<ben::String> AnyError__chain(const AnyError& self) {
  BEN_TRACE_FN("AnyError__chain", "/home/ben/src/benos/benlang/stdlib/error.ben", 241);
  BEN_TRACE_LINE(242);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(243);
  out.push_back(self.msg);
  BEN_TRACE_LINE(244);
  { auto __ben_iter = self.causes;
  for (const auto& c : __ben_iter) {
    out.push_back(c);
  } }
  BEN_TRACE_LINE(246);
  return out;
}

ben::String AnyError__display(const AnyError& self) {
  BEN_TRACE_FN("AnyError__display", "/home/ben/src/benos/benlang/stdlib/error.ben", 249);
  BEN_TRACE_LINE(250);
  auto out = self.msg;
  BEN_TRACE_LINE(251);
  if ((!self.causes.empty())) {
    out += ben::String("\n\nCaused by:");
    int64_t i = static_cast<int64_t>(0LL);
    while ((i < __ben_field_or_len(self.causes))) {
      out += (ben::String("\n    ") + ben::to_str(i) + ben::String(": ") + ben::to_str(self.causes[i]));
      i += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(257);
  if ((!self.backtrace.empty())) {
    out += (ben::String("\n\nStack backtrace:\n") + ben::to_str(self.backtrace));
  }
  BEN_TRACE_LINE(259);
  return out;
}

ben::String AnyError__message(const AnyError& self) {
  BEN_TRACE_FN("AnyError__message", "/home/ben/src/benos/benlang/stdlib/error.ben", 262);
  BEN_TRACE_LINE(263);
  return self.msg;
}

int64_t AnyError__code(const AnyError& self) {
  BEN_TRACE_FN("AnyError__code", "/home/ben/src/benos/benlang/stdlib/error.ben", 264);
  BEN_TRACE_LINE(265);
  return self.code;
}

