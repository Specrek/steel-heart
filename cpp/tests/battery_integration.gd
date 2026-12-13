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
    quit(0)
