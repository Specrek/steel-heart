
#include "laser.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/string_name.hpp>

#include <algorithm>

using namespace godot;

void Laser::_bind_methods() {

    ClassDB::bind_method(
        D_METHOD("_on_laser_body_entered", "body"),
        &Laser::_on_laser_body_entered
    );

    ClassDB::bind_method(
        D_METHOD("set_active", "value"),
        &Laser::set_active
    );
    ClassDB::bind_method(
        D_METHOD("get_active"),
        &Laser::get_active
    );

    ClassDB::bind_method(
        D_METHOD("set_timed_mode", "value"),
        &Laser::set_timed_mode
    );
    ClassDB::bind_method(
        D_METHOD("get_timed_mode"),
        &Laser::get_timed_mode
    );

    ClassDB::bind_method(
        D_METHOD("set_on_time", "value"),
        &Laser::set_on_time
    );
    ClassDB::bind_method(
        D_METHOD("get_on_time"),
        &Laser::get_on_time
    );

    ClassDB::bind_method(
        D_METHOD("set_off_time", "value"),
        &Laser::set_off_time
    );
    ClassDB::bind_method(
        D_METHOD("get_off_time"),
        &Laser::get_off_time
    );

    ClassDB::bind_method(
        D_METHOD("update_state"),
        &Laser::update_state
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "active"),
        "set_active", "get_active"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::BOOL, "timed_mode"),
        "set_timed_mode", "get_timed_mode"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "on_time"),
        "set_on_time", "get_on_time"
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::FLOAT, "off_time"),
        "set_off_time", "get_off_time"
    );
}

void Laser::set_active(bool value) {
    active = value;

    if (is_inside_tree()) {
        update_state();
    }
}

bool Laser::get_active() const {
    return active;
}

void Laser::set_timed_mode(bool value) {
    timed_mode = value;
    timer_left = 0.0;
}

bool Laser::get_timed_mode() const {
    return timed_mode;
}

void Laser::set_on_time(double value) {
    on_time = value;
}

double Laser::get_on_time() const {
    return on_time;
}

void Laser::set_off_time(double value) {
    off_time = value;
}

double Laser::get_off_time() const {
    return off_time;
}

void Laser::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    laser_area = Object::cast_to<Area2D>(
        get_node_or_null(NodePath("LaserArea"))
    );

    laser_sprite = Object::cast_to<AnimatedSprite2D>(
        get_node_or_null(NodePath("LaserArea/LaserSprite"))
    );

    if (laser_area != nullptr) {
        laser_area->connect(
            "body_entered",
            Callable(this, "_on_laser_body_entered")
        );
    }

    update_state();

    if (timed_mode) {
        set_active(true);
        timer_left = std::max(on_time, 0.001);
    }
}

void Laser::update_state() {
    if (laser_area != nullptr) {
        laser_area->set_deferred("monitoring", active);
    }

    if (laser_sprite != nullptr) {
        laser_sprite->set_visible(true);

        if (active) {
            laser_sprite->play("active");
        } else {
            laser_sprite->play("inactive");
        }
    }
}

void Laser::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (!timed_mode) {
        return;
    }

    timer_left -= delta;

    if (timer_left > 0.0) {
        return;
    }

    if (active) {
        set_active(false);
        timer_left = std::max(off_time, 0.001);
    } else {
        set_active(true);
        timer_left = std::max(on_time, 0.001);
    }
}
void Laser::_on_laser_body_entered(Node2D *body) {
    if (body == nullptr || !active) {
        return;
    }

    if (body->is_in_group(StringName("player"))) {
        if (body->has_method("respawn")) {
            body->call("respawn");
        }
    }
}
