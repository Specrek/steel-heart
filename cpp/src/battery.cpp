#include "battery.h"

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/callable.hpp>
#include <godot_cpp/variant/char_string.hpp>
#include <godot_cpp/variant/node_path.hpp>
#include <godot_cpp/variant/string_name.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include <iomanip>
#include <sstream>
#include <string>

using namespace godot;

namespace {
/// Читает три поля из текстового описания.
/// @param text Входная строка.
/// @param id Выходной идентификатор.
/// @param energy Выходное значение энергии.
/// @param pickup Выходной тип подбора.
/// @return Успех чтения полей и ключевого слова.
bool ReadBatteryFields(const String &text, std::string &id, double &energy,
                       std::string &pickup) {
  std::istringstream input(text.utf8().get_data());
  std::string type;
  return static_cast<bool>(input >> type >> std::quoted(id) >> energy >>
                           std::quoted(pickup)) && type == "Battery";
}
}  // namespace

void Battery::_bind_methods() {
  BindPickupMethods();
  BindIdentityMethods();
  BindDescriptionMethods();
  BindProperties();
}

void Battery::BindPickupMethods() {
  ClassDB::bind_method(D_METHOD("_on_body_entered", "body"),
                       &Battery::_on_body_entered);
  ClassDB::bind_method(D_METHOD("set_energy_amount", "amount"),
                       &Battery::set_energy_amount);
  ClassDB::bind_method(D_METHOD("get_energy_amount"),
                       &Battery::get_energy_amount);
}

void Battery::BindIdentityMethods() {
  ClassDB::bind_method(D_METHOD("set_item_id", "id"), &Battery::set_item_id);
  ClassDB::bind_method(D_METHOD("get_item_id"), &Battery::get_item_id);
  ClassDB::bind_method(D_METHOD("set_pickup_type", "type"),
                       &Battery::set_pickup_type);
  ClassDB::bind_method(D_METHOD("get_pickup_type"), &Battery::get_pickup_type);
}

void Battery::BindDescriptionMethods() {
  ClassDB::bind_method(D_METHOD("set_description", "description"),
                       &Battery::set_description);
  ClassDB::bind_method(D_METHOD("get_description"), &Battery::get_description);
  ClassDB::bind_method(D_METHOD("configure_from_description", "text"),
                       &Battery::configure_from_description);
}

void Battery::BindProperties() {
  ADD_PROPERTY(PropertyInfo(Variant::FLOAT, "energy_amount"),
               "set_energy_amount", "get_energy_amount");
  ADD_PROPERTY(PropertyInfo(Variant::STRING, "item_id"),
               "set_item_id", "get_item_id");
  ADD_PROPERTY(PropertyInfo(Variant::STRING, "pickup_type", PROPERTY_HINT_ENUM,
                            "floor_core,box_core"),
               "set_pickup_type", "get_pickup_type");
  ADD_PROPERTY(PropertyInfo(Variant::STRING, "description"),
               "set_description", "get_description");
}

void Battery::set_energy_amount(double p_amount) { energy_amount = p_amount; }
double Battery::get_energy_amount() const { return energy_amount; }
void Battery::set_item_id(const String &p_id) { item_id = p_id; }
String Battery::get_item_id() const { return item_id; }
void Battery::set_pickup_type(const String &p_type) { pickup_type = p_type; }
String Battery::get_pickup_type() const { return pickup_type; }
void Battery::set_description(const String &p_description) {
  description = p_description;
}
String Battery::get_description() const { return description; }

bool Battery::configure_from_description(const String &text) {
  std::string id, pickup;
  double energy = 0.0;
  if (!ReadBatteryFields(text, id, energy, pickup)) return false;
  set_item_id(String::utf8(id.c_str()));
  set_energy_amount(energy);
  set_pickup_type(String::utf8(pickup.c_str()));
  return true;
}

Node *Battery::GetGameManager() {
  return get_node_or_null(NodePath("/root/GameManager"));
}

bool Battery::IsCollected(Node *manager) const {
  if (manager == nullptr || item_id.is_empty()) return false;
  Array collected = manager->get("collected_items");
  return collected.has(item_id);
}

bool Battery::CanPickUp(Node *body) const {
  return body != nullptr && !picked && body->get_name() == StringName("Player");
}

void Battery::DisablePickup() {
  picked = true;
  set_visible(false);
  set_deferred("monitoring", false);
}

void Battery::RememberPickup(Node *manager) const {
  if (item_id.is_empty()) return;
  Array collected = manager->get("collected_items");
  if (collected.has(item_id)) return;
  collected.append(item_id);
  manager->set("collected_items", collected);
}

void Battery::RestoreEnergy(Node *manager) const {
  if (manager == nullptr) return;
  manager->call("restore_energy", energy_amount);
  RememberPickup(manager);
}

void Battery::_ready() {
  if (!description.is_empty() && !configure_from_description(description)) {
    UtilityFunctions::push_warning(
        "Invalid Battery description; using scene properties.");
  }
  if (IsCollected(GetGameManager())) {
    queue_free();
    return;
  }
  connect("body_entered", Callable(this, "_on_body_entered"));
}

void Battery::_on_body_entered(Node *body) {
  if (!CanPickUp(body)) return;
  DisablePickup();
  RestoreEnergy(GetGameManager());
  body->call("play_core_pickup_animation", pickup_type);
  UtilityFunctions::print("Battery picked");
  queue_free();
}
