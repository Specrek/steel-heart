extends Area2D
@export var item_id = ""
var player_in_range = false
var opened = false




func _ready():
	if item_id != "" and item_id in GameManager.collected_items:
		queue_free()
	$Battery.visible = true
	$Battery.monitoring = false
	$NinePatchRect.visible = false
	$NinePatchRect/HintLabel.visible = false

func _process(_delta):
	if player_in_range and not opened and Input.is_action_just_pressed("interact"):
		open_box()

func open_box():
	opened = true
	$Sprite2D.visible = false
	$CollisionShape2D.disabled = true
	var battery = get_node_or_null("Battery")
	if battery:
		battery.visible = true
		battery.monitoring = true
	if item_id != "" and item_id not in GameManager.collected_items:
		GameManager.collected_items.append(item_id)
	$NinePatchRect.visible = false
	$NinePatchRect/HintLabel.visible = false

func _on_body_entered(body):
	if body.name == "Player":
		player_in_range = true
		if not opened:
			$NinePatchRect/HintLabel.visible = true
			$NinePatchRect.visible = true

func _on_body_exited(body):
	if body.name == "Player":
		player_in_range = false
		$NinePatchRect/HintLabel.visible = false
		$NinePatchRect.visible = false
