#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace steelheart::coursework {

class Battery {
 public:
  std::string item_id;
  double energy_amount = 10.0;
  std::string pickup_type = "floor_core";
  int floor = 1;
};

Battery CreateBattery(const std::string& description) {
  std::istringstream input(description);
  std::string type;
  Battery result;
  input >> type >> std::quoted(result.item_id) >> result.energy_amount
        >> std::quoted(result.pickup_type) >> result.floor;
  if (type != "Battery") throw std::invalid_argument("Expected Battery");
  // В работе № 1 разбираем корректные строки; проверка ошибок добавляется в № 3.
  return result;
}

void PrintBattery(const Battery& battery) {
  std::cout << "Battery(id=" << std::quoted(battery.item_id)
            << ", energy=" << battery.energy_amount
            << ", pickup_type=" << std::quoted(battery.pickup_type)
            << ", floor=" << battery.floor << ")\n";
}

}  // namespace steelheart::coursework

int main() {
  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) continue;
    steelheart::coursework::PrintBattery(
        steelheart::coursework::CreateBattery(line));
  }
}
