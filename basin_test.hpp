#ifndef TESTS_BASIN_TEST_HPP
#define TESTS_BASIN_TEST_HPP

#include "gtest/gtest.h"

#include "movement.hpp"

TEST(basin_test, affected)
{
	PositionAngle basin{2, 1, 0};
	float radius = 1.f;
	float force = 1.f;

	PositionAngle asteroid_pos{0, 0, 0};
	Velocity asteroid_vel{1, 0};

	Velocity res = process_basin(basin, radius, force, asteroid_pos, asteroid_vel);

	EXPECT_GE(res.y, 0.f);
}

TEST(basin_test, not_affected)
{
	PositionAngle basin{2, 5, 0};
	float radius = 1.f;
	float force = 1.f;

	PositionAngle asteroid_pos{0, 0, 0};
	Velocity asteroid_vel{1, 0};

	Velocity res = process_basin(basin, radius, force, asteroid_pos, asteroid_vel);

	EXPECT_NEAR(res.y, 0.f, 0.001f);
}

#endif // TESTS_BASIN_TEST_HPP
