extends Node2D

@export var active := true
@export var timed_mode := false
@export var on_time := 1.5
@export var off_time := 1.0

@onready var laser_area = $LaserArea
@onready var laser_sprite = $LaserArea/LaserSprite

func _ready():
	update_state()

	if timed_mode:
		blink_loop()

func update_state():
	laser_area.monitoring = active

	if active:
		laser_sprite.visible = true
		laser_sprite.play("active")
	else:
		laser_sprite.visible = true
		laser_sprite.play("inactive")

func set_active(value: bool):
	active = value
	update_state()

func blink_loop():
	while timed_mode:
		set_active(true)
		await get_tree().create_timer(on_time, false).timeout

		set_active(false)
		await get_tree().create_timer(off_time, false).timeout
