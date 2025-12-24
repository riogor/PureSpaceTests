#ifndef TESTS_FACTORY_TEST_HPP
#define TESTS_FACTORY_TEST_HPP

#include "gtest/gtest.h"

#include "factories.hpp"

TEST(system_test, factory_asteroid)
{
	entt::registry reg;

	PositionAngle asteroid_pos = {50.f, 50.f};
	Velocity vel = {5.f, -5.f};

	makeAsteroid(reg, asteroid_pos, vel);

	auto objectView = reg.view<Asteroid, PositionAngle, Velocity>();

	EXPECT_EQ(objectView.size(), 1);

	for (auto objEntity : objectView)
	{
		auto [objPos, objVel] = objectView.get(objEntity);

		EXPECT_EQ(objPos.x, 50.f);

		EXPECT_EQ(objPos.y, 50.f);

		EXPECT_EQ(objVel.x, 5.f);

		EXPECT_EQ(objVel.y, -5.f);
	}
}

TEST(system_test, factory_bullet)
{
	entt::registry reg;

	PositionAngle asteroid_pos = {0.f, 0.f};
	Velocity vel = {5.f, -5.f};

	makeBullet(reg, asteroid_pos, vel);

	ASSERT_EQ(reg.size(), 1);

	auto objectView = reg.view<Bullet, PositionAngle, Velocity>();

	EXPECT_EQ(objectView.size(), 1);

	for (auto objEntity : objectView)
	{
		auto [objPos, objVel] = objectView.get(objEntity);

		ASSERT_EQ(objPos.x, 0.f);

		ASSERT_EQ(objPos.y, 0.f);

		ASSERT_GT(objVel.x, 0.f);

		ASSERT_EQ(objVel.y, 0.f);
	}
}

#endif // TESTS_FACTORY_TEST_HPP
