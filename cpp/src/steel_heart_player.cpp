#include "steel_heart_player.h"

#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/sprite_frames.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/vector2.hpp>

#include <algorithm>
#include <cmath>

using namespace godot;

void SteelHeartPlayer::_bind_methods() {
    ClassDB::bind_method(D_METHOD("set_bullet_scene", "scene"), &SteelHeartPlayer::set_bullet_scene);
    ClassDB::bind_method(D_METHOD("get_bullet_scene"), &SteelHeartPlayer::get_bullet_scene);
    ADD_PROPERTY(PropertyInfo(Variant::OBJECT, "bullet_scene", PROPERTY_HINT_RESOURCE_TYPE, "PackedScene"),
                 "set_bullet_scene", "get_bullet_scene");

    ClassDB::bind_method(D_METHOD("set_can_move", "value"), &SteelHeartPlayer::set_can_move);
    ClassDB::bind_method(D_METHOD("get_can_move"), &SteelHeartPlayer::get_can_move);
    ADD_PROPERTY(PropertyInfo(Variant::BOOL, "can_move"),
                 "set_can_move", "get_can_move");

    ClassDB::bind_method(D_METHOD("get_current_state"), &SteelHeartPlayer::get_current_state);
    ClassDB::bind_method(D_METHOD("set_skin", "state"), &SteelHeartPlayer::set_skin);
    ClassDB::bind_method(D_METHOD("install_module", "state"), &SteelHeartPlayer::install_module);
    ClassDB::bind_method(D_METHOD("play_core_pickup_animation", "pickup_type"),
                         &SteelHeartPlayer::play_core_pickup_animation);
    ClassDB::bind_method(D_METHOD("play_button_press_animation"),
                         &SteelHeartPlayer::play_button_press_animation);
    ClassDB::bind_method(D_METHOD("shoot_bullet"), &SteelHeartPlayer::shoot_bullet);
    ClassDB::bind_method(D_METHOD("respawn"), &SteelHeartPlayer::respawn);
    ClassDB::bind_method(D_METHOD("_deferred_reload_scene"), &SteelHeartPlayer::_deferred_reload_scene);
    ClassDB::bind_method(D_METHOD("_on_sprite_animation_finished"),
                         &SteelHeartPlayer::_on_sprite_animation_finished);
}

void SteelHeartPlayer::set_bullet_scene(const Ref<PackedScene> &scene) { bullet_scene = scene; }
Ref<PackedScene> SteelHeartPlayer::get_bullet_scene() const { return bullet_scene; }
void SteelHeartPlayer::set_can_move(bool value) { can_move = value; }
bool SteelHeartPlayer::get_can_move() const { return can_move; }
String SteelHeartPlayer::get_current_state() const { return current_state; }

Node *SteelHeartPlayer::get_game_manager() const {
    return get_node_or_null(NodePath("/root/GameManager"));
}

bool SteelHeartPlayer::manager_flag(const StringName &name) const {
    Node *manager = get_game_manager();
    return manager != nullptr && bool(manager->get(name));
}

double SteelHeartPlayer::manager_energy() const {
    Node *manager = get_game_manager();
    return manager != nullptr ? double(manager->get("energy")) : 0.0;
}

bool SteelHeartPlayer::has_animation(const StringName &name) const {
    if (sprite == nullptr) return false;
    Ref<SpriteFrames> frames = sprite->get_sprite_frames();
    return frames.is_valid() && frames->has_animation(name);
}

void SteelHeartPlayer::play_animation_if_changed(const StringName &name) {
    if (sprite && has_animation(name) && sprite->get_animation() != name) {
        sprite->play(name);
    }
}

void SteelHeartPlayer::play_sound(Node *sound) {
    if (sound && sound->has_method("play")) sound->call("play");
}

void SteelHeartPlayer::stop_sound(Node *sound) {
    if (sound && sound->has_method("stop") && bool(sound->get("playing"))) {
        sound->call("stop");
    }
}

void SteelHeartPlayer::update_walk_sound(double direction) {
    if (!walk_sound) return;
    if (is_on_floor() && direction != 0.0 && can_move) {
        if (!bool(walk_sound->get("playing"))) play_sound(walk_sound);
    } else {
        stop_sound(walk_sound);
    }
}

void SteelHeartPlayer::update_animation(double direction) {
    if (!sprite || pending_action != ACTION_NONE) return;
    if (shoot_anim_timer > 0.0) {
        StringName name = "shoot";
        if (direction != 0.0 && is_on_floor()) name = "run_shoot";
        play_animation_if_changed(name);
        return;
    }
    Vector2 velocity = get_velocity();
    if (!is_on_floor()) {
        if (velocity.y < 0.0) play_animation_if_changed("jump");
        else if (velocity.y > 0.0) play_animation_if_changed("fall");
    } else {
        play_animation_if_changed(direction != 0.0 ? StringName("run") : StringName("idle"));
    }
}

void SteelHeartPlayer::update_energy_label() {
    if (energy_label != nullptr && get_game_manager() != nullptr) {
        energy_label->set_text(String("Energy: ") + String::num(manager_energy(), 2));
    }
}

void SteelHeartPlayer::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) return;
    add_to_group("player");

    sprite = Object::cast_to<AnimatedSprite2D>(get_node_or_null(NodePath("AnimatedSprite2D")));
    shoot_point = Object::cast_to<Node2D>(get_node_or_null(NodePath("ShootPoint")));
    camera = Object::cast_to<Camera2D>(get_node_or_null(NodePath("Camera2D")));
    energy_label = Object::cast_to<Label>(get_node_or_null(NodePath("../CanvasLayer/EnergyLabel")));
    walk_sound = get_node_or_null(NodePath("WalkSound"));
    shoot_sound = get_node_or_null(NodePath("ShootSound"));
    fall_sound = get_node_or_null(NodePath("FallSound"));

    if (sprite && !sprite->is_connected("animation_finished", Callable(this, "_on_sprite_animation_finished"))) {
        sprite->connect("animation_finished", Callable(this, "_on_sprite_animation_finished"));
    }

    if (shoot_point) shoot_point_start_x = std::abs(shoot_point->get_position().x);

    Node *manager = get_game_manager();
    if (manager) {
        manager->set("player", this);
        Vector2 cp = manager->get("checkpoint_position");
        if (cp == Vector2(0, 0)) {
            manager->call("set_checkpoint", get_global_position());
        } else {
            set_global_position(cp);
        }
        manager->call("apply_player_modules");
    } else {
        set_skin("base");
    }

    if (sprite && has_animation("idle")) sprite->play("idle");
    if (camera) camera->reset_smoothing();
    update_energy_label();
}

void SteelHeartPlayer::set_skin(const String &state) {
    current_state = state;
    if (!sprite) return;

    String path;
    if (state == "base") path = "res://player_base.tres";
    else if (state == "double_jump") path = "res://player_double_jump.tres";
    else if (state == "flight") path = "res://player_flight.tres";
    else if (state == "gun") path = "res://player_gun.tres";
    else return;

    // ResourceLoader returns Ref<Resource>; the AnimatedSprite2D property
    // accepts the derived SpriteFrames resource through the Variant bridge.
    Ref<Resource> frames = ResourceLoader::get_singleton()->load(path);
    if (frames.is_valid()) sprite->set("sprite_frames", frames);
}

void SteelHeartPlayer::begin_action(Action action, const StringName &animation, double fallback_seconds) {
    can_move = false;
    stop_sound(walk_sound);
    set_velocity(Vector2(0, 0));
    pending_action = action;
    waiting_animation = animation;
    action_fallback_timer = -1.0;
    if (!animation.is_empty() && has_animation(animation)) {
        sprite->play(animation);
    } else {
        action_fallback_timer = fallback_seconds;
    }
}

void SteelHeartPlayer::finish_action() {
    Action finished = pending_action;
    pending_action = ACTION_NONE;
    waiting_animation = StringName();
    action_fallback_timer = -1.0;
    if (finished == ACTION_INSTALL_MODULE) set_skin(pending_skin);
    pending_skin = "";
    if (sprite && has_animation("idle")) sprite->play("idle");
    can_move = true;
}

void SteelHeartPlayer::_on_sprite_animation_finished() {
    if (pending_action != ACTION_NONE && sprite &&
        sprite->get_animation() == waiting_animation) {
        finish_action();
    }
}

void SteelHeartPlayer::_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint()) return;
    if (pending_action != ACTION_NONE && action_fallback_timer >= 0.0) {
        action_fallback_timer -= delta;
        if (action_fallback_timer <= 0.0) finish_action();
    }
}

void SteelHeartPlayer::install_module(const String &state) {
    if (pending_action != ACTION_NONE) return;
    StringName animation;
    if (state == "double_jump") animation = "install_double_jump";
    else if (state == "flight") animation = "install_flight";
    else if (state == "gun") animation = "install_gun";
    pending_skin = state;
    begin_action(ACTION_INSTALL_MODULE, animation, 0.5);
}

void SteelHeartPlayer::play_core_pickup_animation(const String &pickup_type) {
    if (pending_action != ACTION_NONE) return;
    StringName animation;
    if (pickup_type == "floor_core") animation = "pickup_floor_core";
    else if (pickup_type == "box_core") animation = "pickup_box_core";
    begin_action(ACTION_PICKUP_CORE, animation, 0.4);
}

void SteelHeartPlayer::play_button_press_animation() {
    if (pending_action != ACTION_NONE) return;
    begin_action(ACTION_PRESS_BUTTON, StringName("press_button"), 0.4);
}

void SteelHeartPlayer::shoot_bullet() {
    if (!manager_flag("has_gun") || bullet_scene.is_null()) return;
    if (!get_parent() || !shoot_point) return;

    Node *bullet = bullet_scene->instantiate();
    if (!bullet) return;
    get_parent()->add_child(bullet);

    int shoot_direction = (sprite && sprite->is_flipped_h()) ? -1 : 1;
    bullet->set("direction", shoot_direction);

    Node2D *bullet_2d = Object::cast_to<Node2D>(bullet);
    if (bullet_2d) bullet_2d->set_global_position(shoot_point->get_global_position());

    play_sound(shoot_sound);
    shoot_anim_timer = SHOOT_ANIMATION_TIME;
}

void SteelHeartPlayer::respawn() {
    if (respawning) return;
    respawning = true;
    Node *manager = get_game_manager();
    if (manager) manager->call("restore_checkpoint_state");
    call_deferred("_deferred_reload_scene");
}

void SteelHeartPlayer::_deferred_reload_scene() {
    if (get_tree()) get_tree()->reload_current_scene();
}

void SteelHeartPlayer::_physics_process(double delta) {
    if (Engine::get_singleton()->is_editor_hint() || respawning) return;

    if (!can_move) {
        stop_sound(walk_sound);
        move_and_slide();
        return;
    }

    Input *input = Input::get_singleton();
    double direction = input->get_axis("ui_left", "ui_right");
    bool shoot = input->is_action_just_pressed("shoot");
    update_walk_sound(direction);

    if (shoot && shoot_cooldown_timer <= 0.0) {
        shoot_bullet();
        shoot_cooldown_timer = SHOOT_COOLDOWN;
    }

    max_jumps = manager_flag("has_double_jump") ? 2 : 1;
    if (sprite) {
        if (direction < 0) {
            sprite->set_flip_h(true);
            if (shoot_point) {
                Vector2 pos = shoot_point->get_position();
                pos.x = -shoot_point_start_x;
                shoot_point->set_position(pos);
            }
        } else if (direction > 0) {
            sprite->set_flip_h(false);
            if (shoot_point) {
                Vector2 pos = shoot_point->get_position();
                pos.x = shoot_point_start_x;
                shoot_point->set_position(pos);
            }
        }
    }

    update_animation(direction);
    shoot_anim_timer = std::max(shoot_anim_timer - delta, 0.0);
    shoot_cooldown_timer = std::max(shoot_cooldown_timer - delta, 0.0);

    bool jump = input->is_action_just_pressed("ui_accept");
    bool jump_released = input->is_action_just_released("ui_accept");
    bool flight_pressed = input->is_action_pressed("flight");
    Vector2 velocity = get_velocity();

    if (is_on_floor()) {
        coyote_timer = COYOTE_TIME;
        jump_count = 0;
        is_flying = false;
        flight_time_left = FLIGHT_TIME;
    } else {
        if (!is_flying) velocity.y += GRAVITY * delta;
        coyote_timer = std::max(coyote_timer - delta, 0.0);
    }

    if (!is_on_floor()) max_fall_speed = std::max(max_fall_speed, double(velocity.y));
    if (jump) jump_buffer_timer = JUMP_BUFFER_TIME;
    else jump_buffer_timer = std::max(jump_buffer_timer - delta, 0.0);

    if (jump_buffer_timer > 0.0) {
        if (coyote_timer > 0.0) {
            velocity.y = JUMP_VELOCITY;
            jump_count = 1;
            coyote_timer = 0.0;
            jump_buffer_timer = 0.0;
        } else if (jump_count > 0 && jump_count < max_jumps) {
            velocity.y = JUMP_VELOCITY;
            jump_count++;
            jump_buffer_timer = 0.0;
        }
    }

    if (jump_released && velocity.y < 0.0) velocity.y *= JUMP_CUT_MULTIPLIER;

    if (manager_flag("has_flight") && !is_on_floor()) {
        if (jump_count > 0 && flight_pressed && flight_time_left > 0.0) {
            is_flying = true;
            velocity.y = FLIGHT_SPEED;
            flight_time_left -= delta;
        } else {
            is_flying = false;
        }
    }

    if (direction != 0.0) {
        double target = direction * SPEED;
        velocity.x = (velocity.x < target)
            ? std::min(velocity.x + ACCELERATION, target)
            : std::max(velocity.x - ACCELERATION, target);
    } else {
        velocity.x = (velocity.x < 0.0)
            ? std::min(velocity.x + FRICTION, 0.0)
            : std::max(velocity.x - FRICTION, 0.0);
    }

    bool was_on_floor_before_move = is_on_floor();
    set_velocity(velocity);
    move_and_slide();

    // Landing detection must happen after move_and_slide(), not before it.
    if (!was_on_floor_before_move && is_on_floor()) {
        if (max_fall_speed >= FALL_SOUND_MIN_SPEED) play_sound(fall_sound);
        max_fall_speed = 0.0;
    }

    Node *manager = get_game_manager();
    if (manager) {
        manager->call("spend_energy", delta);
        if (manager_energy() <= 0.0) {
            respawn();
            return;
        }
    }
    if (get_global_position().y > FALL_DEATH_Y) {
        respawn();
        return;
    }
    update_energy_label();
}
