
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/string_name.hpp>

namespace godot {

    /// Турель: обнаружение игрока, стрельба и переход в разрушенное состояние.
    class Turret : public Area2D {
        GDCLASS(Turret, Area2D);

    private:
        String enemy_id = "";
        Ref<PackedScene> bullet_scene;

        int shoot_direction = 1;
        double shoot_cooldown = 1.2;
        double detection_distance = 500.0;

        Node2D* player = nullptr;
        AnimatedSprite2D* animated_sprite = nullptr;
        Node2D* shoot_point_right = nullptr;
        Node2D* shoot_point_left = nullptr;

        bool can_shoot = true;
        bool is_dead = false;
        bool is_shooting = false;
        bool waiting_for_death_animation = false;

        double cooldown_left = -1.0;

        /// Проверяет существование анимации.
        /// @param name Имя свойства или анимации.
        /// @return true, если проверяемое условие выполняется.
        bool has_animation(const StringName& name) const;
        /// Возвращает точку появления снаряда.
        /// @return Запрошенное значение.
        Node2D* get_current_shoot_point() const;

        /// Отключает столкновения.
        void disable_collision();
        /// Завершает цикл стрельбы.
        void finish_shooting();
        /// Запускает анимацию разрушения.
        void play_broken_animation();
        /// Обрабатывает завершение анимации.
        void _on_animation_finished();

    protected:
        /// Регистрирует методы и свойства в Godot.
        /// @return Запрошенное значение.
        static void _bind_methods();

    public:
        /// Инициализирует узел при входе в дерево сцены.
        void _ready() override;
        /// Обрабатывает очередной физический кадр.
        /// @param delta Время с предыдущего кадра, в секундах.
        void _physics_process(double delta) override;

        /// Устанавливает идентификатор противника.
        /// @param value идентификатор противника.
        void set_enemy_id(const String& value);
        /// Возвращает идентификатор противника.
        /// @return идентификатор противника.
        String get_enemy_id() const;

        /// Устанавливает сцена снаряда.
        /// @param value сцена снаряда.
        void set_bullet_scene(const Ref<PackedScene>& value);
        /// Возвращает сцена снаряда.
        /// @return сцена снаряда.
        Ref<PackedScene> get_bullet_scene() const;

        /// Устанавливает направление стрельбы.
        /// @param value направление стрельбы.
        void set_shoot_direction(int value);
        /// Возвращает направление стрельбы.
        /// @return направление стрельбы.
        int get_shoot_direction() const;

        /// Устанавливает интервал стрельбы.
        /// @param value интервал стрельбы.
        void set_shoot_cooldown(double value);
        /// Возвращает интервал стрельбы.
        /// @return интервал стрельбы.
        double get_shoot_cooldown() const;

        /// Устанавливает дальность обнаружения.
        /// @param value дальность обнаружения.
        void set_detection_distance(double value);
        /// Возвращает дальность обнаружения.
        /// @return дальность обнаружения.
        double get_detection_distance() const;

        /// Проверяет доступность игрока для обнаружения.
        /// @return true, если проверяемое условие выполняется.
        bool can_see_player() const;
        /// Обновляет направление турели.
        void update_direction();
        /// Выполняет выстрел турели.
        void shoot();
        /// Обрабатывает уничтожение турели.
        void die();
        /// Переводит турель в разрушенное состояние.
        void set_broken_state();
    };

}
