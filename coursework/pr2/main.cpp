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

std::istringstream CreateStream(const std::string& text) {
  return std::istringstream(text);
}

void ReadObjectType(std::istringstream& stream) {
  std::string type;
  stream >> type;
  if (type != "Battery") throw std::invalid_argument("Expected Battery");
}

void ReadIdentity(std::istringstream& stream, Battery& battery) {
  stream >> std::quoted(battery.item_id);
}

void ReadEnergy(std::istringstream& stream, Battery& battery) {
  stream >> battery.energy_amount;
}

void ReadPickupType(std::istringstream& stream, Battery& battery) {
  stream >> std::quoted(battery.pickup_type);
}

void ReadFloor(std::istringstream& stream, Battery& battery) {
  stream >> battery.floor;
}

Battery CreateBattery(const std::string& description) {
  auto input = CreateStream(description);
  Battery result;
  ReadObjectType(input);
  ReadIdentity(input, result);
  ReadEnergy(input, result);
  ReadPickupType(input, result);
  ReadFloor(input, result);
  return result;
}

void PrintBattery(const Battery& battery) {
  std::cout << "Battery(id=" << std::quoted(battery.item_id)
            << ", energy=" << battery.energy_amount
            << ", pickup_type=" << std::quoted(battery.pickup_type)
            << ", floor=" << battery.floor << ")\n";
}

void ProcessLine(const std::string& line) {
  if (line.empty()) return;
  PrintBattery(CreateBattery(line));
}

}  // namespace steelheart::coursework

int main() {
  std::string line;
  while (std::getline(std::cin, line)) {
    steelheart::coursework::ProcessLine(line);
  }
}
