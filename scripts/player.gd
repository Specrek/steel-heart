extends CharacterBody2D

const SPEED = 300.0
const ACCELERATION = 20.0
const FRICTION = 35.0
const JUMP_VELOCITY = -530.0
const GRAVITY = 1200.0
const COYOTE_TIME = 0.1
const JUMP_BUFFER_TIME = 0.1
const FALL_DEATH_Y = 730.0
const FLIGHT_TIME = 0.8
const FLIGHT_SPEED = -180.0
const SHOOT_ANIMATION_TIME = 0.25
const SHOOT_COOLDOWN = 0.45
const JUMP_CUT_MULTIPLIER = 0.45
var was_on_floor = false
var max_fall_speed = 0.0
const FALL_SOUND_MIN_SPEED = 450.0
var shoot_point_start_x = 0.0
var shoot_anim_timer = 0.0
var shoot_cooldown_timer = 0.0
var is_shooting = false
var can_move = true
var is_flying = false
var flight_time_left = 0.0
var jump_count = 0
var max_jumps = 1
var energy_label
var jump_buffer_timer = 0.0
var coyote_timer = 0.0
var spawn_position
@export var bullet_scene: PackedScene

var current_state = "base"

var skins = {
	"base": preload("res://player_base.tres"),
	"double_jump": preload("res://player_double_jump.tres"),
	"flight": preload("res://player_flight.tres"),
	"gun": preload("res://player_gun.tres")
}

func set_skin(state):
	current_state = state
	$AnimatedSprite2D.sprite_frames = skins[state]

func install_module(state):
	can_move = false
	velocity = Vector2.ZERO

	var install_animation = ""

	match state:
		"double_jump":
			install_animation = "install_double_jump"
		"flight":
			install_animation = "install_flight"
		"gun":
			install_animation = "install_gun"

	if install_animation != "" and $AnimatedSprite2D.sprite_frames.has_animation(install_animation):
		$AnimatedSprite2D.play(install_animation)
		await $AnimatedSprite2D.animation_finished
	else:
		await get_tree().create_timer(0.5).timeout

	set_skin(state)
	$AnimatedSprite2D.play("idle")

	can_move = true

func play_core_pickup_animation(pickup_type: String):
	can_move = false
	velocity = Vector2.ZERO

	var animation_name = ""

	match pickup_type:
		"floor_core":
			animation_name = "pickup_floor_core"
		"box_core":
			animation_name = "pickup_box_core"

	if animation_name != "" and $AnimatedSprite2D.sprite_frames.has_animation(animation_name):
		$AnimatedSprite2D.play(animation_name)
		await $AnimatedSprite2D.animation_finished
	else:
		await get_tree().create_timer(0.4).timeout

	$AnimatedSprite2D.play("idle")
	can_move = true

func play_button_press_animation():
	can_move = false
	velocity = Vector2.ZERO

	if $AnimatedSprite2D.sprite_frames.has_animation("press_button"):
		$AnimatedSprite2D.play("press_button")
		await $AnimatedSprite2D.animation_finished
	else:
		await get_tree().create_timer(0.4).timeout

	$AnimatedSprite2D.play("idle")
	can_move = true

func _ready():
	GameManager.player = self
	spawn_position = global_position
	energy_label = get_node("../CanvasLayer/EnergyLabel")
	
	shoot_point_start_x = abs($ShootPoint.position.x)
	if GameManager.checkpoint_position == Vector2.ZERO:
		GameManager.set_checkpoint(global_position)
	else:
		global_position = GameManager.checkpoint_position
		
	GameManager.apply_player_modules()
	$AnimatedSprite2D.play("idle")
	$Camera2D.reset_smoothing()

func respawn():
	GameManager.restore_checkpoint_state()

	call_deferred("_deferred_reload_scene")

func _deferred_reload_scene():
	get_tree().reload_current_scene()

func shoot_bullet():
	if not GameManager.has_gun:
		return

	if bullet_scene == null:
		return

	var bullet = bullet_scene.instantiate()
	get_parent().add_child(bullet)

	var shoot_direction = 1
	if $AnimatedSprite2D.flip_h:
		shoot_direction = -1

	bullet.direction = shoot_direction
	bullet.global_position = $ShootPoint.global_position

	if has_node("ShootSound"):
		$ShootSound.play()

	shoot_anim_timer = SHOOT_ANIMATION_TIME

func update_walk_sound(direction):
	if not has_node("WalkSound"):
		return

	if is_on_floor() and direction != 0 and can_move:
		if not $WalkSound.playing:
			$WalkSound.play()
	else:
		if $WalkSound.playing:
			$WalkSound.stop()

func _physics_process(delta):
	
	if not can_move:
		if $WalkSound.playing:
			$WalkSound.stop()
		move_and_slide()
		return
	
	var direction = Input.get_axis("ui_left", "ui_right")
	var shoot = Input.is_action_just_pressed("shoot")

	update_walk_sound(direction)

	if shoot and shoot_cooldown_timer <= 0.0:
		shoot_bullet()
		shoot_cooldown_timer = SHOOT_COOLDOWN
	if GameManager.has_double_jump:
		max_jumps = 2
	else:
		max_jumps = 1
		

	if direction < 0:
		$AnimatedSprite2D.flip_h = true
		$ShootPoint.position.x = -shoot_point_start_x
	elif direction > 0:
		$AnimatedSprite2D.flip_h = false
		$ShootPoint.position.x = shoot_point_start_x
	if shoot_anim_timer > 0.0:
		var shoot_anim_name = "shoot"

		if direction != 0 and is_on_floor():
			shoot_anim_name = "run_shoot"

		if $AnimatedSprite2D.sprite_frames.has_animation(shoot_anim_name):
			if $AnimatedSprite2D.animation != shoot_anim_name:
				$AnimatedSprite2D.play(shoot_anim_name)
	else:
		if not is_on_floor():
			if velocity.y < 0:
				if $AnimatedSprite2D.animation != "jump":
					$AnimatedSprite2D.play("jump")
			elif velocity.y > 0:
				if $AnimatedSprite2D.animation != "fall":
					$AnimatedSprite2D.play("fall")
		else:
			if direction != 0:
				if $AnimatedSprite2D.animation != "run":
					$AnimatedSprite2D.play("run")
			else:
				if $AnimatedSprite2D.animation != "idle":
					$AnimatedSprite2D.play("idle")
	shoot_anim_timer = max(shoot_anim_timer - delta, 0.0)
	shoot_cooldown_timer = max(shoot_cooldown_timer - delta, 0.0)

	var jump = Input.is_action_just_pressed("ui_accept")
	var jump_released = Input.is_action_just_released("ui_accept")
	var flight_pressed = Input.is_action_pressed("flight")
	if is_on_floor():
		coyote_timer = COYOTE_TIME
		jump_count = 0
		is_flying = false
		flight_time_left = FLIGHT_TIME
	else:
		if not is_flying:
			velocity.y += GRAVITY * delta
		coyote_timer = max(coyote_timer - delta, 0.0)
		
	if not is_on_floor():
		max_fall_speed = max(max_fall_speed, velocity.y)

	if jump:
		jump_buffer_timer = JUMP_BUFFER_TIME
	else:
		jump_buffer_timer = max(jump_buffer_timer - delta, 0.0)

	if jump_buffer_timer > 0:
		if coyote_timer > 0:
			velocity.y = JUMP_VELOCITY
			jump_count = 1
			coyote_timer = 0.0
			jump_buffer_timer = 0.0
		elif jump_count > 0 and jump_count < max_jumps:
			velocity.y = JUMP_VELOCITY
			jump_count += 1
			jump_buffer_timer = 0.0
			
	if jump_released and velocity.y < 0:
		velocity.y *= JUMP_CUT_MULTIPLIER
		
	if GameManager.has_flight and not is_on_floor():
		if jump_count > 0 and flight_pressed and flight_time_left > 0.0:
			is_flying = true
			velocity.y = FLIGHT_SPEED
			flight_time_left -= delta
		else:
			is_flying = false
			
	if direction != 0:
		velocity.x = move_toward(velocity.x, direction * SPEED, ACCELERATION)
	else:
		velocity.x = move_toward(velocity.x, 0, FRICTION)

	var was_on_floor_before_move = is_on_floor()

	if not was_on_floor_before_move:
		max_fall_speed = max(max_fall_speed, velocity.y)

	

	if not was_on_floor_before_move and is_on_floor():
		if max_fall_speed >= FALL_SOUND_MIN_SPEED:
			if has_node("FallSound"):
				$FallSound.play()

		max_fall_speed = 0.0
	move_and_slide()
	
	

	GameManager.spend_energy(delta)

	if GameManager.energy <= 0:
		respawn()

	if global_position.y > FALL_DEATH_Y:
		respawn()

	energy_label.text = "Energy: %.2f" % GameManager.energy
