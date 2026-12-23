#pragma once

#include <godot_cpp/classes/character_body2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/camera2d.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/string_name.hpp>

namespace godot {

/// Персонаж: движение, действия, анимации, стрельба и возрождение.
class SteelHeartPlayer : public CharacterBody2D {
    GDCLASS(SteelHeartPlayer, CharacterBody2D);

private:
    // Same gameplay parameters as the original Player.gd.
    static constexpr double SPEED = 300.0;
    static constexpr double ACCELERATION = 20.0;
    static constexpr double FRICTION = 35.0;
    static constexpr double JUMP_VELOCITY = -530.0;
    static constexpr double GRAVITY = 1200.0;
    static constexpr double COYOTE_TIME = 0.1;
    static constexpr double JUMP_BUFFER_TIME = 0.1;
    static constexpr double FALL_DEATH_Y = 730.0;
    static constexpr double FLIGHT_TIME = 0.8;
    static constexpr double FLIGHT_SPEED = -180.0;
    static constexpr double SHOOT_ANIMATION_TIME = 0.25;
    static constexpr double SHOOT_COOLDOWN = 0.45;
    static constexpr double JUMP_CUT_MULTIPLIER = 0.45;
    static constexpr double FALL_SOUND_MIN_SPEED = 450.0;

    Ref<PackedScene> bullet_scene;
    AnimatedSprite2D *sprite = nullptr;
    Node2D *shoot_point = nullptr;
    Camera2D *camera = nullptr;
    Label *energy_label = nullptr;
    Node *walk_sound = nullptr;
    Node *shoot_sound = nullptr;
    Node *fall_sound = nullptr;

    double shoot_point_start_x = 0.0;
    double shoot_anim_timer = 0.0;
    double shoot_cooldown_timer = 0.0;
    double flight_time_left = 0.0;
    double jump_buffer_timer = 0.0;
    double coyote_timer = 0.0;
    double max_fall_speed = 0.0;

    int jump_count = 0;
    int max_jumps = 1;
    bool can_move = true;
    bool is_flying = false;
    bool respawning = false;
    String current_state = "base";

    enum Action {
        ACTION_NONE,
        ACTION_INSTALL_MODULE,
        ACTION_PICKUP_CORE,
        ACTION_PRESS_BUTTON
    };

    Action pending_action = ACTION_NONE;
    String pending_skin;
    StringName waiting_animation;
    double action_fallback_timer = -1.0;

    /// Возвращает глобальный менеджер игры.
    /// @return Запрошенное значение.
    Node *get_game_manager() const;
    /// Читает логический флаг менеджера по имени.
    /// @param name Имя свойства или анимации.
    /// @return true, если проверяемое условие выполняется.
    bool manager_flag(const StringName &name) const;
    /// Читает количество энергии из менеджера.
    /// @return Запрошенное значение.
    double manager_energy() const;
    /// Проверяет существование анимации.
    /// @param name Имя свойства или анимации.
    /// @return true, если проверяемое условие выполняется.
    bool has_animation(const StringName &name) const;
    /// Меняет анимацию, если она отличается от текущей.
    /// @param name Имя свойства или анимации.
    void play_animation_if_changed(const StringName &name);
    /// Запускает звук.
    /// @param sound Узел звукового проигрывателя.
    static void play_sound(Node *sound);
    /// Останавливает звук.
    /// @param sound Узел звукового проигрывателя.
    static void stop_sound(Node *sound);
    /// Обновляет звук ходьбы.
    /// @param direction Направление движения.
    void update_walk_sound(double direction);
    /// Обновляет анимацию движения.
    /// @param direction Направление движения.
    void update_animation(double direction);
    /// Обновляет индикатор энергии.
    void update_energy_label();
    /// Начинает действие и его анимацию.
    /// @param action Тип действия персонажа.
    /// @param animation Имя анимации.
    /// @param fallback_seconds Резервная продолжительность действия, в секундах.
    void begin_action(Action action, const StringName &animation, double fallback_seconds);
    /// Завершает активное действие.
    void finish_action();
    /// Обрабатывает завершение анимации персонажа.
    void _on_sprite_animation_finished();
    /// Отложенно перезагружает сцену.
    void _deferred_reload_scene();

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
    /// Обрабатывает очередной физический кадр.
    /// @param delta Время с предыдущего кадра, в секундах.
    void _physics_process(double delta) override;

    /// Устанавливает сцена снаряда.
    /// @param scene сцена снаряда.
    void set_bullet_scene(const Ref<PackedScene> &scene);
    /// Возвращает сцена снаряда.
    /// @return сцена снаряда.
    Ref<PackedScene> get_bullet_scene() const;
    /// Устанавливает разрешение движения.
    /// @param value разрешение движения.
    void set_can_move(bool value);
    /// Возвращает разрешение движения.
    /// @return разрешение движения.
    bool get_can_move() const;
    /// Возвращает текущее состояние персонажа.
    /// @return текущее состояние персонажа.
    String get_current_state() const;

    // Other gameplay classes and GameManager call these by name.
    /// Применяет внешний вид персонажа.
    /// @param state Имя состояния или модуля.
    void set_skin(const String &state);
    /// Устанавливает игровой модуль.
    /// @param state Имя состояния или модуля.
    void install_module(const String &state);
    /// Запускает анимацию подбора батареи указанного типа.
    /// @param pickup_type Тип подбора батареи.
    void play_core_pickup_animation(const String &pickup_type);
    /// Запускает анимацию нажатия кнопки.
    void play_button_press_animation();
    /// Создаёт снаряд игрока.
    void shoot_bullet();
    /// Запускает возрождение персонажа.
    void respawn();
};

} // namespace godot
