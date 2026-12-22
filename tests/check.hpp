// Tiny test helper. A test program ends with: return check::summary();
#pragma once
#include <cmath>
#include <cstdio>

namespace check {

inline int failures = 0;

inline void that(bool ok, const char* what, const char* file, int line) {
  if (ok) {
    std::printf("[ OK ] %s\n", what);
  } else {
    ++failures;
    std::printf("[FAIL] %s (%s:%d)\n", what, file, line);
  }
}

inline void near(double got, double expected, double tol, const char* what, const char* file, int line) {
  const bool ok = std::fabs(got - expected) <= tol;  // false for NaN too
  that(ok, what, file, line);
  if (!ok) std::printf("       got %.12g, expected %.12g (tolerance %.1e)\n", got, expected, tol);
}

inline int summary() {
  std::printf("%d failure(s)\n", failures);
  return failures == 0 ? 0 : 1;
}

}  // namespace check

#define CHECK(cond) ::check::that((cond), #cond, __FILE__, __LINE__)
#define CHECK_NEAR(got, expected, tol) ::check::near((got), (expected), (tol), #got, __FILE__, __LINE__)
