
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    /// Контрольная точка: сохраняет состояние прохождения и показывает подсказку.
    class Checkpoint : public Area2D {
        GDCLASS(Checkpoint, Area2D);

    private:
        Ref<Texture2D> inactive_texture;
        Ref<Texture2D> active_texture;

        bool player_in_range = false;
        bool activated = false;

        double saved_hint_timer = -1.0;
        bool recenter_hint = false;

        Sprite2D* sprite = nullptr;
        Control* hint_panel = nullptr;
        Label* hint_label = nullptr;

        /// Обрабатывает вход тела в область.
        /// @param body Тело, вызвавшее событие.
        void _on_body_entered(Node2D* body);
        /// Обрабатывает выход тела из области.
        /// @param body Тело, вызвавшее событие.
        void _on_body_exited(Node2D* body);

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

        /// Устанавливает текстура неактивного чекпоинта.
        /// @param value текстура неактивного чекпоинта.
        void set_inactive_texture(const Ref<Texture2D>& value);
        /// Возвращает текстура неактивного чекпоинта.
        /// @return текстура неактивного чекпоинта.
        Ref<Texture2D> get_inactive_texture() const;

        /// Устанавливает текстура активного чекпоинта.
        /// @param value текстура активного чекпоинта.
        void set_active_texture(const Ref<Texture2D>& value);
        /// Возвращает текстура активного чекпоинта.
        /// @return текстура активного чекпоинта.
        Ref<Texture2D> get_active_texture() const;

        /// Активирует контрольную точку.
        void activate_checkpoint();
        /// Обновляет визуальное состояние чекпоинта.
        void update_visual();

        /// Показывает или обновляет подсказку взаимодействия.
        /// @param message Текст подсказки.
        void show_hint(const String& message);
        /// Скрывает подсказку.
        void hide_hint();
    };

}
