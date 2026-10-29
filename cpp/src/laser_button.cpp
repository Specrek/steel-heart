
#include "laser_button.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/string_name.hpp>

using namespace godot;

void LaserButton::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_item_id", "value"),
        &LaserButton::set_item_id
    );
    ClassDB::bind_method(
        D_METHOD("get_item_id"),
        &LaserButton::get_item_id
    );

    ClassDB::bind_method(
        D_METHOD("set_target_laser_path", "value"),
        &LaserButton::set_target_laser_path
    );
    ClassDB::bind_method(
        D_METHOD("get_target_laser_path"),
        &LaserButton::get_target_laser_path
    );

    ClassDB::bind_method(
        D_METHOD("activate_button"),
        &LaserButton::activate_button
    );
    ClassDB::bind_method(
        D_METHOD("apply_default_state"),
        &LaserButton::apply_default_state
    );
    ClassDB::bind_method(
        D_METHOD("apply_activated_state"),
        &LaserButton::apply_activated_state
    );

    ClassDB::bind_method(
        D_METHOD("_on_interaction_area_body_entered", "body"),
        &LaserButton::_on_interaction_area_body_entered
    );
    ClassDB::bind_method(
        D_METHOD("_on_interaction_area_body_exited", "body"),
        &LaserButton::_on_interaction_area_body_exited
    );
    ClassDB::bind_method(
        D_METHOD("_on_button_animation_finished"),
        &LaserButton::_on_button_animation_finished
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "item_id"),
        "set_item_id", "get_item_id"
    );

    ADD_PROPERTY(
        PropertyInfo(
            Variant::NODE_PATH,
            "target_laser_path"
        ),
        "set_target_laser_path",
        "get_target_laser_path"
    );
}

void LaserButton::set_item_id(const String &value) {
    item_id = value;
}

String LaserButton::get_item_id() const {
    return item_id;
}

void LaserButton::set_target_laser_path(const NodePath &value) {
    target_laser_path = value;
}

NodePath LaserButton::get_target_laser_path() const {
    return target_laser_path;
}

void LaserButton::show_hint(bool value) {
    if (hint_background != nullptr) {
        hint_background->set_visible(value);
    }

    if (hint_label != nullptr) {
        hint_label->set_visible(value);
    }
}

void LaserButton::disable_target_laser() {
    if (target_laser_path.is_empty()) {
        return;
    }

    Node *laser = get_node_or_null(target_laser_path);

    if (laser != nullptr && laser->has_method("set_active")) {
        laser->call("set_active", false);
    }
}

void LaserButton::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    button_sprite = Object::cast_to<AnimatedSprite2D>(
        get_node_or_null(NodePath("ButtonSprite"))
    );

    hint_background = Object::cast_to<CanvasItem>(
        get_node_or_null(NodePath("NinePatchRect"))
    );

    hint_label = Object::cast_to<CanvasItem>(
        get_node_or_null(NodePath("Label"))
    );

    interaction_area = Object::cast_to<Area2D>(
        get_node_or_null(NodePath("InteractionArea"))
    );

    show_hint(false);

    if (interaction_area != nullptr) {
        interaction_area->connect(
            "body_entered",
            Callable(
                this,
                "_on_interaction_area_body_entered"
            )
        );

        interaction_area->connect(
            "body_exited",
            Callable(
                this,
                "_on_interaction_area_body_exited"
            )
        );
    }

    if (button_sprite != nullptr) {
        button_sprite->connect(
            "animation_finished",
            Callable(
                this,
                "_on_button_animation_finished"
            )
        );
    }

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr && !item_id.is_empty()) {
        Array collected = manager->get("collected_items");

        if (collected.has(item_id)) {
            apply_activated_state();
            return;
        }
    }

    apply_default_state();
}

void LaserButton::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    if (phase == PHASE_WAIT_PLAYER) {
        if (activation_player == nullptr ||
            get_tree()->get_first_node_in_group("player") != activation_player) {
            activation_player = nullptr;
            disable_target_laser();
            start_button_animation();
            return;
        }

        if (bool(activation_player->get("can_move"))) {
            activation_player = nullptr;
            disable_target_laser();
            start_button_animation();
        }

        return;
    }

    if (phase != PHASE_IDLE) {
        return;
    }

    if (player_in_range && !activated &&
        Input::get_singleton()->is_action_just_pressed("interact")) {
        Node *manager =
            get_node_or_null(NodePath("/root/GameManager"));

        if (manager != nullptr && !item_id.is_empty()) {
            Array collected = manager->get("collected_items");

            if (!collected.has(item_id)) {
                collected.append(item_id);
                manager->set("collected_items", collected);
            }
        }

        activate_button();
    }
}

void LaserButton::activate_button() {
    if (activated) {
        return;
    }

    activated = true;
    show_hint(false);

    Node *sound = get_node_or_null(NodePath("PressSound"));

    if (sound != nullptr) {
        sound->call("play");
    }

    Node *player = get_tree()->get_first_node_in_group("player");

    if (player != nullptr &&
        player->has_method("play_button_press_animation")) {
        activation_player = player;
        phase = PHASE_WAIT_PLAYER;

        player->call("play_button_press_animation");
    } else {
        disable_target_laser();
        start_button_animation();
    }
}

void LaserButton::start_button_animation() {
    phase = PHASE_IDLE;

    if (button_sprite == nullptr) {
        return;
    }

    Ref<SpriteFrames> frames = button_sprite->get_sprite_frames();

    if (frames.is_valid() && frames->has_animation("press")) {
        phase = PHASE_WAIT_BUTTON;
        button_sprite->play("press");
    }
}

void LaserButton::_on_button_animation_finished() {
    if (phase != PHASE_WAIT_BUTTON) {
        return;
    }

    if (button_sprite != nullptr) {
        button_sprite->pause();
    }

    phase = PHASE_IDLE;
}

void LaserButton::apply_default_state() {
    activated = false;
    phase = PHASE_IDLE;
    activation_player = nullptr;

    if (button_sprite == nullptr) {
        return;
    }

    Ref<SpriteFrames> frames = button_sprite->get_sprite_frames();

    if (frames.is_valid() && frames->has_animation("press")) {
        button_sprite->play("press");
        button_sprite->set_frame(0);
        button_sprite->pause();
    }
}

void LaserButton::apply_activated_state() {
    activated = true;
    phase = PHASE_IDLE;
    activation_player = nullptr;
    show_hint(false);

    disable_target_laser();

    if (button_sprite == nullptr) {
        return;
    }

    Ref<SpriteFrames> frames = button_sprite->get_sprite_frames();

    if (frames.is_valid() && frames->has_animation("press")) {
        button_sprite->play("press");

        int last_frame = frames->get_frame_count("press") - 1;

        if (last_frame >= 0) {
            button_sprite->set_frame(last_frame);
        }

        button_sprite->pause();
    }
}

void LaserButton::_on_interaction_area_body_entered(Node *body) {
    if (body == nullptr) {
        return;
    }

    if (body->get_name() == StringName("Player") && !activated) {
        player_in_range = true;
        show_hint(true);
    }
}

void LaserButton::_on_interaction_area_body_exited(Node *body) {
    if (body == nullptr) {
        return;
    }

    if (body->get_name() == StringName("Player")) {
        player_in_range = false;
        show_hint(false);
    }
}
