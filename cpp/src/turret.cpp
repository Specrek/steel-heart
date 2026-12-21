
#include "turret.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/array.hpp>

#include <cmath>

using namespace godot;

void Turret::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_enemy_id", "value"),
        &Turret::set_enemy_id
    );
    ClassDB::bind_method(
        D_METHOD("get_enemy_id"),
        &Turret::get_enemy_id
    );

    ClassDB::bind_method(
        D_METHOD("set_bullet_scene", "value"),
        &Turret::set_bullet_scene
    );
    ClassDB::bind_method(
        D_METHOD("get_bullet_scene"),
        &Turret::get_bullet_scene
    );

    ClassDB::bind_method(
        D_METHOD("set_shoot_direction", "value"),
        &Turret::set_shoot_direction
    );
    ClassDB::bind_method(
        D_METHOD("get_shoot_direction"),
        &Turret::get_shoot_direction
    );

    ClassDB::bind_method(
        D_METHOD("set_shoot_cooldown", "value"),
        &Turret::set_shoot_cooldown
    );
    ClassDB::bind_method(
        D_METHOD("get_shoot_cooldown"),
        &Turret::get_shoot_cooldown
    );

    ClassDB::bind_method(
        D_METHOD("set_detection_distance", "value"),
        &Turret::set_detection_distance
    );
    ClassDB::bind_method(
        D_METHOD("get_detection_distance"),
        &Turret::get_detection_distance
    );

    ClassDB::bind_method(D_METHOD("can_see_player"), &Turret::can_see_player);
    ClassDB::bind_method(D_METHOD("die"), &Turret::die);
    ClassDB::bind_method(D_METHOD("shoot"), &Turret::shoot);
    ClassDB::bind_method(
        D_METHOD("set_broken_state"),
        &Turret::set_broken_state
    );
    ClassDB::bind_method(
        D_METHOD("_on_animation_finished"),
        &Turret::_on_animation_finished
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "enemy_id"),
        "set_enemy_id", "get_enemy_id"
    );

    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "bullet_scene",
            PROPERTY_HINT_RESOURCE_TYPE,
            "PackedScene"
        ),
        "set_bullet_scene", "get_bullet_scene"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "shoot_direction"),
        "set_shoot_direction", "get_shoot_direction"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "shoot_cooldown"),
        "set_shoot_cooldown", "get_shoot_cooldown"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "detection_distance"),
        "set_detection_distance", "get_detection_distance"
    );
}

// Свойства

void Turret::set_enemy_id(const String &value) {
    enemy_id = value;
}

String Turret::get_enemy_id() const {
    return enemy_id;
}

void Turret::set_bullet_scene(const Ref<PackedScene> &value) {
    bullet_scene = value;
}

Ref<PackedScene> Turret::get_bullet_scene() const {
    return bullet_scene;
}

void Turret::set_shoot_direction(int value) {
    shoot_direction = value;
    update_direction();
}

int Turret::get_shoot_direction() const {
    return shoot_direction;
}

void Turret::set_shoot_cooldown(double value) {
    shoot_cooldown = value;
}

double Turret::get_shoot_cooldown() const {
    return shoot_cooldown;
}

void Turret::set_detection_distance(double value) {
    detection_distance = value;
}

double Turret::get_detection_distance() const {
    return detection_distance;
}

// Анимации

bool Turret::has_animation(const StringName &name) const {
    if (animated_sprite == nullptr) {
        return false;
    }

    Ref<SpriteFrames> frames =
        animated_sprite->get_sprite_frames();

    return frames.is_valid() && frames->has_animation(name);
}

void Turret::update_direction() {
    if (animated_sprite == nullptr) {
        return;
    }

    animated_sprite->set_flip_h(shoot_direction != 1);
}

Node2D *Turret::get_current_shoot_point() const {
    if (shoot_direction == -1) {
        return shoot_point_left;
    }

    return shoot_point_right;
}

void Turret::play_broken_animation() {
    if (has_animation("broken")) {
        animated_sprite->play("broken");
    }
}

void Turret::disable_collision() {
    set_deferred("monitoring", false);

    CollisionShape2D *shape =
        Object::cast_to<CollisionShape2D>(
            get_node_or_null(NodePath("CollisionShape2D"))
        );

    if (shape != nullptr) {
        shape->set_deferred("disabled", true);
    }
}

// Запуск

void Turret::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    add_to_group("enemy");

    animated_sprite = Object::cast_to<AnimatedSprite2D>(
        get_node_or_null(NodePath("AnimatedSprite2D"))
    );

    shoot_point_right = Object::cast_to<Node2D>(
        get_node_or_null(NodePath("ShootPointRight"))
    );

    shoot_point_left = Object::cast_to<Node2D>(
        get_node_or_null(NodePath("ShootPointLeft"))
    );

    if (animated_sprite != nullptr) {
        animated_sprite->connect(
            "animation_finished",
            Callable(this, "_on_animation_finished")
        );
    }

    player = Object::cast_to<Node2D>(
        get_tree()->get_first_node_in_group("player")
    );

    update_direction();

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr && !enemy_id.is_empty()) {
        Array destroyed = manager->get("destroyed_enemies");

        if (destroyed.has(enemy_id)) {
            set_broken_state();
            return;
        }
    }

    if (has_animation("idle")) {
        animated_sprite->play("idle");
    }
}

// Обновление

void Turret::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (is_dead) {
        return;
    }

    if (cooldown_left >= 0.0) {
        cooldown_left -= delta;

        if (cooldown_left <= 0.0) {
            cooldown_left = -1.0;
            can_shoot = true;
        }
    }

    if (player == nullptr) {
        player = Object::cast_to<Node2D>(
            get_tree()->get_first_node_in_group("player")
        );
        return;
    }

    if (can_see_player()) {
        shoot();
    }
}

// Обнаружение игрока

bool Turret::can_see_player() const {
    if (player == nullptr) {
        return false;
    }

    Vector2 to_player =
        player->get_global_position() - get_global_position();

    if (std::abs(to_player.y) > 40.0) {
        return false;
    }

    if (std::abs(to_player.x) > detection_distance) {
        return false;
    }

    if (shoot_direction == 1 && to_player.x < 0.0) {
        return false;
    }

    if (shoot_direction == -1 && to_player.x > 0.0) {
        return false;
    }

    return true;
}

// Стрельба

void Turret::shoot() {
    if (!can_shoot || is_dead || bullet_scene.is_null()) {
        return;
    }

    can_shoot = false;
    is_shooting = true;

    bool has_shoot_animation = has_animation("shoot");

    if (has_shoot_animation) {
        animated_sprite->play("shoot");
    }

    Node *bullet = bullet_scene->instantiate();

    if (bullet != nullptr) {
        Node *parent = get_parent();

        if (parent != nullptr) {
            parent->add_child(bullet);

            bullet->set("direction", shoot_direction);

            Node2D *bullet_2d =
                Object::cast_to<Node2D>(bullet);

            Node2D *shoot_point = get_current_shoot_point();

            if (bullet_2d != nullptr && shoot_point != nullptr) {
                bullet_2d->set_global_position(
                    shoot_point->get_global_position()
                );
            }
        } else {
            bullet->queue_free();
        }
    }

    Node *sound =
        get_node_or_null(NodePath("ShootSound"));

    if (sound != nullptr) {
        sound->call("play");
    }

    if (!has_shoot_animation) {
        finish_shooting();
    }
}

void Turret::finish_shooting() {
    is_shooting = false;

    if (is_dead) {
        return;
    }

    if (has_animation("idle")) {
        animated_sprite->play("idle");
    }

    cooldown_left = shoot_cooldown;

    if (cooldown_left <= 0.0) {
        cooldown_left = -1.0;
        can_shoot = true;
    }
}

void Turret::_on_animation_finished() {
    if (animated_sprite == nullptr) {
        return;
    }

    StringName animation = animated_sprite->get_animation();

    if (is_dead && waiting_for_death_animation) {
        if (animation == StringName("death")) {
            waiting_for_death_animation = false;
            play_broken_animation();
        }
        return;
    }

    if (!is_dead && is_shooting) {
        if (animation == StringName("shoot")) {
            finish_shooting();
        }
    }
}

// Уничтожение

void Turret::set_broken_state() {
    is_dead = true;
    can_shoot = false;
    is_shooting = false;
    waiting_for_death_animation = false;
    cooldown_left = -1.0;

    disable_collision();
    update_direction();

    if (has_animation("broken")) {
        animated_sprite->play("broken");
    } else if (has_animation("death")) {
        animated_sprite->play("death");
    }
}

void Turret::die() {
    if (is_dead) {
        return;
    }

    is_dead = true;
    can_shoot = false;
    is_shooting = false;
    cooldown_left = -1.0;

    disable_collision();

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr && !enemy_id.is_empty()) {
        Array destroyed = manager->get("destroyed_enemies");

        if (!destroyed.has(enemy_id)) {
            destroyed.append(enemy_id);
            manager->set("destroyed_enemies", destroyed);
        }
    }

    update_direction();

    if (has_animation("death")) {
        waiting_for_death_animation = true;
        animated_sprite->play("death");
    } else {
        play_broken_animation();
    }
}
