#include "gtest/gtest.h"

#include "ai_test.hpp"
#include "basin_test.hpp"
#include "collision_test.hpp"
#include "factory_test.hpp"
#include "system_test.hpp"

#include "integration_test.hpp"
#include "load_test.hpp"

int main(int argc, char *argv[])
{
	glfwSetErrorCallback([](int error, const char *description) { throw OpenglError(description); });

	::testing::InitGoogleTest(&argc, argv);
	return RUN_ALL_TESTS();
}