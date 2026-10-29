
#include "enemy_bullet.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/vector2.hpp>

using namespace godot;

void EnemyBullet::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_speed", "value"),
        &EnemyBullet::set_speed
    );

    ClassDB::bind_method(
        D_METHOD("get_speed"),
        &EnemyBullet::get_speed
    );

    ClassDB::bind_method(
        D_METHOD("set_direction", "value"),
        &EnemyBullet::set_direction
    );

    ClassDB::bind_method(
        D_METHOD("get_direction"),
        &EnemyBullet::get_direction
    );

    ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &EnemyBullet::_on_body_entered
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
}

void EnemyBullet::set_speed(double p_speed) {
    speed = p_speed;
}

double EnemyBullet::get_speed() const {
    return speed;
}

void EnemyBullet::set_direction(int p_direction) {
    direction = p_direction;
}

int EnemyBullet::get_direction() const {
    return direction;
}

void EnemyBullet::_ready() {
    Node *sprite = get_node_or_null(
        NodePath("AnimatedSprite2D")
    );

    if (sprite != nullptr) {
        sprite->call("play", "bullet");
    }

    connect(
        "body_entered",
        Callable(this, "_on_body_entered")
    );
}

void EnemyBullet::_process(double delta) {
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

void EnemyBullet::_on_body_entered(Node *body) {
    if (body == nullptr) {
        return;
    }

    String player_name = "Player";

    if (body->get_name() == player_name) {
        if (body->has_method("respawn")) {
            body->call("respawn");
        }

        queue_free();
        return;
    }

    queue_free();
}
