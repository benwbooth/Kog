#include "ben_common.hpp"

int64_t math__abs_i64(int64_t x) {
  BEN_TRACE_FN("math__abs_i64", "/home/ben/src/benos/benlang/stdlib/math.ben", 4);
  BEN_TRACE_LINE(5);
  return [&]() -> int64_t { if ((x < static_cast<int64_t>(0LL))) { return (-x);
} else { return x;
} }();
}

int64_t math__clamp_i64(int64_t x, int64_t lo, int64_t hi) {
  BEN_TRACE_FN("math__clamp_i64", "/home/ben/src/benos/benlang/stdlib/math.ben", 11);
  BEN_TRACE_LINE(12);
  return [&]() -> int64_t { if ((x < lo)) { return lo;
} else { return [&]() { if ((x > hi)) { return hi;
} else { return x;
} }();
} }();
}

int64_t math__gcd(int64_t a, int64_t b) {
  BEN_TRACE_FN("math__gcd", "/home/ben/src/benos/benlang/stdlib/math.ben", 20);
  BEN_TRACE_LINE(21);
  return [&]() -> int64_t { if ((b == static_cast<int64_t>(0LL))) { return math__abs_i64(a);
} else { return math__gcd(b, (a % b));
} }();
}

double math__exp(double x) {
  BEN_TRACE_FN("math__exp", "/home/ben/src/benos/benlang/stdlib/math.ben", 27);
  BEN_TRACE_LINE(27);
  return ben::math_exp(x);
}

double math__ln(double x) {
  BEN_TRACE_FN("math__ln", "/home/ben/src/benos/benlang/stdlib/math.ben", 28);
  BEN_TRACE_LINE(28);
  return ben::math_log(x);
}

double math__pow(double a, double b) {
  BEN_TRACE_FN("math__pow", "/home/ben/src/benos/benlang/stdlib/math.ben", 29);
  BEN_TRACE_LINE(29);
  return ben::math_pow(a, b);
}

double math__sqrt_f64(double x) {
  BEN_TRACE_FN("math__sqrt_f64", "/home/ben/src/benos/benlang/stdlib/math.ben", 30);
  BEN_TRACE_LINE(30);
  return ben::math_sqrt(x);
}

double math__sin(double x) {
  BEN_TRACE_FN("math__sin", "/home/ben/src/benos/benlang/stdlib/math.ben", 31);
  BEN_TRACE_LINE(31);
  return ben::math_sin(x);
}

double math__cos(double x) {
  BEN_TRACE_FN("math__cos", "/home/ben/src/benos/benlang/stdlib/math.ben", 32);
  BEN_TRACE_LINE(32);
  return ben::math_cos(x);
}

double math__fabs(double x) {
  BEN_TRACE_FN("math__fabs", "/home/ben/src/benos/benlang/stdlib/math.ben", 33);
  BEN_TRACE_LINE(33);
  return ben::math_fabs(x);
}

double math__max_f64(double a, double b) {
  BEN_TRACE_FN("math__max_f64", "/home/ben/src/benos/benlang/stdlib/math.ben", 35);
  BEN_TRACE_LINE(36);
  return [&]() -> double { if ((a > b)) { return a;
} else { return b;
} }();
}

double math__min_f64(double a, double b) {
  BEN_TRACE_FN("math__min_f64", "/home/ben/src/benos/benlang/stdlib/math.ben", 41);
  BEN_TRACE_LINE(42);
  return [&]() -> double { if ((a < b)) { return a;
} else { return b;
} }();
}

ben::Generator<int64_t> math__fib_below(int64_t limit) {
  BEN_TRACE_FN("math__fib_below", "/home/ben/src/benos/benlang/stdlib/math.ben", 48);
  BEN_TRACE_LINE(49);
  int64_t a = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(50);
  int64_t b = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(51);
  while ((a < limit)) {
    co_yield a;
    auto next = (a + b);
    a = ben::move(b);
    b = next;
  }
}

void math__test_gcd_basic() {
  BEN_TRACE_FN("math__test_gcd_basic", "/home/ben/src/benos/benlang/stdlib/math.ben", 58);
  BEN_TRACE_LINE(59);
  ben::assert_eq(math__gcd(static_cast<int64_t>(48LL), static_cast<int64_t>(18LL)), static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(60);
  ben::assert_eq(math__gcd(static_cast<int64_t>(100LL), static_cast<int64_t>(25LL)), static_cast<int64_t>(25LL));
}

bool math__prop_abs_non_negative(int64_t x) {
  BEN_TRACE_FN("math__prop_abs_non_negative", "/home/ben/src/benos/benlang/stdlib/math.ben", 63);
  BEN_TRACE_LINE(64);
  return (math__abs_i64(x) >= static_cast<int64_t>(0LL));
}

bool math__prop_clamp_in_bounds(int64_t x) {
  BEN_TRACE_FN("math__prop_clamp_in_bounds", "/home/ben/src/benos/benlang/stdlib/math.ben", 67);
  BEN_TRACE_LINE(68);
  auto c = math__clamp_i64(x, static_cast<int64_t>(0LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(69);
  return ((c >= static_cast<int64_t>(0LL)) && (c <= static_cast<int64_t>(100LL)));
}

