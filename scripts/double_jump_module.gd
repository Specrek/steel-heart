extends Area2D

@export var item_id = ""

func _ready():
	if item_id != "" and item_id in GameManager.collected_items:
		queue_free()

func _on_body_entered(body):
	if body.name == "Player":
		GameManager.unlock_double_jump()

		if item_id != "" and item_id not in GameManager.collected_items:
			GameManager.collected_items.append(item_id)

		queue_free()
