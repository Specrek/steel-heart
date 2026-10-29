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

    Node *get_game_manager() const;
    bool manager_flag(const StringName &name) const;
    double manager_energy() const;
    bool has_animation(const StringName &name) const;
    void play_animation_if_changed(const StringName &name);
    void play_sound(Node *sound);
    void stop_sound(Node *sound);
    void update_walk_sound(double direction);
    void update_animation(double direction);
    void update_energy_label();
    void begin_action(Action action, const StringName &animation, double fallback_seconds);
    void finish_action();
    void _on_sprite_animation_finished();
    void _deferred_reload_scene();

protected:
    static void _bind_methods();

public:
    void _ready() override;
    void _process(double delta) override;
    void _physics_process(double delta) override;

    void set_bullet_scene(const Ref<PackedScene> &scene);
    Ref<PackedScene> get_bullet_scene() const;
    void set_can_move(bool value);
    bool get_can_move() const;
    String get_current_state() const;

    // Other gameplay classes and GameManager call these by name.
    void set_skin(const String &state);
    void install_module(const String &state);
    void play_core_pickup_animation(const String &pickup_type);
    void play_button_press_animation();
    void shoot_bullet();
    void respawn();
};

} // namespace godot
