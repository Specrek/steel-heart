#include "battery.h"
#include <iostream>
#include <string>

int main() {
  steelheart::coursework::BatteryParser parser;
  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) continue;
    try {
      std::cout << steelheart::coursework::FormatBattery(parser.Parse(line)) << '\n';
    } catch (const steelheart::coursework::ParseError& error) {
      std::cerr << "ERROR: " << error.what() << '\n';
    }
  }
}
