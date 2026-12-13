#pragma once

#include <godot_cpp/classes/area2d.hpp>

namespace godot {

    /// Снаряд игрока: перемещение и реакции на столкновения.
    class PlayerBullet : public Area2D {
        GDCLASS(PlayerBullet, Area2D);

    private:
        double speed = 700.0;
        int direction = 1;
        double lifetime = 2.0;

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

        /// Устанавливает скорость снаряда.
        /// @param p_speed скорость снаряда.
        void set_speed(double p_speed);
        /// Возвращает скорость снаряда.
        /// @return скорость снаряда.
        double get_speed() const;

        /// Устанавливает направление снаряда.
        /// @param p_direction направление снаряда.
        void set_direction(int p_direction);
        /// Возвращает направление снаряда.
        /// @return направление снаряда.
        int get_direction() const;

        /// Обрабатывает вход тела в область.
        /// @param body Тело, вызвавшее событие.
        void _on_body_entered(Node* body);
        /// Обрабатывает пересечение с другой областью.
        /// @param area Пересекающаяся область.
        void _on_area_entered(Area2D* area);
    };

}