#include "battery_definition.h"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using steelheart::BatteryParser;
using steelheart::BatteryValidator;

struct ValidCase {
  std::string text, id;
  double energy;
  std::string pickup;
};

int main() {
  const std::vector<ValidCase> valid = {
      {R"(Battery "battery 1" 10 "floor_core")", "battery 1", 10, "floor_core"},
      {R"(  Battery   "box core"  9.5 "box_core"  )", "box core", 9.5, "box_core"},
      {"Battery\t\"b\"\t0.25\t\"floor_core\"", "b", 0.25, "floor_core"},
      {R"(Battery "" 100 "box_core")", "", 100, "box_core"},
      {R"(Battery "a\"b" 1.25 "floor_core")", "a\"b", 1.25, "floor_core"},
      {R"(Battery "b" 1e1 "floor_core")", "b", 10, "floor_core"},
  };
  const std::vector<std::string> invalid = {
      "", R"(Gun "b" 1 "floor_core")", R"(Battery b 1 "floor_core")",
      R"(Battery "b 1 floor_core)", R"(Battery "b" abc "floor_core")",
      R"(Battery "b" 0 "floor_core")", R"(Battery "b" -5 "floor_core")",
      R"(Battery "b" 1e999 "floor_core")", R"(Battery "b" 1 wrong)",
      R"(Battery "b" 1 "wrong")", R"(Battery "b" 1)",
      R"(Battery "b" 1 "floor_core" extra)",
      R"(Battery "b" 1 "floor_core)",
      R"(Battery "b"10 "floor_core")",
      R"(Battery "b" 10"floor_core")",
      std::string("Battery \"b") + '\0' + "suffix\" 10 \"floor_core\"",
  };
  int passed = 0;
  for (const auto &test : valid) {
    const auto result = BatteryParser::Parse(test.text);
    if (!result.value || !result.error.empty() ||
        result.value->item_id != test.id || result.value->energy_amount != test.energy ||
        result.value->pickup_type != test.pickup) {
      std::cerr << "FAIL valid: " << test.text << '\n'; return EXIT_FAILURE;
    }
    ++passed;
  }
  for (const auto &test : invalid) {
    const auto result = BatteryParser::Parse(test);
    if (result.value || result.error.empty()) {
      std::cerr << "FAIL invalid: " << test << '\n'; return EXIT_FAILURE;
    }
    ++passed;
  }
  for (const double energy : {INFINITY, -INFINITY, NAN}) {
    if (BatteryValidator::Validate({"b", energy, "floor_core"}).empty()) {
      std::cerr << "FAIL nonfinite energy\n"; return EXIT_FAILURE;
    }
    ++passed;
  }
  std::cout << "PASSED " << passed << " / " << valid.size() + invalid.size() + 3
            << " tests\n";
  return EXIT_SUCCESS;
}
