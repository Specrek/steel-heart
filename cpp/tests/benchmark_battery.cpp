#include "battery_definition.h"
#include <chrono>
#include <cstdlib>
#include <iostream>

int main() {
  constexpr int count = 300000;
  const std::string line = R"(Battery "battery 1" 10 "floor_core")";
  double total = 0;
  const auto start = std::chrono::steady_clock::now();
  for (int i = 0; i < count; ++i) {
    auto result = steelheart::BatteryParser::Parse(line);
    if (!result.value) return EXIT_FAILURE;
    total += result.value->energy_amount;
  }
  const double ms = std::chrono::duration<double, std::milli>(
      std::chrono::steady_clock::now() - start).count();
  std::cout << "count=" << count << " time_ms=" << ms
            << " us_per_parse=" << ms * 1000 / count << " checksum=" << total << '\n';
}
