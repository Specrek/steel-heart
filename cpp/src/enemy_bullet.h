
#pragma once

#include <godot_cpp/classes/area2d.hpp>

namespace godot {

    class EnemyBullet : public Area2D {
        GDCLASS(EnemyBullet, Area2D);

    private:
        double speed = 600.0;
        int direction = 1;
        double lifetime = 2.0;

    protected:
        static void _bind_methods();

    public:
        void _ready() override;
        void _process(double delta) override;

        void set_speed(double p_speed);
        double get_speed() const;

        void set_direction(int p_direction);
        int get_direction() const;

        void _on_body_entered(Node* body);
    };

}
