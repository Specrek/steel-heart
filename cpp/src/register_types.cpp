#include "register_types.h"

#include "enemy_bullet.h"
#include "test_node.h"
#include "battery.h"
#include "player_bullet.h"
#include "turret.h"
#include "laser.h"
#include "laser_button.h"
#include "glass_box.h"
#include "checkpoint.h"
#include "module_pickup.h"
#include "steel_heart_game_manager.h"
#include "steel_heart_player.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

using namespace godot;

void initialize_steel_heart_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}

	GDREGISTER_CLASS(TestNode);
	GDREGISTER_CLASS(Battery);
	GDREGISTER_CLASS(PlayerBullet);
	GDREGISTER_CLASS(EnemyBullet);
	GDREGISTER_CLASS(Turret);
	GDREGISTER_CLASS(Laser);
	GDREGISTER_CLASS(LaserButton);
	GDREGISTER_CLASS(GlassBox);
	GDREGISTER_CLASS(Checkpoint);
	GDREGISTER_CLASS(ModulePickup);
	GDREGISTER_CLASS(SteelHeartGameManager);
	GDREGISTER_CLASS(SteelHeartPlayer);
}

void uninitialize_steel_heart_module(ModuleInitializationLevel p_level) {
	if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
		return;
	}
}

extern "C" {

GDExtensionBool GDE_EXPORT steel_heart_library_init(
	GDExtensionInterfaceGetProcAddress p_get_proc_address,
	GDExtensionClassLibraryPtr p_library,
	GDExtensionInitialization *r_initialization
) {
	GDExtensionBinding::InitObject init_obj(
		p_get_proc_address,
		p_library,
		r_initialization
	);

	init_obj.register_initializer(initialize_steel_heart_module);
	init_obj.register_terminator(uninitialize_steel_heart_module);

	init_obj.set_minimum_library_initialization_level(
		MODULE_INITIALIZATION_LEVEL_SCENE
	);

	return init_obj.init();
}

}