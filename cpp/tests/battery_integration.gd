extends SceneTree

class TestPlayer extends Node:
    var last_animation := ""
    func play_core_pickup_animation(pickup_type: String) -> void:
        last_animation = pickup_type

func _initialize() -> void:
    call_deferred("run_checks")

func check(condition: bool, message: String) -> bool:
    if not condition:
        push_error(message)
        quit(1)
    return condition

func run_checks() -> void:
    if "--cpp-tests" in OS.get_cmdline_user_args():
        var runner = ClassDB.instantiate("TestNode")
        var result = runner.call("run_unit_tests")
        runner.free()
        quit(int(result))
        return
    var manager := root.get_node_or_null("GameManager")
    if not check(manager != null, "Missing real GameManager"): return
    var scene := load("res://scenes/battery_c++.tscn") as PackedScene
    if not check(scene != null, "Missing real Battery scene"): return
    var battery := scene.instantiate()
    battery.set("description", 'Battery "integration_battery" 7.5 "box_core"')
    manager.set("collected_items", [])
    manager.set("max_energy", 100.0)
    manager.set("energy", 20.0)
    root.add_child(battery)
    if not check(battery.get("item_id") == "integration_battery", "Wrong ID"): return
    if not check(is_equal_approx(float(battery.get("energy_amount")), 7.5), "Wrong amount"): return
    if not check(battery.get("pickup_type") == "box_core", "Wrong pickup type"): return
    for row in [
        ['Battery "core_01" 15.5 "floor_core"', 'core_01', 15.5, 'floor_core'],
        ['  Battery   "box core 02"   9 "box_core"  ', 'box core 02', 9.0, 'box_core'],
        ['Battery\t"core_10"\t0.25\t"floor_core"', 'core_10', 0.25, 'floor_core']
    ]:
        if not check(battery.call("configure_from_description", row[0]), "Valid input rejected"): return
        if not check(battery.get("item_id") == row[1], "Wrong ID"): return
        if not check(is_equal_approx(float(battery.get("energy_amount")), row[2]), "Wrong amount"): return
        if not check(battery.get("pickup_type") == row[3], "Wrong pickup type"): return
    if not check(battery.call("configure_from_description", 'Battery "integration_battery" 7.5 "box_core"'), "Restore test values failed"): return
    if not check(not battery.call("configure_from_description", 'Battery "bad" -1 "floor_core"'), "Accepted invalid input"): return
    if not check(battery.get("item_id") == "integration_battery", "Invalid input changed state"): return
    var player := TestPlayer.new()
    player.name = "Player"
    root.add_child(player)
    battery.call("_on_body_entered", player)
    battery.call("_on_body_entered", player)
    if not check(is_equal_approx(float(manager.get("energy")), 27.5), "Wrong energy or duplicate pickup"): return
    if not check(manager.get("collected_items").has("integration_battery"), "Pickup not persisted"): return
    if not check(player.last_animation == "box_core", "Wrong player animation argument"): return
    if not check(battery.is_queued_for_deletion(), "Battery was not queued for deletion"): return
    print("PASSED Battery integration")
    if not test_manager(manager): return
    if not test_player(): return
    if not test_laser(): return
    if not await test_laser_timer(): return
    if not test_turret(): return
    if not test_turret_detection(): return
    print("ALL TESTS PASSED")
    quit(0)

func test_manager(manager: Node) -> bool:
    manager.set("max_energy", 100.0)
    manager.set("energy", 50.0)

    manager.call("spend_energy", 20.0)
    if not check(manager.get("energy") == 30.0,
        "Energy spending failed"): return false
    print("PASS: Energy spending")

    manager.call("spend_energy", 100.0)
    if not check(manager.get("energy") == 0.0,
        "Minimum energy failed"): return false
    print("PASS: Minimum energy")

    manager.call("restore_energy", 40.0)
    if not check(manager.get("energy") == 40.0,
        "Energy restoration failed"): return false
    print("PASS: Energy restoration")

    manager.call("restore_energy", 100.0)
    if not check(manager.get("energy") == 100.0,
        "Maximum energy failed"): return false
    print("PASS: Maximum energy")

    manager.set("energy", 75.0)
    manager.call("set_checkpoint", Vector2(100, 200))
    manager.call("spend_energy", 50.0)
    manager.call("restore_checkpoint_state")

    if not check(manager.get("energy") == 75.0,
        "Checkpoint restoration failed"): return false
    print("PASS: Checkpoint restoration")

    manager.set("has_double_jump", true)
    manager.set("has_flight", false)
    manager.set("has_gun", true)
    manager.set("collected_items", ["battery_01"])
    manager.set("destroyed_enemies", ["turret_01"])

    manager.call("set_checkpoint", Vector2(100, 200))

    manager.set("has_double_jump", false)
    manager.set("has_flight", true)
    manager.set("has_gun", false)
    manager.set("collected_items", [])
    manager.set("destroyed_enemies", [])

    manager.call("restore_checkpoint_state")

    if not check(manager.get("has_double_jump"), "Double jump restoration failed"): return false
    print("PASS: Double jump restoration")

    if not check(not manager.get("has_flight"), "Flight restoration failed"): return false
    print("PASS: Flight restoration")

    if not check(manager.get("has_gun"), "Gun restoration failed"): return false
    print("PASS: Gun restoration")

    if not check(manager.get("collected_items") == ["battery_01"], "Collected items restoration failed"): return false
    print("PASS: Collected items restoration")

    if not check(manager.get("destroyed_enemies") == ["turret_01"], "Destroyed enemies restoration failed"): return false
    print("PASS: Destroyed enemies restoration")

    print("PASSED GameManager: 10/10")
    return true


func test_player() -> bool:
    var player = ClassDB.instantiate("SteelHeartPlayer")

    player.call("set_can_move", false)
    if not check(not player.call("get_can_move"), "Movement disabling failed"): return false
    print("PASS: Movement disabled")

    player.call("set_can_move", true)
    if not check(player.call("get_can_move"), "Movement enabling failed"): return false
    print("PASS: Movement enabled")

    for state in ["base", "double_jump", "flight", "gun"]:
        player.call("set_skin", state)
        if not check(player.call("get_current_state") == state, "Player state failed: " + state): return false
        print("PASS: Player state " + state)

    player.free()
    print("PASSED Player: 6/6")
    return true


func test_laser() -> bool:
    var laser = ClassDB.instantiate("Laser")

    laser.call("set_active", true)
    if not check(laser.call("get_active"), "Laser activation failed"): return false
    print("PASS: Laser activation")

    laser.call("set_active", false)
    if not check(not laser.call("get_active"), "Laser deactivation failed"): return false
    print("PASS: Laser deactivation")

    laser.call("set_timed_mode", true)
    if not check(laser.call("get_timed_mode"), "Timed mode failed"): return false
    print("PASS: Laser timed mode")

    laser.call("set_on_time", 2.0)
    if not check(laser.call("get_on_time") == 2.0, "On time failed"): return false
    print("PASS: Laser on time")

    laser.call("set_off_time", 3.0)
    if not check(laser.call("get_off_time") == 3.0, "Off time failed"): return false
    print("PASS: Laser off time")

    laser.free()
    print("PASSED Laser: 5/5")
    return true


func test_turret() -> bool:
    var turret = ClassDB.instantiate("Turret")

    for distance in [100.0, 250.0, 500.0, 0.0]:
        turret.call("set_detection_distance", distance)
        if not check(turret.call("get_detection_distance") == distance, "Turret detection distance failed"): return false
        print("PASS: Turret distance " + str(distance))

    turret.free()
    print("PASSED Turret: 4/4")
    return true




func test_laser_timer() -> bool:
    var laser = ClassDB.instantiate("Laser")

    laser.call("set_on_time", 0.1)
    laser.call("set_off_time", 10.0)
    laser.call("set_timed_mode", true)

    root.add_child(laser)

    if not check(laser.call("get_active"), "Laser initial state failed"): return false
    print("PASS: Laser initial state")

    await create_timer(0.3).timeout

    if not check(not laser.call("get_active"), "Automatic laser deactivation failed"): return false
    print("PASS: Automatic laser deactivation")

    laser.call("set_timed_mode", true)
    laser.call("set_on_time", 10.0)

    await create_timer(0.3).timeout

    if not check(laser.call("get_active"), "Automatic laser activation failed"): return false
    print("PASS: Automatic laser activation")

    laser.call("set_timed_mode", false)

    await create_timer(0.3).timeout

    if not check(laser.call("get_active"), "Disabled timer failed"): return false
    print("PASS: Disabled laser timer")

    laser.free()
    print("PASSED Laser timer: 4/4")
    return true



func test_turret_detection() -> bool:
    var target = Node2D.new()
    target.add_to_group("player")
    root.add_child(target)

    var turret = ClassDB.instantiate("Turret")
    turret.call("set_detection_distance", 200.0)
    turret.call("set_shoot_direction", 1)
    root.add_child(turret)
    turret.set_physics_process(false)

    target.position = Vector2(100, 0)
    if not check(turret.call("can_see_player"), "Visible player failed"): return false
    print("PASS: Player inside detection range")

    target.position = Vector2(201, 0)
    if not check(not turret.call("can_see_player"), "Detection range exceeded"): return false
    print("PASS: Player outside detection range")

    target.position = Vector2(200, 0)
    if not check(turret.call("can_see_player"), "Detection boundary failed"): return false
    print("PASS: Detection distance boundary")

    target.position = Vector2(-100, 0)
    if not check(not turret.call("can_see_player"), "Rear detection failed"): return false
    print("PASS: Player behind turret")

    target.position = Vector2(100, -41)
    if not check(not turret.call("can_see_player"), "Upper boundary failed"): return false
    print("PASS: Player above detection zone")

    target.position = Vector2(100, 41)
    if not check(not turret.call("can_see_player"), "Lower boundary failed"): return false
    print("PASS: Player below detection zone")

    target.position = Vector2(100, 40)
    if not check(turret.call("can_see_player"), "Height boundary failed"): return false
    print("PASS: Detection height boundary")

    turret.call("set_shoot_direction", -1)
    target.position = Vector2(-100, 0)
    if not check(turret.call("can_see_player"), "Left direction failed"): return false
    print("PASS: Left direction detection")

    turret.free()
    target.free()

    print("PASSED Turret detection: 8/8")
    return true

