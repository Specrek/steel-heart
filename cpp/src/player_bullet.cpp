#include "player_bullet.h"
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/classes/engine.hpp>

using namespace godot;

void PlayerBullet::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Vector2 pos = get_global_position();
    pos.x += direction * speed * delta;
    set_global_position(pos);

    lifetime -= delta;

    if (lifetime <= 0.0) {
        queue_free();
    }
}
void PlayerBullet::set_speed(double p_speed) {
    speed = p_speed;
}

double PlayerBullet::get_speed() const {
    return speed;
}

void PlayerBullet::set_direction(int p_direction) {
    direction = p_direction;
}

int PlayerBullet::get_direction() const {
    return direction;
}
void PlayerBullet::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_speed", "value"),
        &PlayerBullet::set_speed
    );

    ClassDB::bind_method(
        D_METHOD("get_speed"),
        &PlayerBullet::get_speed
    );

    ClassDB::bind_method(
        D_METHOD("set_direction", "value"),
        &PlayerBullet::set_direction
    );

    ClassDB::bind_method(
        D_METHOD("get_direction"),
        &PlayerBullet::get_direction
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "speed"),
        "set_speed",
        "get_speed"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::INT, "direction"),
        "set_direction",
        "get_direction"
    );
        ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &PlayerBullet::_on_body_entered
    );

    ClassDB::bind_method(
        D_METHOD("_on_area_entered", "area"),
        &PlayerBullet::_on_area_entered
    );
}
void PlayerBullet::_ready() {
    Node *sprite = get_node_or_null(NodePath("AnimatedSprite2D"));

    if (sprite != nullptr) {
        sprite->call("play", "bullet");
    }

    connect(
        "body_entered",
        Callable(this, "_on_body_entered")
    );

    connect(
        "area_entered",
        Callable(this, "_on_area_entered")
    );
}
void PlayerBullet::_on_body_entered(Node *body) {
    if (body == nullptr) {
        return;
    }

    String player_name = "Player";

    if (body->get_name() == player_name) {
        return;
    }

    if (body->is_in_group(StringName("enemy"))) {
        if (body->has_method("die")) {
            body->call("die");
        }
    }

    queue_free();
}
void PlayerBullet::_on_area_entered(Area2D *area) {
    if (area == nullptr) {
        return;
    }

    if (area->is_in_group(StringName("enemy"))) {
        if (area->has_method("die")) {
            area->call("die");
        }

        queue_free();
    }
}