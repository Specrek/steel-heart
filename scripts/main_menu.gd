extends Control


func _ready():
	Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	GameManager.load_settings()
	GameManager.apply_audio_settings()
	GameManager.apply_video_settings()

func _on_start_button_pressed():
	GameManager.reset_run()
	get_tree().change_scene_to_file("res://scenes/game.tscn")


func _on_settings_button_pressed():
	get_tree().change_scene_to_file("res://scenes/settings_menu.tscn")


func _on_quit_button_pressed():
	get_tree().quit()
