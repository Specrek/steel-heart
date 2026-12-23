#ifdef STEEL_HEART_UNIT_TESTS
#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"
#endif

#include "test_node.h"
#include "battery.h"
#include "steel_heart_game_manager.h"
#include "steel_heart_player.h"
#include "laser.h"
#include "turret.h"

#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/window.hpp>
#include <godot_cpp/classes/engine.hpp>

#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/memory.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void TestNode::_bind_methods() {
    ClassDB::bind_method(
        D_METHOD("run_unit_tests"),
        &TestNode::run_unit_tests
    );
}

TestNode::TestNode() {
}

TestNode::~TestNode() {
}

void TestNode::_ready() {
    UtilityFunctions::print("Hello from C++!");
}

int TestNode::run_unit_tests() {
#ifdef STEEL_HEART_UNIT_TESTS
    doctest::Context context;
    context.setOption("no-colors", true);
    context.setOption("success", true);
    return context.run();
#else
    UtilityFunctions::print("Unit tests are disabled.");
    return 1;
#endif
}

#ifdef STEEL_HEART_UNIT_TESTS


// Battery tests

TEST_CASE("[Battery] Description parsing") {
    auto *battery = memnew(Battery);

    SUBCASE("Valid description") {
        CHECK(battery->configure_from_description(
            "Battery \"battery_01\" 15.5 \"floor_core\""
        ));

        CHECK(battery->get_item_id() == String("battery_01"));
        CHECK(battery->get_energy_amount() == doctest::Approx(15.5));
        CHECK(battery->get_pickup_type() == String("floor_core"));
    }

    SUBCASE("Negative energy") {
        CHECK_FALSE(battery->configure_from_description(
            "Battery \"bad\" -5 \"floor_core\""
        ));
    }

    SUBCASE("Zero energy") {
        CHECK_FALSE(battery->configure_from_description(
            "Battery \"bad\" 0 \"floor_core\""
        ));
    }

    SUBCASE("Invalid pickup type") {
        CHECK_FALSE(battery->configure_from_description(
            "Battery \"bad\" 10 \"unknown\""
        ));
    }

    memdelete(battery);
}


// GameManager tests

TEST_CASE("[GameManager] Energy management") {
    auto *manager = memnew(SteelHeartGameManager);

    manager->set_max_energy(100.0);
    manager->set_energy(50.0);

    SUBCASE("Energy spending") {
        manager->spend_energy(20.0);
        CHECK(manager->get_energy() == 30.0);
    }

    SUBCASE("Minimum energy") {
        manager->spend_energy(100.0);
        CHECK(manager->get_energy() == 0.0);
    }

    SUBCASE("Energy restoration") {
        manager->restore_energy(20.0);
        CHECK(manager->get_energy() == 70.0);
    }

    SUBCASE("Maximum energy") {
        manager->restore_energy(100.0);
        CHECK(manager->get_energy() == 100.0);
    }

    memdelete(manager);
}

TEST_CASE("[GameManager] Checkpoint restoration") {
    auto *manager = memnew(SteelHeartGameManager);

    manager->set_max_energy(100.0);
    manager->set_energy(75.0);
    manager->set_has_double_jump(true);
    manager->set_has_flight(false);
    manager->set_has_gun(true);

    manager->set_checkpoint(Vector2(100, 200));

    manager->spend_energy(50.0);
    manager->set_has_double_jump(false);
    manager->set_has_flight(true);
    manager->set_has_gun(false);

    manager->restore_checkpoint_state();

    CHECK(manager->get_energy() == 75.0);
    CHECK(manager->get_has_double_jump());
    CHECK_FALSE(manager->get_has_flight());
    CHECK(manager->get_has_gun());

    memdelete(manager);
}

// Player tests

TEST_CASE("[Player] Movement control") {
    auto *player = memnew(SteelHeartPlayer);

    SUBCASE("Disable movement") {
        player->set_can_move(false);
        CHECK_FALSE(player->get_can_move());
    }

    SUBCASE("Enable movement") {
        player->set_can_move(false);
        player->set_can_move(true);
        CHECK(player->get_can_move());
    }

    memdelete(player);
}

TEST_CASE("[Player] Module states") {
    auto *player = memnew(SteelHeartPlayer);

    CHECK(player->get_current_state() == String("base"));

    player->set_skin("double_jump");
    CHECK(player->get_current_state() == String("double_jump"));

    player->set_skin("flight");
    CHECK(player->get_current_state() == String("flight"));

    player->set_skin("gun");
    CHECK(player->get_current_state() == String("gun"));

    player->set_skin("base");
    CHECK(player->get_current_state() == String("base"));

    memdelete(player);
}

// Laser tests

TEST_CASE("[Laser] Activation") {
    auto *laser = memnew(Laser);

    laser->set_active(false);
    CHECK_FALSE(laser->get_active());

    laser->set_active(true);
    CHECK(laser->get_active());

    memdelete(laser);
}

TEST_CASE("[Laser] Timer settings") {
    auto *laser = memnew(Laser);

    laser->set_timed_mode(true);
    CHECK(laser->get_timed_mode());

    laser->set_on_time(2.0);
    CHECK(laser->get_on_time() == 2.0);

    laser->set_off_time(3.0);
    CHECK(laser->get_off_time() == 3.0);

    laser->set_timed_mode(false);
    CHECK_FALSE(laser->get_timed_mode());

    memdelete(laser);
}

TEST_CASE("[Laser] Timed switching") {
    auto *laser = memnew(Laser);

    laser->set_on_time(2.0);
    laser->set_off_time(3.0);
    laser->set_timed_mode(true);

    auto *tree = Object::cast_to<SceneTree>(
        Engine::get_singleton()->get_main_loop()
    );

    tree->get_root()->add_child(laser);
    laser->set_process(false);

    CHECK(laser->get_active());

    laser->_process(1.0);
    CHECK(laser->get_active());

    laser->_process(1.0);
    CHECK_FALSE(laser->get_active());

    laser->_process(2.0);
    CHECK_FALSE(laser->get_active());

    laser->_process(1.0);
    CHECK(laser->get_active());

    laser->set_timed_mode(false);
    laser->_process(10.0);
    CHECK(laser->get_active());

    memdelete(laser);
}

// Turret tests

TEST_CASE("[Turret] Detection distance") {
    auto *turret = memnew(Turret);

    for (double distance : {100.0, 250.0, 500.0, 0.0}) {
        turret->set_detection_distance(distance);
        CHECK(turret->get_detection_distance() == distance);
    }

    memdelete(turret);
}

TEST_CASE("[Turret] Player detection") {
    auto *tree = Object::cast_to<SceneTree>(
        Engine::get_singleton()->get_main_loop()
    );

    auto *player = memnew(Node2D);
    player->add_to_group("player");
    tree->get_root()->add_child(player);

    auto *turret = memnew(Turret);

    turret->set_detection_distance(200.0);
    turret->set_shoot_direction(1);

    tree->get_root()->add_child(turret);
    turret->set_physics_process(false);

    SUBCASE("Player in range") {
        player->set_position(Vector2(100, 0));
        CHECK(turret->can_see_player());
    }

    SUBCASE("Player outside range") {
        player->set_position(Vector2(201, 0));
        CHECK_FALSE(turret->can_see_player());
    }

    SUBCASE("Detection boundary") {
        player->set_position(Vector2(200, 0));
        CHECK(turret->can_see_player());
    }

    SUBCASE("Player behind turret") {
        player->set_position(Vector2(-100, 0));
        CHECK_FALSE(turret->can_see_player());
    }

    SUBCASE("Player above turret") {
        player->set_position(Vector2(100, -41));
        CHECK_FALSE(turret->can_see_player());
    }

    SUBCASE("Player below turret") {
        player->set_position(Vector2(100, 41));
        CHECK_FALSE(turret->can_see_player());
    }

    SUBCASE("Vertical detection boundary") {
        player->set_position(Vector2(100, 40));
        CHECK(turret->can_see_player());
    }

    SUBCASE("Turret facing left") {
        turret->set_shoot_direction(-1);
        player->set_position(Vector2(-100, 0));
        CHECK(turret->can_see_player());
    }

    memdelete(turret);
    memdelete(player);
}

#endif