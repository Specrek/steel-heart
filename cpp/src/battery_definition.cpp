#include "battery_definition.h"

#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <utility>

namespace steelheart {
namespace {

/// Считывает токены с помощью потока; синтаксис отделён от игровых правил.
class TokenReader {
 public:
  /// @param text Входная строка; десятичная точка не зависит от локали ОС.
  explicit TokenReader(const std::string &text) : input_(text) {
    input_.imbue(std::locale::classic());
  }
  /// @param value Выходное слово.
  bool Word(std::string &value) { return static_cast<bool>(input_ >> value); }
  /// @param value Выходная строка; кавычки обязательны.
  bool Quoted(std::string &value) {
    input_ >> std::ws;
    if (input_.peek() != '"') return false;
    return static_cast<bool>(input_ >> std::quoted(value));
  }
  /// @param value Выходное число.
  bool Decimal(double &value) { return static_cast<bool>(input_ >> value); }
  /// @return true, если между полями есть хотя бы один пробельный символ.
  bool Separator() {
    const auto next = input_.peek();
    if (next == std::char_traits<char>::eof()) return false;
    return std::use_facet<std::ctype<char>>(input_.getloc()).is(
        std::ctype_base::space, static_cast<char>(next));
  }
  /// @return true, если после пробелов не осталось токенов.
  bool AtEnd() {
    input_ >> std::ws;
    return input_.peek() == std::char_traits<char>::eof();
  }

 private:
  std::istringstream input_;
};

/// @param error Диагностическое сообщение.
BatteryParseResult Fail(std::string error) {
  return {std::nullopt, std::move(error)};
}

/// @param reader Источник токенов.
/// @param data Выходные поля.
/// @return Причина синтаксической ошибки или пустая строка.
std::string ReadFields(TokenReader &reader, BatteryDefinition &data) {
  std::string type;
  if (!reader.Word(type) || type != "Battery") return "Expected Battery";
  if (!reader.Quoted(data.item_id)) return "Invalid quoted item_id";
  if (!reader.Separator()) return "Missing separator after item_id";
  if (!reader.Decimal(data.energy_amount)) return "Invalid energy_amount";
  if (!reader.Separator()) return "Missing separator after energy_amount";
  if (!reader.Quoted(data.pickup_type)) return "Invalid quoted pickup_type";
  if (!reader.AtEnd()) return "Unexpected extra values";
  return {};
}

}  // namespace

std::string BatteryValidator::Validate(const BatteryDefinition &data) {
  if (!std::isfinite(data.energy_amount) || data.energy_amount <= 0.0)
    return "energy_amount must be finite and positive";
  if (data.pickup_type != "floor_core" && data.pickup_type != "box_core")
    return "Unknown pickup_type";
  return {};
}

BatteryParseResult BatteryParser::Parse(const std::string &text) {
  if (text.find('\0') != std::string::npos) return Fail("Embedded NUL");
  TokenReader reader(text);
  BatteryDefinition data;
  auto error = ReadFields(reader, data);
  if (!error.empty()) return Fail(std::move(error));
  error = BatteryValidator::Validate(data);
  if (!error.empty()) return Fail(std::move(error));
  return {std::move(data), {}};
}

}  // namespace steelheart
