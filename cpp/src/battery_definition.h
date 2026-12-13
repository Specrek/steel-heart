#pragma once

#include <optional>
#include <string>

namespace steelheart {

/// Данные реальной батареи, независимые от API движка.
struct BatteryDefinition {
  std::string item_id;
  double energy_amount = 10.0;
  std::string pickup_type = "floor_core";
};

/// Результат разбора: либо проверенные данные, либо диагностическое сообщение.
struct BatteryParseResult {
  std::optional<BatteryDefinition> value;
  std::string error;
};

/// Проверяет правила игровой батареи после чтения полей.
class BatteryValidator {
 public:
  /// @param data Данные батареи.
  /// @return Пустая строка при успехе, иначе причина ошибки.
  static std::string Validate(const BatteryDefinition &data);
};

/// Преобразует текст описания в данные реальной батареи.
class BatteryParser {
 public:
  /// @param text Строка Battery "id" energy "pickup_type".
  /// @return Проверенные данные либо описание ошибки без исключений.
  static BatteryParseResult Parse(const std::string &text);
};

}  // namespace steelheart
