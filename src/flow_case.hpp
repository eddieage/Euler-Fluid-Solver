#pragma once
#include <string>
#include <vector>

namespace euler {

// What the user asks the program to simulate.
struct FlowCase {
  std::string profile;     // path of the profile file
  double mach = 0.5;       // free-stream Mach number
  double alpha_deg = 0.0;  // angle of attack, in degrees
};

// Reads --profile, --mach and --alpha. Throws std::invalid_argument if something is wrong.
FlowCase parse_flow_case(const std::vector<std::string>& args);

}  // namespace euler
