
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/sprite2d.hpp>
#include <godot_cpp/classes/collision_shape2d.hpp>
#include <godot_cpp/classes/canvas_item.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    class GlassBox : public Area2D {
        GDCLASS(GlassBox, Area2D);

    private:
        String item_id = "";

        bool player_in_range = false;
        bool opened = false;

        Area2D* battery = nullptr;
        Sprite2D* box_sprite = nullptr;
        CollisionShape2D* collision_shape = nullptr;

        CanvasItem* hint_background = nullptr;
        CanvasItem* hint_label = nullptr;

        void show_hint(bool value);

        void _on_body_entered(Node* body);
        void _on_body_exited(Node* body);

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        void _process(double delta) override;

        void set_item_id(const String& value);
        String get_item_id() const;

        void open_box();
    };

}
