#include "steel_heart_game_manager.h"

#include <godot_cpp/classes/audio_server.hpp>
#include <godot_cpp/classes/config_file.hpp>
#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/vector2i.hpp>

#include <algorithm>
#include <cmath>

using namespace godot;

// Register a property as a visible C++ member of the autoload scene.
#define REGISTER_PROPERTY(name, variant_type)                                      \
    ClassDB::bind_method(D_METHOD("set_" #name, "value"),                       \
                         &SteelHeartGameManager::set_##name);                     \
    ClassDB::bind_method(D_METHOD("get_" #name),                                \
                         &SteelHeartGameManager::get_##name);                     \
    ADD_PROPERTY(PropertyInfo(variant_type, #name), "set_" #name, "get_" #name)

void SteelHeartGameManager::_bind_methods() {
    REGISTER_PROPERTY(max_energy, Variant::FLOAT);
    REGISTER_PROPERTY(energy, Variant::FLOAT);
    REGISTER_PROPERTY(checkpoint_energy, Variant::FLOAT);
    REGISTER_PROPERTY(has_double_jump, Variant::BOOL);
    REGISTER_PROPERTY(has_flight, Variant::BOOL);
    REGISTER_PROPERTY(has_gun, Variant::BOOL);
    REGISTER_PROPERTY(intro_watched, Variant::BOOL);
    REGISTER_PROPERTY(checkpoint_position, Variant::VECTOR2);
    REGISTER_PROPERTY(collected_items, Variant::ARRAY);
    REGISTER_PROPERTY(destroyed_enemies, Variant::ARRAY);
    REGISTER_PROPERTY(checkpoint_destroyed_enemies, Variant::ARRAY);
    REGISTER_PROPERTY(checkpoint_has_double_jump, Variant::BOOL);
    REGISTER_PROPERTY(checkpoint_has_flight, Variant::BOOL);
    REGISTER_PROPERTY(checkpoint_has_gun, Variant::BOOL);
    REGISTER_PROPERTY(checkpoint_collected_items, Variant::ARRAY);
    REGISTER_PROPERTY(master_volume, Variant::FLOAT);
    REGISTER_PROPERTY(music_volume, Variant::FLOAT);
    REGISTER_PROPERTY(sfx_volume, Variant::FLOAT);
    REGISTER_PROPERTY(resolution_index, Variant::INT);
    REGISTER_PROPERTY(fullscreen_enabled, Variant::BOOL);
    REGISTER_PROPERTY(vsync_enabled, Variant::BOOL);
    REGISTER_PROPERTY(player, Variant::OBJECT);

    ClassDB::bind_method(D_METHOD("apply_player_modules"),
                         &SteelHeartGameManager::apply_player_modules);
    ClassDB::bind_method(D_METHOD("save_settings"),
                         &SteelHeartGameManager::save_settings);
    ClassDB::bind_method(D_METHOD("load_settings"),
                         &SteelHeartGameManager::load_settings);
    ClassDB::bind_method(D_METHOD("reset_settings_to_default"),
                         &SteelHeartGameManager::reset_settings_to_default);
    ClassDB::bind_method(D_METHOD("reset_run"),
                         &SteelHeartGameManager::reset_run);
    ClassDB::bind_method(D_METHOD("apply_video_settings"),
                         &SteelHeartGameManager::apply_video_settings);
    ClassDB::bind_method(D_METHOD("center_window"),
                         &SteelHeartGameManager::center_window);
    ClassDB::bind_method(D_METHOD("apply_audio_settings"),
                         &SteelHeartGameManager::apply_audio_settings);
    ClassDB::bind_method(D_METHOD("set_checkpoint", "pos"),
                         &SteelHeartGameManager::set_checkpoint);
    ClassDB::bind_method(D_METHOD("restore_checkpoint_state"),
                         &SteelHeartGameManager::restore_checkpoint_state);
    ClassDB::bind_method(D_METHOD("spend_energy", "amount"),
                         &SteelHeartGameManager::spend_energy);
    ClassDB::bind_method(D_METHOD("restore_energy", "amount"),
                         &SteelHeartGameManager::restore_energy);
    ClassDB::bind_method(D_METHOD("unlock_double_jump"),
                         &SteelHeartGameManager::unlock_double_jump);
    ClassDB::bind_method(D_METHOD("unlock_flight"),
                         &SteelHeartGameManager::unlock_flight);
    ClassDB::bind_method(D_METHOD("unlock_gun"),
                         &SteelHeartGameManager::unlock_gun);
}

#undef REGISTER_PROPERTY

#define DEFINE_PROPERTY(type, name)                             \
    void SteelHeartGameManager::set_##name(type value) {         \
        name = value;                                            \
    }                                                            \
    type SteelHeartGameManager::get_##name() const {             \
        return name;                                             \
    }

DEFINE_PROPERTY(double, max_energy)
DEFINE_PROPERTY(double, energy)
DEFINE_PROPERTY(double, checkpoint_energy)
DEFINE_PROPERTY(bool, has_double_jump)
DEFINE_PROPERTY(bool, has_flight)
DEFINE_PROPERTY(bool, has_gun)
DEFINE_PROPERTY(bool, intro_watched)
DEFINE_PROPERTY(Vector2, checkpoint_position)
DEFINE_PROPERTY(bool, checkpoint_has_double_jump)
DEFINE_PROPERTY(bool, checkpoint_has_flight)
DEFINE_PROPERTY(bool, checkpoint_has_gun)
DEFINE_PROPERTY(double, master_volume)
DEFINE_PROPERTY(double, music_volume)
DEFINE_PROPERTY(double, sfx_volume)
DEFINE_PROPERTY(int, resolution_index)
DEFINE_PROPERTY(bool, fullscreen_enabled)
DEFINE_PROPERTY(bool, vsync_enabled)

#undef DEFINE_PROPERTY

void SteelHeartGameManager::set_collected_items(const Array &value) {
    collected_items = value;
}
Array SteelHeartGameManager::get_collected_items() const {
    return collected_items;
}
void SteelHeartGameManager::set_destroyed_enemies(const Array &value) {
    destroyed_enemies = value;
}
Array SteelHeartGameManager::get_destroyed_enemies() const {
    return destroyed_enemies;
}
void SteelHeartGameManager::set_checkpoint_destroyed_enemies(const Array &value) {
    checkpoint_destroyed_enemies = value;
}
Array SteelHeartGameManager::get_checkpoint_destroyed_enemies() const {
    return checkpoint_destroyed_enemies;
}
void SteelHeartGameManager::set_checkpoint_collected_items(const Array &value) {
    checkpoint_collected_items = value;
}
Array SteelHeartGameManager::get_checkpoint_collected_items() const {
    return checkpoint_collected_items;
}

void SteelHeartGameManager::set_player(Node *value) {
    // Keep the original GDScript assignment GameManager.player = self working.
    assigned_player = value;
}

Node *SteelHeartGameManager::get_player() const {
    if (!is_inside_tree()) {
        return nullptr;
    }
    // Never dereference a potentially freed player after reload_current_scene().
    // Player nodes in Steel Heart belong to the group "player".
    SceneTree *tree = get_tree();
    if (tree == nullptr) {
        return nullptr;
    }
    Node *current_player = tree->get_first_node_in_group("player");
    return current_player;
}

void SteelHeartGameManager::apply_player_modules() {
    Node *current_player = get_player();
    if (current_player == nullptr || !current_player->has_method("set_skin")) {
        return;
    }

    if (has_gun) {
        current_player->call("set_skin", "gun");
    } else if (has_flight) {
        current_player->call("set_skin", "flight");
    } else if (has_double_jump) {
        current_player->call("set_skin", "double_jump");
    } else {
        current_player->call("set_skin", "base");
    }
}

void SteelHeartGameManager::reset_run() {
    intro_watched = false;
    energy = max_energy;
    checkpoint_energy = max_energy;
    has_double_jump = false;
    has_flight = false;
    has_gun = false;
    collected_items.clear();
    destroyed_enemies.clear();
    checkpoint_position = Vector2(0, 0);
    checkpoint_has_double_jump = false;
    checkpoint_has_flight = false;
    checkpoint_has_gun = false;
    checkpoint_collected_items.clear();
    checkpoint_destroyed_enemies.clear();
}

void SteelHeartGameManager::set_checkpoint(Vector2 pos) {
    checkpoint_position = pos;
    checkpoint_energy = energy;
    checkpoint_has_double_jump = has_double_jump;
    checkpoint_has_flight = has_flight;
    checkpoint_has_gun = has_gun;
    // duplicate(): snapshot of the arrays, not a shared reference.
    checkpoint_collected_items = collected_items.duplicate();
    checkpoint_destroyed_enemies = destroyed_enemies.duplicate();
}

void SteelHeartGameManager::restore_checkpoint_state() {
    energy = checkpoint_energy;
    has_double_jump = checkpoint_has_double_jump;
    has_flight = checkpoint_has_flight;
    has_gun = checkpoint_has_gun;
    collected_items = checkpoint_collected_items.duplicate();
    destroyed_enemies = checkpoint_destroyed_enemies.duplicate();
    apply_player_modules();
}

void SteelHeartGameManager::spend_energy(double amount) {
    energy = std::max(energy - amount, 0.0);
}

void SteelHeartGameManager::restore_energy(double amount) {
    energy = std::min(energy + amount, max_energy);
}

void SteelHeartGameManager::unlock_double_jump() {
    has_double_jump = true;
    Node *current_player = get_player();
    if (current_player != nullptr && current_player->has_method("install_module")) {
        current_player->call("install_module", "double_jump");
    }
}

void SteelHeartGameManager::unlock_flight() {
    has_flight = true;
    Node *current_player = get_player();
    if (current_player != nullptr && current_player->has_method("install_module")) {
        current_player->call("install_module", "flight");
    }
}

void SteelHeartGameManager::unlock_gun() {
    has_gun = true;
    Node *current_player = get_player();
    if (current_player != nullptr && current_player->has_method("install_module")) {
        current_player->call("install_module", "gun");
    }
}

void SteelHeartGameManager::reset_settings_to_default() {
    master_volume = 100.0;
    music_volume = 100.0;
    sfx_volume = 100.0;
    resolution_index = 0;
    fullscreen_enabled = false;
    vsync_enabled = true;
}

void SteelHeartGameManager::save_settings() {
    Ref<ConfigFile> config;
    config.instantiate();
    config->set_value("audio", "master_volume", master_volume);
    config->set_value("audio", "music_volume", music_volume);
    config->set_value("audio", "sfx_volume", sfx_volume);
    config->set_value("video", "resolution_index", resolution_index);
    config->set_value("video", "fullscreen_enabled", fullscreen_enabled);
    config->set_value("video", "vsync_enabled", vsync_enabled);

    Error err = config->save("user://settings.cfg");
    if (err != OK) {
        UtilityFunctions::printerr("Failed to save settings: ", int(err));
    }
}

void SteelHeartGameManager::load_settings() {
    Ref<ConfigFile> config;
    config.instantiate();
    Error err = config->load("user://settings.cfg");

    if (err != OK) {
        reset_settings_to_default();
        apply_audio_settings();
        apply_video_settings();
        return;
    }

    master_volume = double(config->get_value("audio", "master_volume", 100.0));
    music_volume = double(config->get_value("audio", "music_volume", 100.0));
    sfx_volume = double(config->get_value("audio", "sfx_volume", 100.0));
    resolution_index = int(config->get_value("video", "resolution_index", 0));
    fullscreen_enabled = bool(config->get_value("video", "fullscreen_enabled", false));
    vsync_enabled = bool(config->get_value("video", "vsync_enabled", true));

    apply_audio_settings();
    apply_video_settings();
}

void SteelHeartGameManager::apply_audio_settings() {
    AudioServer *audio = AudioServer::get_singleton();

    if (audio == nullptr) {
        return;
    }

    auto apply_volume = [audio](const StringName &bus, double volume) {
        int index = audio->get_bus_index(bus);

        if (index < 0) {
            return;
        }

        volume = std::clamp(volume, 0.0, 100.0);

        float volume_db = volume <= 0.0
            ? -80.0f
            : static_cast<float>(20.0 * std::log10(volume / 100.0));

        audio->set_bus_volume_db(index, volume_db);
        audio->set_bus_mute(index, volume <= 0.0);
    };

    apply_volume("Master", master_volume);
    apply_volume("Music", music_volume);
    apply_volume("SFX", sfx_volume);
}

void SteelHeartGameManager::apply_video_settings() {
    DisplayServer *display = DisplayServer::get_singleton();
    if (display == nullptr) {
        return;
    }

    if (fullscreen_enabled) {
        display->window_set_mode(DisplayServer::WINDOW_MODE_FULLSCREEN);
    } else {
        display->window_set_mode(DisplayServer::WINDOW_MODE_WINDOWED);
        switch (resolution_index) {
            case 0: display->window_set_size(Vector2i(1280, 720)); break;
            case 1: display->window_set_size(Vector2i(1600, 900)); break;
            case 2: display->window_set_size(Vector2i(1920, 1080)); break;
            default: break;
        }
        center_window();
    }

    display->window_set_vsync_mode(
        vsync_enabled ? DisplayServer::VSYNC_ENABLED : DisplayServer::VSYNC_DISABLED
    );
}

void SteelHeartGameManager::center_window() {
    DisplayServer *display = DisplayServer::get_singleton();
    if (display == nullptr) {
        return;
    }
    Vector2i screen_size = display->screen_get_size();
    Vector2i window_size = display->window_get_size();
    display->window_set_position(Vector2i(
        (screen_size.x - window_size.x) / 2,
        (screen_size.y - window_size.y) / 2
    ));
}
