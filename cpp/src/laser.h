
#pragma once

#include <godot_cpp/classes/node2d.hpp>
#include <godot_cpp/classes/area2d.hpp>
#include <godot_cpp/classes/animated_sprite2d.hpp>

namespace godot {

    class Laser : public Node2D {
        GDCLASS(Laser, Node2D);

    private:
        bool active = true;
        bool timed_mode = false;

        double on_time = 1.5;
        double off_time = 1.0;
        double timer_left = 0.0;

        Area2D* laser_area = nullptr;
        AnimatedSprite2D* laser_sprite = nullptr;

    protected:
        static void _bind_methods();

    public:
        void _on_laser_body_entered(Node2D* body);
        void _ready() override;
        void _process(double delta) override;

        void set_active(bool value);
        bool get_active() const;

        void set_timed_mode(bool value);
        bool get_timed_mode() const;

        void set_on_time(double value);
        double get_on_time() const;

        void set_off_time(double value);
        double get_off_time() const;

        void update_state();
    };

}
