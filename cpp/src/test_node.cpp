#include "test_node.h"

#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void TestNode::_bind_methods() {
}

TestNode::TestNode() {
}

TestNode::~TestNode() {
}

void TestNode::_ready() {
	UtilityFunctions::print("Hello from C++!");
}