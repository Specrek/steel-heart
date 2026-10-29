
#include "module_pickup.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string_name.hpp>

using namespace godot;

void ModulePickup::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("set_item_id", "value"),
        &ModulePickup::set_item_id
    );

    ClassDB::bind_method(
        D_METHOD("get_item_id"),
        &ModulePickup::get_item_id
    );

    ClassDB::bind_method(
        D_METHOD("set_module_type", "value"),
        &ModulePickup::set_module_type
    );

    ClassDB::bind_method(
        D_METHOD("get_module_type"),
        &ModulePickup::get_module_type
    );

    ClassDB::bind_method(
        D_METHOD("_on_body_entered", "body"),
        &ModulePickup::_on_body_entered
    );

    ADD_PROPERTY(
        PropertyInfo(Variant::STRING, "item_id"),
        "set_item_id",
        "get_item_id"
    );

    ADD_PROPERTY(
        PropertyInfo(
            Variant::STRING,
            "module_type",
            PROPERTY_HINT_ENUM,
            "double_jump,flight,gun"
        ),
        "set_module_type",
        "get_module_type"
    );
}

void ModulePickup::set_item_id(const String &value) {
    item_id = value;
}

String ModulePickup::get_item_id() const {
    return item_id;
}

void ModulePickup::set_module_type(const String &value) {
    module_type = value;
}

String ModulePickup::get_module_type() const {
    return module_type;
}

void ModulePickup::_ready() {
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager != nullptr && !item_id.is_empty()) {
        Array collected = manager->get("collected_items");

        if (collected.has(item_id)) {
            queue_free();
            return;
        }
    }

    Callable callback(this, "_on_body_entered");

    if (!is_connected("body_entered", callback)) {
        connect("body_entered", callback);
    }
}

void ModulePickup::_on_body_entered(Node2D *body) {
    if (body == nullptr || picked) {
        return;
    }

    if (body->get_name() != StringName("Player")) {
        return;
    }

    Node *manager =
        get_node_or_null(NodePath("/root/GameManager"));

    if (manager == nullptr) {
        return;
    }

    StringName method_name;

    if (module_type == "double_jump") {
        method_name = StringName("unlock_double_jump");
    } else if (module_type == "flight") {
        method_name = StringName("unlock_flight");
    } else if (module_type == "gun") {
        method_name = StringName("unlock_gun");
    } else {
        return;
    }

    picked = true;

    manager->call(method_name);

    if (!item_id.is_empty()) {
        Array collected = manager->get("collected_items");

        if (!collected.has(item_id)) {
            collected.append(item_id);
            manager->set("collected_items", collected);
        }
    }

    set_deferred("monitoring", false);
    queue_free();
}
