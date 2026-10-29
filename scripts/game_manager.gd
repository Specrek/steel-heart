extends Node

const SETTINGS_PATH = "user://settings.cfg"
var max_energy = 150.0
var energy = 180.0
var checkpoint_energy = 180.0
var has_double_jump = false
var has_flight = false
var has_gun = false
var intro_watched = false
var checkpoint_position = Vector2.ZERO
var collected_items = []
var master_volume = 100.0
var resolution_index = 0
var fullscreen_enabled = false
var vsync_enabled = true
var destroyed_enemies = []
var checkpoint_destroyed_enemies = []

var checkpoint_has_double_jump = false
var checkpoint_has_flight = false
var checkpoint_has_gun = false
var checkpoint_collected_items = []

var player
	
func apply_player_modules():
	if not player:
		return

	if has_gun:
		player.set_skin("gun")
	elif has_flight:
		player.set_skin("flight")
	elif has_double_jump:
		player.set_skin("double_jump")
	else:
		player.set_skin("base")

func save_settings():
	var config = ConfigFile.new()

	config.set_value("audio", "master_volume", master_volume)

	config.set_value("video", "resolution_index", resolution_index)
	config.set_value("video", "fullscreen_enabled", fullscreen_enabled)
	config.set_value("video", "vsync_enabled", vsync_enabled)

	var err = config.save(SETTINGS_PATH)
	if err != OK:
		print("Failed to save settings: ", err)

func load_settings():
	var config = ConfigFile.new()
	var err = config.load(SETTINGS_PATH)

	if err != OK:
		reset_settings_to_default()
		apply_audio_settings()
		apply_video_settings()
		return

	master_volume = config.get_value("audio", "master_volume", 100.0)

	resolution_index = config.get_value("video", "resolution_index", 0)
	fullscreen_enabled = config.get_value("video", "fullscreen_enabled", false)
	vsync_enabled = config.get_value("video", "vsync_enabled", true)

	apply_audio_settings()
	apply_video_settings()

func reset_settings_to_default():
	master_volume = 100.0
	resolution_index = 0
	fullscreen_enabled = false
	vsync_enabled = true

func reset_run():
	intro_watched = false
	energy = max_energy
	checkpoint_energy = max_energy
	has_double_jump = false
	has_flight = false
	has_gun = false
	collected_items.clear()
	destroyed_enemies.clear()
	checkpoint_position = Vector2.ZERO
	checkpoint_has_double_jump = false
	checkpoint_has_flight = false
	checkpoint_has_gun = false
	checkpoint_collected_items.clear()
	checkpoint_destroyed_enemies.clear()
	
func apply_video_settings():
	if fullscreen_enabled:
		DisplayServer.window_set_mode(DisplayServer.WINDOW_MODE_FULLSCREEN)
	else:
		DisplayServer.window_set_mode(DisplayServer.WINDOW_MODE_WINDOWED)

		match resolution_index:
			0:
				DisplayServer.window_set_size(Vector2i(1280, 720))
			1:
				DisplayServer.window_set_size(Vector2i(1600, 900))
			2:
				DisplayServer.window_set_size(Vector2i(1920, 1080))

		center_window()

	if vsync_enabled:
		DisplayServer.window_set_vsync_mode(DisplayServer.VSYNC_ENABLED)
	else:
		DisplayServer.window_set_vsync_mode(DisplayServer.VSYNC_DISABLED)

func center_window():
	var screen_size = DisplayServer.screen_get_size()
	var window_size = DisplayServer.window_get_size()
	var new_position = (screen_size - window_size) / 2.0
	DisplayServer.window_set_position(Vector2i(int(new_position.x), int(new_position.y)))
	DisplayServer.window_set_position(Vector2i(new_position))

func apply_audio_settings():
	if master_volume <= 0:
		AudioServer.set_bus_volume_db(0, -80)
	else:
		AudioServer.set_bus_volume_db(0, linear_to_db(master_volume / 100.0))

func set_checkpoint(pos: Vector2):
	checkpoint_position = pos
	checkpoint_energy = energy
	checkpoint_has_double_jump = has_double_jump
	checkpoint_has_flight = has_flight
	checkpoint_has_gun = has_gun
	checkpoint_collected_items = collected_items.duplicate()
	checkpoint_destroyed_enemies = destroyed_enemies.duplicate()
	
func restore_checkpoint_state():
	energy = checkpoint_energy
	has_double_jump = checkpoint_has_double_jump
	has_flight = checkpoint_has_flight
	has_gun = checkpoint_has_gun
	collected_items = checkpoint_collected_items.duplicate()
	destroyed_enemies = checkpoint_destroyed_enemies.duplicate()
	apply_player_modules()

func spend_energy(amount: float):
	energy = max(energy - amount, 0.0)

func restore_energy(amount: float):
	energy = min(energy + amount, max_energy)

func unlock_double_jump():
	has_double_jump = true
	if player:
		player.install_module("double_jump")
		
func unlock_flight():
	has_flight = true
	if player:
		player.install_module("flight")
		
func unlock_gun():
	has_gun = true
	if player:
		player.install_module("gun")
		
	
