extends Node2D

@onready var player = $Player
#@onready var intro_cutscene = $IntroCutscene

func _ready():
	get_tree().paused = false
	Input.set_mouse_mode(Input.MOUSE_MODE_HIDDEN)
