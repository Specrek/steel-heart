
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/packed_scene.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/string_name.hpp>

namespace godot {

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

        bool has_animation(const StringName& name) const;
        Node2D* get_current_shoot_point() const;

        void disable_collision();
        void finish_shooting();
        void play_broken_animation();
        void _on_animation_finished();

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        void _physics_process(double delta) override;

        void set_enemy_id(const String& value);
        String get_enemy_id() const;

        void set_bullet_scene(const Ref<PackedScene>& value);
        Ref<PackedScene> get_bullet_scene() const;

        void set_shoot_direction(int value);
        int get_shoot_direction() const;

        void set_shoot_cooldown(double value);
        double get_shoot_cooldown() const;

        void set_detection_distance(double value);
        double get_detection_distance() const;

        bool can_see_player() const;
        void update_direction();
        void shoot();
        void die();
        void set_broken_state();
    };

}
