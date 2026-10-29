
#include "glass_box.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string_name.hpp>

using namespace godot;

// Регистрация методов и свойств

void GlassBox::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_item_id", "value"),
        &GlassBox::set_item_id
    );

    ClassDB::bind_method(
        D_METHOD("get_item_id"),
        &GlassBox::get_item_id
    );

    ClassDB::bind_method(
        D_METHOD("open_box"),
        &GlassBox::open_box
    );

    ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &GlassBox::_on_body_entered
    );

    ClassDB::bind_method(
        D_METHOD("_on_body_exited", "body"),
        &GlassBox::_on_body_exited
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "item_id"),
        "set_item_id",
        "get_item_id"
    );
}

// Item ID

void GlassBox::set_item_id(const String &value) {
    item_id = value;
}

String GlassBox::get_item_id() const {
    return item_id;
}

// Подсказка взаимодействия

void GlassBox::show_hint(bool value) {
    if (hint_background != nullptr) {
        hint_background->set_visible(value);
    }

    if (hint_label != nullptr) {
        hint_label->set_visible(value);
    }
}

// Инициализация коробки

void GlassBox::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    battery = Object::cast_to<Area2D>(
        get_node_or_null(NodePath("Battery"))
    );

    box_sprite = Object::cast_to<Sprite2D>(
        get_node_or_null(NodePath("Sprite2D"))
    );

    collision_shape = Object::cast_to<CollisionShape2D>(
        get_node_or_null(NodePath("CollisionShape2D"))
    );

    hint_background = Object::cast_to<CanvasItem>(
        get_node_or_null(NodePath("NinePatchRect"))
    );

    hint_label = Object::cast_to<CanvasItem>(
        get_node_or_null(NodePath("NinePatchRect/HintLabel"))
    );

    // Проверяем, открывалась ли коробка ранее

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr && !item_id.is_empty()) {
        Array collected = manager->get("collected_items");

        if (collected.has(item_id)) {
            queue_free();
            return;
        }
    }

    // Начальное состояние

    if (battery != nullptr) {
        battery->set_visible(true);
        battery->set_monitoring(false);
    }

    show_hint(false);

    // Подключаем сигналы входа и выхода игрока

    connect(
        "body_entered",
        Callable(this, "_on_body_entered")
    );

    connect(
        "body_exited",
        Callable(this, "_on_body_exited")
    );
}

// Обработка ввода

void GlassBox::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (player_in_range && !opened &&
        Input::get_singleton()->is_action_just_pressed("interact")) {
        open_box();
    }
}

// Открытие коробки

void GlassBox::open_box() {
    if (opened) {
        return;
    }

    opened = true;

    // Скрываем коробку

    if (box_sprite != nullptr) {
        box_sprite->set_visible(false);
    }

    if (collision_shape != nullptr) {
        collision_shape->set_deferred("disabled", true);
    }

    // Активируем батарею

    if (battery != nullptr) {
        battery->set_visible(true);
        battery->set_deferred("monitoring", true);
    }

    // Сохраняем открытие коробки

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr && !item_id.is_empty()) {
        Array collected = manager->get("collected_items");

        if (!collected.has(item_id)) {
            collected.append(item_id);
            manager->set("collected_items", collected);
        }
    }

    show_hint(false);
}

// Игрок подошёл

void GlassBox::_on_body_entered(Node *body) {
    if (body == nullptr) {
        return;
    }

    if (body->get_name() == StringName("Player")) {
        player_in_range = true;

        if (!opened) {
            show_hint(true);
        }
    }
}

// Игрок отошёл

void GlassBox::_on_body_exited(Node *body) {
    if (body == nullptr) {
        return;
    }

    if (body->get_name() == StringName("Player")) {
        player_in_range = false;
        show_hint(false);
    }
}
