
#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>
#include <godot_cpp/classes/canvas_item.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    class LaserButton : public Node2D {
        GDCLASS(LaserButton, Node2D);

    private:
        String item_id = "";
        NodePath target_laser_path;

        bool player_in_range = false;
        bool activated = false;

        enum ActivationPhase {
            PHASE_IDLE,
            PHASE_WAIT_PLAYER,
            PHASE_WAIT_BUTTON
        };

        ActivationPhase phase = PHASE_IDLE;

        AnimatedSprite2D* button_sprite = nullptr;
        CanvasItem* hint_background = nullptr;
        CanvasItem* hint_label = nullptr;
        Area2D* interaction_area = nullptr;

        Node* activation_player = nullptr;

        void show_hint(bool value);
        void disable_target_laser();
        void start_button_animation();

        void _on_interaction_area_body_entered(Node* body);
        void _on_interaction_area_body_exited(Node* body);
        void _on_button_animation_finished();

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        void _process(double delta) override;

        void set_item_id(const String& value);
        String get_item_id() const;

        void set_target_laser_path(const NodePath& value);
        NodePath get_target_laser_path() const;

        void activate_button();
        void apply_default_state();
        void apply_activated_state();
    };

}
