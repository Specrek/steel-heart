
#pragma once

#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/variant/string.hpp>

namespace godot {

    class ModulePickup : public Area2D {
        GDCLASS(ModulePickup, Area2D);

    private:
        String item_id = "";
        String module_type = "double_jump";

        bool picked = false;

        void _on_body_entered(Node2D* body);

    protected:
        static void _bind_methods();

    public:
        void _ready() override;

        void set_item_id(const String& value);
        String get_item_id() const;

        void set_module_type(const String& value);
        String get_module_type() const;
    };

}
