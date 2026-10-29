#pragma once

#include <godot_cpp/classes/area2d.hpp>

namespace godot {

	class Battery : public Area2D {
		GDCLASS(Battery, Area2D);

	private:
		double energy_amount = 10.0;
		String item_id = "";
		String pickup_type = "floor_core";

		bool picked = false;

	protected:
		static void _bind_methods();

	public:
		Battery();
		~Battery();

		void _ready() override;

		void set_energy_amount(double p_amount);
		double get_energy_amount() const;

		void set_item_id(const String& p_id);
		String get_item_id() const;

		void set_pickup_type(const String& p_type);
		String get_pickup_type() const;

		void _on_body_entered(Node* body);
	};

}