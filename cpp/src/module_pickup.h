
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    /// Подбираемый модуль, открывающий способность игрока.
    class ModulePickup : public Area2D {
        GDCLASS(ModulePickup, Area2D);

    private:
        String item_id = "";
        String module_type = "double_jump";

        bool picked = false;

        /// Обрабатывает вход тела в область.
        /// @param body Тело, вызвавшее событие.
        void _on_body_entered(Node2D* body);

    protected:
        /// Регистрирует методы и свойства в Godot.
        /// @return Запрошенное значение.
        static void _bind_methods();

    public:
        /// Инициализирует узел при входе в дерево сцены.
        void _ready() override;

        /// Устанавливает идентификатор предмета.
        /// @param value идентификатор предмета.
        void set_item_id(const String& value);
        /// Возвращает идентификатор предмета.
        /// @return идентификатор предмета.
        String get_item_id() const;

        /// Устанавливает тип игрового модуля.
        /// @param value тип игрового модуля.
        void set_module_type(const String& value);
        /// Возвращает тип игрового модуля.
        /// @return тип игрового модуля.
        String get_module_type() const;
    };

}
