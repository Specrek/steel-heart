#include "battery.h"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

namespace steelheart::coursework {
namespace {
class TokenReader {
 public:
  explicit TokenReader(const std::string& line) : input_(line) {}
  std::string Word(const char* field) {
    std::string value;
    if (!(input_ >> value)) throw ParseError(std::string("Missing ") + field);
    return value;
  }
  std::string Quoted(const char* field) {
    input_ >> std::ws;
    if (input_.peek() != '"') throw ParseError(std::string("Quotes required for ") + field);
    std::string value;
    if (!(input_ >> std::quoted(value))) throw ParseError(std::string("Invalid ") + field);
    return value;
  }
  double Decimal(const char* field) {
    double value = 0;
    if (!(input_ >> value)) throw ParseError(std::string("Invalid ") + field);
    return value;
  }
  int Integer(const char* field) {
    int value = 0;
    if (!(input_ >> value)) throw ParseError(std::string("Invalid ") + field);
    return value;
  }
  void ExpectEnd() {
    input_ >> std::ws;
    if (input_.peek() != std::char_traits<char>::eof()) throw ParseError("Unexpected extra values");
  }

 private:
  std::istringstream input_;
};
}  // namespace

Battery::Battery(std::string id, double energy, std::string type, int floor)
    : item_id_(std::move(id)), energy_amount_(energy),
      pickup_type_(std::move(type)), floor_(floor) {}
const std::string& Battery::item_id() const noexcept { return item_id_; }
double Battery::energy_amount() const noexcept { return energy_amount_; }
const std::string& Battery::pickup_type() const noexcept { return pickup_type_; }
int Battery::floor() const noexcept { return floor_; }

void BatteryValidator::Validate(const Battery& battery) {
  if (battery.item_id().empty()) throw ParseError("Empty item_id");
  if (battery.item_id().size() > 64) throw ParseError("item_id is too long (max 64)");
  if (!std::isfinite(battery.energy_amount()) || battery.energy_amount() <= 0 ||
      battery.energy_amount() > 30) throw ParseError("energy_amount must be > 0 and <= 30");
  if (battery.pickup_type() != "floor_core" && battery.pickup_type() != "box_core")
    throw ParseError("Unknown pickup_type");
  if (battery.floor() < 1 || battery.floor() > 10)
    throw ParseError("floor must be between 1 and 10");
}

Battery BatteryParser::Parse(const std::string& line) const {
  TokenReader reader(line);
  if (reader.Word("object type") != "Battery") throw ParseError("Object type must be Battery");
  std::string id = reader.Quoted("item_id");
  double energy = reader.Decimal("energy_amount");
  std::string type = reader.Quoted("pickup_type");
  int floor = reader.Integer("floor");
  reader.ExpectEnd();
  Battery battery(std::move(id), energy, std::move(type), floor);
  BatteryValidator::Validate(battery);
  return battery;
}

std::string FormatBattery(const Battery& battery) {
  std::ostringstream output;
  output << "Battery(id=" << std::quoted(battery.item_id())
         << ", energy=" << battery.energy_amount()
         << ", pickup_type=" << std::quoted(battery.pickup_type())
         << ", floor=" << battery.floor() << ")";
  return output.str();
}

}  // namespace steelheart::coursework
