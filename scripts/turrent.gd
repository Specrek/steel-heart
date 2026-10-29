extends Area2D

@export var enemy_id = ""
@export var bullet_scene: PackedScene
@export var shoot_direction := 1
@export var shoot_cooldown := 1.2
@export var detection_distance := 500.0

var player
var can_shoot = true
var is_dead = false
var is_shooting = false

@onready var animated_sprite = $AnimatedSprite2D
@onready var shoot_point_right = $ShootPointRight
@onready var shoot_point_left = $ShootPointLeft

func _ready():
	add_to_group("enemy")

	player = get_tree().get_first_node_in_group("player")
	update_direction()

	if enemy_id != "" and enemy_id in GameManager.destroyed_enemies:
		set_broken_state()
		return

	if animated_sprite.sprite_frames.has_animation("idle"):
		animated_sprite.play("idle")

func _physics_process(_delta):
	if is_dead:
		return

	if player == null:
		player = get_tree().get_first_node_in_group("player")
		return

	if can_see_player():
		shoot()

func get_current_shoot_point():
	if shoot_direction == -1:
		return shoot_point_left
	else:
		return shoot_point_right

func set_broken_state():
	is_dead = true
	can_shoot = false

	set_deferred("monitoring", false)
	$CollisionShape2D.set_deferred("disabled", true)

	update_direction()

	if animated_sprite.sprite_frames.has_animation("broken"):
		animated_sprite.play("broken")
	elif animated_sprite.sprite_frames.has_animation("death"):
		animated_sprite.play("death")

func can_see_player():
	if player == null:
		return false

	var to_player = player.global_position - global_position

	if abs(to_player.y) > 40:
		return false

	if abs(to_player.x) > detection_distance:
		return false

	# shoot_direction = 1 -> вправо
	if shoot_direction == 1 and to_player.x < 0:
		return false

	# shoot_direction = -1 -> влево
	if shoot_direction == -1 and to_player.x > 0:
		return false

	return true

func shoot():
	if not can_shoot:
		return

	if bullet_scene == null:
		return

	can_shoot = false
	is_shooting = true

	if animated_sprite.sprite_frames.has_animation("shoot"):
		animated_sprite.play("shoot")

	var bullet = bullet_scene.instantiate()
	get_parent().add_child(bullet)

	bullet.direction = shoot_direction
	bullet.global_position = get_current_shoot_point().global_position
	if has_node("ShootSound"):
		$ShootSound.play()

	if animated_sprite.sprite_frames.has_animation("shoot"):
		await animated_sprite.animation_finished

	is_shooting = false

	if not is_dead and animated_sprite.sprite_frames.has_animation("idle"):
		animated_sprite.play("idle")

	await get_tree().create_timer(shoot_cooldown).timeout

	if not is_dead:
		can_shoot = true

func update_direction():
	if shoot_direction == 1:
		animated_sprite.flip_h = false
	else:
		animated_sprite.flip_h = true

func die():
	if is_dead:
		return

	is_dead = true
	can_shoot = false

	set_deferred("monitoring", false)
	$CollisionShape2D.set_deferred("disabled", true)

	if enemy_id != "" and enemy_id not in GameManager.destroyed_enemies:
		GameManager.destroyed_enemies.append(enemy_id)

	update_direction()

	if animated_sprite.sprite_frames.has_animation("death"):
		animated_sprite.play("death")
		await animated_sprite.animation_finished

	if animated_sprite.sprite_frames.has_animation("broken"):
		animated_sprite.play("broken")
