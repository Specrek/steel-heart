extends Area2D

@export var speed = 700.0
var direction = 1

func _process(delta):
	global_position.x += direction * speed * delta

func _ready():
	$AnimatedSprite2D.play("bullet")
	await get_tree().create_timer(2.0).timeout
	queue_free()

func _on_body_entered(body):
	if body.name == "Player":
		return

	if body.is_in_group("enemy"):
		if body.has_method("die"):
			body.die()
		queue_free()
		return

	queue_free()

func _on_area_entered(area):
	if area.is_in_group("enemy"):
		if area.has_method("die"):
			area.die()
		queue_free()
		return
