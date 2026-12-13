#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

/// Батарея уровня: восстанавливает энергию игрока и учитывает факт подбора.
class Battery : public Area2D {
  GDCLASS(Battery, Area2D);

 private:
  double energy_amount = 10.0;
  String item_id;
  String pickup_type = "floor_core";
  String description;
  bool picked = false;

 protected:
  /// Регистрирует методы и свойства для Godot.
  static void _bind_methods();

 public:
  Battery() = default;
  ~Battery() = default;

  /// Применяет текстовое описание, проверяет факт подбора и подключает сигнал.
  void _ready() override;
  /// @param p_amount Количество восстанавливаемой энергии.
  void set_energy_amount(double p_amount);
  /// @return Количество восстанавливаемой энергии.
  double get_energy_amount() const;
  /// @param p_id Идентификатор предмета; пустой — без сохранения подбора.
  void set_item_id(const String &p_id);
  /// @return Идентификатор предмета.
  String get_item_id() const;
  /// @param p_type Тип анимации: floor_core или box_core.
  void set_pickup_type(const String &p_type);
  /// @return Тип подбора.
  String get_pickup_type() const;
  /// @param p_description Текстовое описание, применяемое в _ready.
  void set_description(const String &p_description);
  /// @return Текстовое описание; пустое сохраняет настройки сцены.
  String get_description() const;
  /// Создаёт состояние реального игрового экземпляра из текста.
  /// @param text Строка Battery "id" energy "pickup_type".
  /// @return true, если свойства прочитаны и применены.
  bool configure_from_description(const String &text);
  /// @param body Тело, вошедшее в область подбора.
  void _on_body_entered(Node *body);
};

}  // namespace godot
