#ifndef TESTS_COLLISION_TEST_HPP
#define TESTS_COLLISION_TEST_HPP

#include "gtest/gtest.h"

#include "intersection.hpp"

TEST(collision_test, collides)
{
	Hitbox a = {{0.f, 0.f}, {10.f, 0.f}, {0.f, 10.f}};
	Hitbox b = {{5.f, 0.f}, {15.f, 0.f}, {5.f, 10.f}};

	EXPECT_TRUE(is_intersect(a, b));
}

TEST(collision_test, is_inside)
{
	Hitbox a = {{0.f, 0.f}, {10.f, 0.f}, {0.f, 10.f}};
	Hitbox b = {{5.f, 5.f}, {7.f, 5.f}, {5.f, 7.f}};

	EXPECT_TRUE(is_intersect(a, b));
}

TEST(collision_test, not_collides)
{
	Hitbox a = {{0.f, 0.f}, {10.f, 0.f}, {0.f, 10.f}};
	Hitbox b = {{11.f, 0.f}, {11.f, 11.f}, {0.f, 11.f}};

	EXPECT_FALSE(is_intersect(a, b));
}

TEST(collision_test, degenerate)
{
	Hitbox a = {{0.f, 0.f}, {10.f, 0.f}, {0.f, 10.f}};
	Hitbox b = {{5.f, 5.f}, {5.f, 5.f}, {5.f, 5.f}};

	EXPECT_FALSE(is_intersect(a, b));
}

#endif // TESTS_COLLISION_TEST_HPP
