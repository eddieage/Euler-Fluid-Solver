#include <stdexcept>
#include <string>
#include <vector>

#include "check.hpp"
#include "flow_case.hpp"

static bool rejected(const std::vector<std::string>& args) {
  try {
    euler::parse_flow_case(args);
  } catch (const std::invalid_argument&) {
    return true;
  }
  return false;
}

int main() {
  const euler::FlowCase c = euler::parse_flow_case({"--profile", "a.dat", "--mach", "0.8", "--alpha", "-1.25"});
  CHECK(c.profile == "a.dat");
  CHECK_NEAR(c.mach, 0.8, 1e-15);
  CHECK_NEAR(c.alpha_deg, -1.25, 1e-15);

  CHECK(rejected({"--mach"}));
  CHECK(rejected({"--mach", "fast"}));
  CHECK(rejected({"--mach", "0"}));
  CHECK(rejected({"--speed", "3"}));
  return check::summary();
}
