extends Control

var opened_from_pause = false

@onready var volume_slider = $CenterContainer/VBoxContainer/VolumeSlider
@onready var music_slider = $CenterContainer/VBoxContainer/MusicSlider
@onready var sfx_slider = $CenterContainer/VBoxContainer/SFXSlider
@onready var resolution_option = $CenterContainer/VBoxContainer/ResolutionOption
@onready var fullscreen_toggle = $CenterContainer/VBoxContainer/FullscreenToggle
@onready var vsync_toggle = $CenterContainer/VBoxContainer/VSyncToggle

func _ready():
	Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	resolution_option.clear()
	resolution_option.add_item("1280x720")
	resolution_option.add_item("1600x900")
	resolution_option.add_item("1920x1080")

	load_current_settings()
	process_mode = Node.PROCESS_MODE_ALWAYS

func load_current_settings():
	volume_slider.value = GameManager.master_volume
	music_slider.value = GameManager.music_volume
	sfx_slider.value = GameManager.sfx_volume
	resolution_option.select(GameManager.resolution_index)
	fullscreen_toggle.button_pressed = GameManager.fullscreen_enabled
	vsync_toggle.button_pressed = GameManager.vsync_enabled

func _on_apply_button_pressed():
	GameManager.master_volume = volume_slider.value
	GameManager.music_volume = music_slider.value
	GameManager.sfx_volume = sfx_slider.value
	GameManager.resolution_index = resolution_option.selected
	GameManager.fullscreen_enabled = fullscreen_toggle.button_pressed
	GameManager.vsync_enabled = vsync_toggle.button_pressed

	GameManager.apply_audio_settings()
	GameManager.apply_video_settings()
	GameManager.save_settings()

func _on_reset_button_pressed():
	GameManager.reset_settings_to_default()
	load_current_settings()
	GameManager.apply_audio_settings()
	GameManager.apply_video_settings()
	GameManager.save_settings()

func _on_back_button_pressed():
	if opened_from_pause:
		visible = false
		get_parent().get_node("CenterContainer/VBoxContainer").visible = true
		opened_from_pause = false
	else:
		get_tree().change_scene_to_file("res://scenes/main_menu.tscn")
