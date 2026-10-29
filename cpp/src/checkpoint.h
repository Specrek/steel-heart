
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/texture2d.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    class Checkpoint : public Area2D {
        GDCLASS(Checkpoint, Area2D);

    private:
        Ref<Texture2D> inactive_texture;
        Ref<Texture2D> active_texture;

        bool player_in_range = false;
        bool activated = false;

        double saved_hint_timer = -1.0;
        bool recenter_hint = false;

        Sprite2D* sprite = nullptr;
        Control* hint_panel = nullptr;
        Label* hint_label = nullptr;

        void _on_body_entered(Node2D* body);
        void _on_body_exited(Node2D* body);

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        void _process(double delta) override;

        void set_inactive_texture(const Ref<Texture2D>& value);
        Ref<Texture2D> get_inactive_texture() const;

        void set_active_texture(const Ref<Texture2D>& value);
        Ref<Texture2D> get_active_texture() const;

        void activate_checkpoint();
        void update_visual();

        void show_hint(const String& message);
        void hide_hint();
    };

}
