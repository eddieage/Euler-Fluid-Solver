#include <cstdio>
#include <exception>
#include <string>
#include <vector>

#include "flow_case.hpp"

int main(int argc, char** argv) {
  try {
    const std::vector<std::string> args(argv + 1, argv + argc);
    const euler::FlowCase c = euler::parse_flow_case(args);
    std::printf("Profile: %s\nMach:    %g\nAlpha:   %g deg\n",
                c.profile.empty() ? "(none)" : c.profile.c_str(), c.mach, c.alpha_deg);
    std::printf("The solver is not written yet.\n");
    return 0;
  } catch (const std::exception& e) {
    std::fprintf(stderr, "Error: %s\n", e.what());
    return 1;
  }
}
