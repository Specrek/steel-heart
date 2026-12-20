extends CanvasLayer

var is_open = false

func _ready():
	Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	visible = false
	process_mode = Node.PROCESS_MODE_ALWAYS
	$SettingsMenu.visible = false

func _on_settings_button_pressed():
	$CenterContainer/VBoxContainer.visible = false
	$SettingsMenu.visible = true
	$SettingsMenu.opened_from_pause = true

func _unhandled_input(event):
	if event.is_action_pressed("ui_cancel"):
		if $RestartConfirmation.visible or $MainMenuConfirmation.visible:
			return
		elif $SettingsMenu.visible:
			$SettingsMenu._on_back_button_pressed()
		elif is_open:
			close()
		else:
			open()

		get_viewport().set_input_as_handled()

func open():
	Input.set_mouse_mode(Input.MOUSE_MODE_VISIBLE)
	$SettingsMenu.visible = false
	$CenterContainer/VBoxContainer.visible = true
	visible = true
	get_tree().paused = true
	is_open = true

func close():
	Input.set_mouse_mode(Input.MOUSE_MODE_HIDDEN)
	$SettingsMenu.visible = false
	$CenterContainer/VBoxContainer.visible = true
	$RestartConfirmation.hide()
	$MainMenuConfirmation.hide()
	visible = false
	get_tree().paused = false
	is_open = false

func _on_resume_button_pressed():
	close()

func _on_restart_run_button_pressed():
	$RestartConfirmation.popup_centered()

func _on_main_menu_button_pressed():
	$MainMenuConfirmation.popup_centered()

func _on_restart_confirmed():
	get_tree().paused = false
	GameManager.reset_run()
	get_tree().reload_current_scene()

func _on_main_menu_confirmed():
	get_tree().paused = false
	get_tree().change_scene_to_file("res://scenes/main_menu.tscn")

func _on_respawn_button_pressed():
	get_tree().paused = false

	var player = get_parent().get_node("Player")
	player.respawn()
	visible = false
	is_open = false
