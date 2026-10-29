extends Area2D

@export var inactive_texture: Texture2D
@export var active_texture: Texture2D

var player_in_range = false
var activated = false

@onready var sprite = $Sprite2D
@onready var hint_panel = $HintPanel
@onready var hint_label = $HintPanel/HintLabel

func _ready():
	hint_panel.visible = false

	if GameManager.checkpoint_position == global_position:
		activated = true

	update_visual()

func _process(_delta):
	if player_in_range and Input.is_action_just_pressed("interact"):
		activate_checkpoint()

func activate_checkpoint():
	activated = true
	GameManager.set_checkpoint(global_position)
	update_visual()

	show_hint("Сохранено")

	await get_tree().create_timer(0.8).timeout

	if player_in_range:
		show_hint("Чекпоинт (Press E)")

func update_visual():
	if activated:
		if active_texture:
			sprite.texture = active_texture
	else:
		if inactive_texture:
			sprite.texture = inactive_texture

func show_hint(text: String):
	hint_label.text = text
	hint_panel.visible = true

	await get_tree().process_frame

	hint_panel.reset_size()
	hint_panel.position.x = -hint_panel.size.x / 2

func hide_hint():
	hint_panel.visible = false

func _on_body_entered(body):
	if body.name == "Player":
		player_in_range = true

		if activated:
			show_hint("Сохранено")
		else:
			show_hint("Чекпоинт (Press E)")

func _on_body_exited(body):
	if body.name == "Player":
		player_in_range = false
		hide_hint()
