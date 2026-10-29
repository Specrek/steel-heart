#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/vector2.hpp>

namespace godot {

// Class name intentionally differs from autoload name "GameManager".
class SteelHeartGameManager : public Node {
    GDCLASS(SteelHeartGameManager, Node);

private:
    double max_energy = 150.0;
    double energy = 180.0;
    double checkpoint_energy = 180.0;

    bool has_double_jump = false;
    bool has_flight = false;
    bool has_gun = false;
    bool intro_watched = false;

    Vector2 checkpoint_position = Vector2(0, 0);
    Array collected_items;
    Array destroyed_enemies;
    Array checkpoint_destroyed_enemies;

    bool checkpoint_has_double_jump = false;
    bool checkpoint_has_flight = false;
    bool checkpoint_has_gun = false;
    Array checkpoint_collected_items;

    double master_volume = 100.0;
    int resolution_index = 0;
    bool fullscreen_enabled = false;
    bool vsync_enabled = true;

    // This is assigned by Player.gd in _ready(). Look up a living player
    // via the "player" group before using it after a scene reload.
    Node *assigned_player = nullptr;

protected:
    static void _bind_methods();

public:
    void set_max_energy(double value);
    double get_max_energy() const;
    void set_energy(double value);
    double get_energy() const;
    void set_checkpoint_energy(double value);
    double get_checkpoint_energy() const;

    void set_has_double_jump(bool value);
    bool get_has_double_jump() const;
    void set_has_flight(bool value);
    bool get_has_flight() const;
    void set_has_gun(bool value);
    bool get_has_gun() const;
    void set_intro_watched(bool value);
    bool get_intro_watched() const;

    void set_checkpoint_position(Vector2 value);
    Vector2 get_checkpoint_position() const;

    void set_collected_items(const Array &value);
    Array get_collected_items() const;
    void set_destroyed_enemies(const Array &value);
    Array get_destroyed_enemies() const;
    void set_checkpoint_destroyed_enemies(const Array &value);
    Array get_checkpoint_destroyed_enemies() const;
    void set_checkpoint_collected_items(const Array &value);
    Array get_checkpoint_collected_items() const;

    void set_checkpoint_has_double_jump(bool value);
    bool get_checkpoint_has_double_jump() const;
    void set_checkpoint_has_flight(bool value);
    bool get_checkpoint_has_flight() const;
    void set_checkpoint_has_gun(bool value);
    bool get_checkpoint_has_gun() const;

    void set_master_volume(double value);
    double get_master_volume() const;
    void set_resolution_index(int value);
    int get_resolution_index() const;
    void set_fullscreen_enabled(bool value);
    bool get_fullscreen_enabled() const;
    void set_vsync_enabled(bool value);
    bool get_vsync_enabled() const;

    void set_player(Node *value);
    Node *get_player() const;

    void apply_player_modules();
    void save_settings();
    void load_settings();
    void reset_settings_to_default();
    void reset_run();
    void apply_video_settings();
    void center_window();
    void apply_audio_settings();
    void set_checkpoint(Vector2 pos);
    void restore_checkpoint_state();
    void spend_energy(double amount);
    void restore_energy(double amount);
    void unlock_double_jump();
    void unlock_flight();
    void unlock_gun();
};

} // namespace godot
