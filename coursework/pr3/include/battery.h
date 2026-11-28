#pragma once
#include <stdexcept>
#include <string>

namespace steelheart::coursework {

/// Ошибка синтаксиса или недопустимых значений описания батареи.
class ParseError : public std::runtime_error {
 public:
  using std::runtime_error::runtime_error;
};

/// Описание батареи Steel Heart: повторяет поля реального игрового узла.
class Battery {
 public:
  Battery(std::string item_id, double energy_amount,
          std::string pickup_type, int floor);
  const std::string& item_id() const noexcept;
  double energy_amount() const noexcept;
  const std::string& pickup_type() const noexcept;
  int floor() const noexcept;

 private:
  std::string item_id_;
  double energy_amount_;
  std::string pickup_type_;
  int floor_;
};

/// Проверка допустимых игровых значений (правила проекта Steel Heart).
class BatteryValidator {
 public:
  static void Validate(const Battery& battery);
};

/// Парсер текстового описания игрового объекта Battery.
class BatteryParser {
 public:
  Battery Parse(const std::string& line) const;
};

/// Строковое представление батареи для тестов и отчётов.
std::string FormatBattery(const Battery& battery);

}  // namespace steelheart::coursework
