
#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>

namespace godot {

    /// Лазерное препятствие: активность, периодическое переключение и столкновения.
    class Laser : public Node2D {
        GDCLASS(Laser, Node2D);

    private:
        bool active = true;
        bool timed_mode = false;

        double on_time = 1.5;
        double off_time = 1.0;
        double timer_left = 0.0;

        Area2D* laser_area = nullptr;
        AnimatedSprite2D* laser_sprite = nullptr;

    protected:
        /// Регистрирует методы и свойства в Godot.
        /// @return Запрошенное значение.
        static void _bind_methods();

    public:
        /// Обрабатывает вход тела в область лазера.
        /// @param body Тело, вызвавшее событие.
        void _on_laser_body_entered(Node2D* body);
        /// Инициализирует узел при входе в дерево сцены.
        void _ready() override;
        /// Обрабатывает очередной кадр.
        /// @param delta Время с предыдущего кадра, в секундах.
        void _process(double delta) override;

        /// Устанавливает признак активности лазера.
        /// @param value признак активности лазера.
        void set_active(bool value);
        /// Возвращает признак активности лазера.
        /// @return признак активности лазера.
        bool get_active() const;

        /// Устанавливает режим периодического переключения.
        /// @param value режим периодического переключения.
        void set_timed_mode(bool value);
        /// Возвращает режим периодического переключения.
        /// @return режим периодического переключения.
        bool get_timed_mode() const;

        /// Устанавливает длительность активного состояния лазера.
        /// @param value длительность активного состояния лазера.
        void set_on_time(double value);
        /// Возвращает длительность активного состояния лазера.
        /// @return длительность активного состояния лазера.
        double get_on_time() const;

        /// Устанавливает длительность отключения лазера.
        /// @param value длительность отключения лазера.
        void set_off_time(double value);
        /// Возвращает длительность отключения лазера.
        /// @return длительность отключения лазера.
        double get_off_time() const;

        /// Обновляет состояние лазера.
        void update_state();
    };

}
