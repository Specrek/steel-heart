
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/canvas_item.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    /// Ящик с батареей: взаимодействие с игроком и активация подбора.
    class GlassBox : public Area2D {
        GDCLASS(GlassBox, Area2D);

    private:
        String item_id = "";

        bool player_in_range = false;
        bool opened = false;

        Area2D* battery = nullptr;
        Sprite2D* box_sprite = nullptr;
        CollisionShape2D* collision_shape = nullptr;

        CanvasItem* hint_background = nullptr;
        CanvasItem* hint_label = nullptr;

        /// Показывает или обновляет подсказку взаимодействия.
        /// @param value Новое значение или состояние.
        void show_hint(bool value);

        /// Обрабатывает вход тела в область.
        /// @param body Тело, вызвавшее событие.
        void _on_body_entered(Node* body);
        /// Обрабатывает выход тела из области.
        /// @param body Тело, вызвавшее событие.
        void _on_body_exited(Node* body);

    protected:
        /// Регистрирует методы и свойства в Godot.
        /// @return Запрошенное значение.
        static void _bind_methods();

    public:
        /// Инициализирует узел при входе в дерево сцены.
        void _ready() override;
        /// Обрабатывает очередной кадр.
        /// @param delta Время с предыдущего кадра, в секундах.
        void _process(double delta) override;

        /// Устанавливает идентификатор предмета.
        /// @param value идентификатор предмета.
        void set_item_id(const String& value);
        /// Возвращает идентификатор предмета.
        /// @return идентификатор предмета.
        String get_item_id() const;

        /// Открывает ящик и активирует находящуюся в нём батарею.
        void open_box();
    };

}
