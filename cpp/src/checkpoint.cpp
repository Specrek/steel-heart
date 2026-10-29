
#include "checkpoint.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/variant.hpp>

using namespace godot;

void Checkpoint::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_inactive_texture", "value"),
        &Checkpoint::set_inactive_texture
    );

    ClassDB::bind_method(
        D_METHOD("get_inactive_texture"),
        &Checkpoint::get_inactive_texture
    );

    ClassDB::bind_method(
        D_METHOD("set_active_texture", "value"),
        &Checkpoint::set_active_texture
    );

    ClassDB::bind_method(
        D_METHOD("get_active_texture"),
        &Checkpoint::get_active_texture
    );

    ClassDB::bind_method(
        D_METHOD("activate_checkpoint"),
        &Checkpoint::activate_checkpoint
    );

    ClassDB::bind_method(
        D_METHOD("update_visual"),
        &Checkpoint::update_visual
    );

    ClassDB::bind_method(
        D_METHOD("show_hint", "text"),
        &Checkpoint::show_hint
    );

    ClassDB::bind_method(
        D_METHOD("hide_hint"),
        &Checkpoint::hide_hint
    );

    ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &Checkpoint::_on_body_entered
    );

    ClassDB::bind_method(
        D_METHOD("_on_body_exited", "body"),
        &Checkpoint::_on_body_exited
    );

    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "inactive_texture",
            PROPERTY_HINT_RESOURCE_TYPE,
            "Texture2D"
        ),
        "set_inactive_texture",
        "get_inactive_texture"
    );

    ADD_PROPERTY(
        PropertyInfo(
            Variant::OBJECT,
            "active_texture",
            PROPERTY_HINT_RESOURCE_TYPE,
            "Texture2D"
        ),
        "set_active_texture",
        "get_active_texture"
    );
}

// Настройка текстур

void Checkpoint::set_inactive_texture(
    const Ref<Texture2D> &value
) {
    inactive_texture = value;

    if (sprite != nullptr) {
        update_visual();
    }
}

Ref<Texture2D> Checkpoint::get_inactive_texture() const {
    return inactive_texture;
}

void Checkpoint::set_active_texture(
    const Ref<Texture2D> &value
) {
    active_texture = value;

    if (sprite != nullptr) {
        update_visual();
    }
}

Ref<Texture2D> Checkpoint::get_active_texture() const {
    return active_texture;
}

// Инициализация

void Checkpoint::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    sprite = Object::cast_to<Sprite2D>(
        get_node_or_null(NodePath("Sprite2D"))
    );

    hint_panel = Object::cast_to<Control>(
        get_node_or_null(NodePath("HintPanel"))
    );

    hint_label = Object::cast_to<Label>(
        get_node_or_null(NodePath("HintPanel/HintLabel"))
    );

    hide_hint();

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr) {
        Variant saved_position =
            manager->get("checkpoint_position");

        if (saved_position.get_type() == Variant::VECTOR2) {
            Vector2 position = saved_position;

            if (position == get_global_position()) {
                activated = true;
            }
        }
    }

    update_visual();

    connect(
        "body_entered",
        Callable(this, "_on_body_entered")
    );

    connect(
        "body_exited",
        Callable(this, "_on_body_exited")
    );
}

// Проверка нажатия E и времени подсказки

void Checkpoint::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (recenter_hint && hint_panel != nullptr) {
        hint_panel->reset_size();

        Vector2 position = hint_panel->get_position();
        position.x = -hint_panel->get_size().x / 2.0;

        hint_panel->set_position(position);
        recenter_hint = false;
    }

    if (player_in_range &&
        Input::get_singleton()->is_action_just_pressed("interact")) {
        activate_checkpoint();
    }

    if (saved_hint_timer >= 0.0) {
        saved_hint_timer -= delta;

        if (saved_hint_timer < 0.0) {
            if (player_in_range) {
                show_hint(
                    String::utf8("Чекпоинт (Press E)")
                );
            }
        }
    }
}

// Активация чекпоинта

void Checkpoint::activate_checkpoint() {
    activated = true;

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr) {
        manager->call(
            "set_checkpoint",
            get_global_position()
        );
    }

    update_visual();

    show_hint(String::utf8("Сохранено"));

    saved_hint_timer = 0.8;
}

// Переключение внешнего вида

void Checkpoint::update_visual() {
    if (sprite == nullptr) {
        return;
    }

    if (activated) {
        if (active_texture.is_valid()) {
            sprite->set_texture(active_texture);
        }
    } else {
        if (inactive_texture.is_valid()) {
            sprite->set_texture(inactive_texture);
        }
    }
}

// Подсказка

void Checkpoint::show_hint(const String &message) {
    if (hint_label != nullptr) {
        hint_label->set_text(message);
    }

    if (hint_panel != nullptr) {
        hint_panel->set_visible(true);
        recenter_hint = true;
    }
}

void Checkpoint::hide_hint() {
    if (hint_panel != nullptr) {
        hint_panel->set_visible(false);
    }
}

// Вход игрока в зону

void Checkpoint::_on_body_entered(Node2D *body) {
    if (body == nullptr) {
        return;
    }

    if (body->get_name() == StringName("Player")) {
        player_in_range = true;

        if (activated) {
            show_hint(String::utf8("Сохранено"));
        } else {
            show_hint(
                String::utf8("Чекпоинт (Press E)")
            );
        }
    }
}

// Выход игрока из зоны

void Checkpoint::_on_body_exited(Node2D *body) {
    if (body == nullptr) {
        return;
    }

    if (body->get_name() == StringName("Player")) {
        player_in_range = false;
        hide_hint();
    }
}
