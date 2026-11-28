#include "battery.h"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

using steelheart::coursework::BatteryParser;
using steelheart::coursework::ParseError;

int main() {
  const BatteryParser parser;
  struct ValidCase {
    std::string text;
    std::string expected_id;
    double expected_energy;
    std::string expected_type;
    int expected_floor;
  };
  const std::vector<ValidCase> valid = {
      {"Battery \"b1\" 10 \"floor_core\" 1", "b1", 10, "floor_core", 1},
      {"  Battery   \"battery 02\" 0.5 \"box_core\" 10  ",
       "battery 02", 0.5, "box_core", 10},
      {"Battery\t\"item_008\"\t30\t\"floor_core\"\t5",
       "item_008", 30, "floor_core", 5},
      {"Battery \"x\" 1.125 \"box_core\" 3", "x", 1.125, "box_core", 3},
  };
  const std::vector<std::string> invalid = {
      "Gun \"b1\" 10 \"floor_core\" 1",            // unknown type
      "Battery \"\" 10 \"floor_core\" 1",              // empty ID
      "Battery id 10 \"floor_core\" 1",                 // missing quotes
      "Battery \"b1\" abc \"floor_core\" 1",          // invalid decimal
      "Battery \"b1\" 0 \"floor_core\" 1",            // nonpositive energy
      "Battery \"b1\" -5 \"floor_core\" 1",           // negative energy
      "Battery \"b1\" 31 \"floor_core\" 1",           // > maximum
      "Battery \"b1\" 5 \"wrong\" 1",                 // unknown type
      "Battery \"b1\" 5 \"floor_core\" 0",            // floor zero
      "Battery \"b1\" 5 \"floor_core\" 11",           // > ten floors
      "Battery \"b1\" 5 \"floor_core\" x",            // invalid floor
      "Battery \"b1\" 5 \"floor_core\" 1 extra",      // extra value
      "Battery \"b1\" 5 \"floor_core\"",              // missing floor
      "Battery \"b1 5 \"floor_core\" 1",              // unclosed ID (syntactic)
  };
  // Дополнительный граничный тест, выявленный при анализе № 5.
  const std::string oversized_id = "Battery \"" + std::string(65, 'x') + "\" 1 \"floor_core\" 1";
  int passed = 0;
  for (const auto& test : valid) {
    try {
      auto battery = parser.Parse(test.text);
      if (battery.item_id() != test.expected_id ||
          battery.energy_amount() != test.expected_energy ||
          battery.pickup_type() != test.expected_type ||
          battery.floor() != test.expected_floor) {
        std::cerr << "FAIL values: " << test.text << '\n';
        return EXIT_FAILURE;
      }
      ++passed;
    } catch (const ParseError&) {
      std::cerr << "FAIL valid: " << test.text << '\n';
      return EXIT_FAILURE;
    }
  }
  for (const auto& text : invalid) {
    try { (void)parser.Parse(text); std::cerr << "FAIL invalid: " << text << '\n'; return EXIT_FAILURE; }
    catch (const ParseError&) { ++passed; }
  }
  try { (void)parser.Parse(oversized_id); std::cerr << "FAIL oversized ID\n"; return EXIT_FAILURE; }
  catch (const ParseError&) { ++passed; }
  std::cout << "PASSED " << passed << " / " << valid.size() + invalid.size() + 1 << " tests\n";
  return EXIT_SUCCESS;
}
