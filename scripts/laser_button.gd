extends Node2D

@export var item_id = ""
@export var target_laser_path: NodePath

var player_in_range = false
var activated = false

@onready var button_sprite = $ButtonSprite
@onready var hint_background = $NinePatchRect
@onready var hint_label = $Label

func _ready():
	hint_background.visible = false
	hint_label.visible = false

	if item_id != "" and item_id in GameManager.collected_items:
		apply_activated_state()
	else:
		apply_default_state()

func _process(_delta):
	if player_in_range and not activated and Input.is_action_just_pressed("interact"):
		if item_id != "" and item_id not in GameManager.collected_items:
			GameManager.collected_items.append(item_id)

		activate_button()

func activate_button():
	activated = true
	hint_background.visible = false
	hint_label.visible = false
	if has_node("PressSound"):
		$PressSound.play()

	var player = get_tree().get_first_node_in_group("player")

	if player and player.has_method("play_button_press_animation"):
		await player.play_button_press_animation()

	var laser = get_node_or_null(target_laser_path)
	if laser:
		laser.set_active(false)

	if button_sprite.sprite_frames.has_animation("press"):
		button_sprite.play("press")
		await button_sprite.animation_finished
		button_sprite.pause()

func apply_default_state():
	activated = false

	if button_sprite.sprite_frames.has_animation("press"):
		button_sprite.play("press")
		button_sprite.frame = 0
		button_sprite.pause()

func apply_activated_state():
	activated = true

	hint_background.visible = false
	hint_label.visible = false

	var laser = get_node_or_null(target_laser_path)
	if laser:
		laser.set_active(false)

	if button_sprite.sprite_frames.has_animation("press"):
		button_sprite.play("press")
		button_sprite.frame = button_sprite.sprite_frames.get_frame_count("press") - 1
		button_sprite.pause()

func _on_interaction_area_body_entered(body):
	if body.name == "Player" and not activated:
		player_in_range = true
		hint_background.visible = true
		hint_label.visible = true

func _on_interaction_area_body_exited(body):
	if body.name == "Player":
		player_in_range = false
		hint_background.visible = false
		hint_label.visible = false
