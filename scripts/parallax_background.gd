extends ParallaxBackground

const FLOOR_HEIGHT = 544.0
const FLOORS_WITHOUT_Y_SCROLL = 0

const FAR_STEP_Y = 80.0
const MID_STEP_Y = 160.0
const SCROLL_SMOOTH_SPEED = 80.0

@onready var far_sprite = $FarLayer/Sprite2D
@onready var mid_sprite = $MidLayer/Sprite2D

var player
var start_y = 0.0

var far_start_pos = Vector2.ZERO
var mid_start_pos = Vector2.ZERO

var current_scroll_floor = 0
var far_target_y = 0.0
var mid_target_y = 0.0

func _ready():
	player = get_tree().get_first_node_in_group("player")

	if player:
		start_y = player.global_position.y

	far_start_pos = far_sprite.position
	mid_start_pos = mid_sprite.position

	far_target_y = far_start_pos.y
	mid_target_y = mid_start_pos.y

func _process(delta):
	if player == null:
		player = get_tree().get_first_node_in_group("player")
		return

	var height_climbed = start_y - player.global_position.y
	var floor_index = int(floor(height_climbed / FLOOR_HEIGHT))

	if floor_index < 0:
		floor_index = 0

	var scroll_floor = max(floor_index - FLOORS_WITHOUT_Y_SCROLL, 0)

	if scroll_floor != current_scroll_floor:
		current_scroll_floor = scroll_floor

		far_target_y = far_start_pos.y + current_scroll_floor * FAR_STEP_Y
		mid_target_y = mid_start_pos.y + current_scroll_floor * MID_STEP_Y

	far_sprite.position.y = move_toward(
		far_sprite.position.y,
		far_target_y,
		SCROLL_SMOOTH_SPEED * delta
	)

	mid_sprite.position.y = move_toward(
		mid_sprite.position.y,
		mid_target_y,
		SCROLL_SMOOTH_SPEED * delta
	)
