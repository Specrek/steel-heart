extends CanvasLayer

signal finished

@export var animation_name = "cutscene"

@onready var sprite = $AnimatedSprite2D

var is_playing = false

func _ready():
	visible = false
	process_mode = Node.PROCESS_MODE_ALWAYS

func play_cutscene():
	if is_playing:
		return

	if sprite.sprite_frames == null:
		print("Cutscene error: SpriteFrames is null")
		return

	if not sprite.sprite_frames.has_animation(animation_name):
		print("Cutscene error: animation not found: ", animation_name)
		return

	if sprite.sprite_frames.get_frame_count(animation_name) == 0:
		print("Cutscene error: animation has no frames: ", animation_name)
		return

	is_playing = true
	visible = true

	sprite.frame = 0
	sprite.play(animation_name)

	await sprite.animation_finished

	sprite.stop()
	visible = false
	is_playing = false

	finished.emit()
