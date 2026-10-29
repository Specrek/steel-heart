
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/utility_functions.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/array.hpp>

#include "battery.h"

#include <godot_cpp/core/class_db.hpp>

using namespace godot;

Battery::Battery() {
}

Battery::~Battery() {
}

void Battery::_bind_methods() {


	ClassDB::bind_method(
		D_METHOD("_on_body_entered", "body"),
		&Battery::_on_body_entered
	);
	ClassDB::bind_method(
		D_METHOD("set_energy_amount", "amount"),
		&Battery::set_energy_amount
	);

	ClassDB::bind_method(
		D_METHOD("get_energy_amount"),
		&Battery::get_energy_amount
	);

	ClassDB::bind_method(
		D_METHOD("set_item_id", "id"),
		&Battery::set_item_id
	);

	ClassDB::bind_method(
		D_METHOD("get_item_id"),
		&Battery::get_item_id
	);

	ClassDB::bind_method(
		D_METHOD("set_pickup_type", "type"),
		&Battery::set_pickup_type
	);

	ClassDB::bind_method(
		D_METHOD("get_pickup_type"),
		&Battery::get_pickup_type
	);
	ADD_PROPERTY(
	PropertyInfo(Variant::FLOAT, "energy_amount"),
	"set_energy_amount",
	"get_energy_amount"

	);

	ADD_PROPERTY(
		PropertyInfo(Variant::STRING, "item_id"),
		"set_item_id",
		"get_item_id"
	);

	ADD_PROPERTY(
		PropertyInfo(
			Variant::STRING,
			"pickup_type",
			PROPERTY_HINT_ENUM,
			"floor_core,box_core"
		),
		"set_pickup_type",
		"get_pickup_type"
	);

	
}

void Battery::set_energy_amount(double p_amount) {
	energy_amount = p_amount;
}

double Battery::get_energy_amount() const {
	return energy_amount;
}

void Battery::set_item_id(const String &p_id) {
	item_id = p_id;
}

String Battery::get_item_id() const {
	return item_id;
}

void Battery::set_pickup_type(const String &p_type) {
	pickup_type = p_type;
}

String Battery::get_pickup_type() const {
	return pickup_type;
}

void Battery::_ready() {
	Node *game_manager = get_node_or_null(NodePath("/root/GameManager"));

	if (game_manager != nullptr && !item_id.is_empty()) {
		Array collected_items = game_manager->get("collected_items");

		if (collected_items.has(item_id)) {
			queue_free();
			return;
		}
	}

	connect(
		"body_entered",
		Callable(this, "_on_body_entered")
	);
}

void Battery::_on_body_entered(Node *body) {
	if (body == nullptr) {
		return;
	}

	if (picked) {
		return;
	}

	String player_name = "Player";

	if (body->get_name() == player_name) {
		picked = true;

		set_visible(false);
		set_deferred("monitoring", false);
		Node *game_manager = get_node_or_null(NodePath("/root/GameManager"));

		if (game_manager != nullptr) {
			game_manager->call("restore_energy", energy_amount);
			if (!item_id.is_empty()) {
				Array collected_items = game_manager->get("collected_items");

				if (!collected_items.has(item_id)) {
					collected_items.append(item_id);
					game_manager->set("collected_items", collected_items);
				}
			}
		}
		body->call("play_core_pickup_animation", pickup_type);

		UtilityFunctions::print("Battery picked");

		queue_free();
	}
}


