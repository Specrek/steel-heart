extends Area2D

@export var speed = 600.0
var direction = 1

func _process(delta):
	global_position.x += direction * speed * delta

func _ready():
	$AnimatedSprite2D.play("bullet")
	await get_tree().create_timer(2.0).timeout
	queue_free()

func _on_body_entered(body):
	if body.name == "Player":
		body.respawn()
		queue_free()
		return

	queue_free()
