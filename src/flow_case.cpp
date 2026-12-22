#include "flow_case.hpp"

#include <cmath>
#include <stdexcept>

namespace euler {

static double to_number(const std::string& option, const std::string& text) {
  std::size_t used = 0;
  double value = 0.0;
  try {
    value = std::stod(text, &used);
  } catch (const std::exception&) {
    used = 0;
  }
  if (used == 0 || used != text.size() || !std::isfinite(value))
    throw std::invalid_argument(option + ": '" + text + "' is not a number");
  return value;
}

FlowCase parse_flow_case(const std::vector<std::string>& args) {
  FlowCase c;
  for (std::size_t i = 0; i < args.size(); i += 2) {
    const std::string& option = args[i];
    if (option != "--profile" && option != "--mach" && option != "--alpha")
      throw std::invalid_argument("unknown option: " + option);
    if (i + 1 >= args.size()) throw std::invalid_argument(option + " needs a value");

    const std::string& value = args[i + 1];
    if (option == "--profile") c.profile = value;
    if (option == "--mach") c.mach = to_number(option, value);
    if (option == "--alpha") c.alpha_deg = to_number(option, value);
  }
  if (c.mach <= 0.0) throw std::invalid_argument("--mach must be positive");
  return c;
}

}  // namespace euler
