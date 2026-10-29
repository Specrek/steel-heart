extends Area2D

@export var energy_amount = 10.0
@export var item_id = ""
@export_enum("floor_core", "box_core") var pickup_type = "floor_core"

var picked = false

func _ready():
	if item_id != "" and item_id in GameManager.collected_items:
		queue_free()

func _on_body_entered(body):
	if picked:
		return

	if body.name == "Player":
		picked = true

		set_deferred("monitoring", false)
		visible = false

		GameManager.restore_energy(energy_amount)

		if item_id != "" and item_id not in GameManager.collected_items:
			GameManager.collected_items.append(item_id)

		if body.has_method("play_core_pickup_animation"):
			await body.play_core_pickup_animation(pickup_type)

		queue_free()
