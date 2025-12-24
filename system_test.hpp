#ifndef TESTS_SYSTEM_TEST_HPP
#define TESTS_SYSTEM_TEST_HPP

#include "gtest/gtest.h"

#include "systems.hpp"

TEST(system_test, movement_update)
{
	entt::registry reg;

	const auto e = reg.create();
	reg.emplace<PositionAngle>(e, {0.f, 0.f, 0.f});
	reg.emplace<Velocity>(e, {0.f, 0.f});

	movement_system(reg);

	auto objectView = reg.view<PositionAngle, Velocity>();

	ASSERT_EQ(objectView.size(), 1);

	for (auto ent : objectView)
	{
		auto [objPos, objVel] = objectView.get(objEntity);

		EXPECT_NEAR(objPos.x, 10.f, 0.0001f);
		EXPECT_NEAR(objPos.y, 5.f, 0.0001f);
	}
}

TEST(system_test, movement_update)
{
	entt::registry reg;

	const auto e = reg.create();
	reg.emplace<Player>(e);
	reg.emplace<PositionAngle>(e, {0.f, 0.f, 0.f});
	reg.emplace<Velocity>(e, {0.f, 0.f});

	float input_vel = 1.f;
	float input_ang_vel = 0.f;

	controls_system(reg, input_vel, input_ang_vel);

	auto objectView = reg.view<PositionAngle, Velocity>();

	ASSERT_EQ(objectView.size(), 1);

	for (auto ent : objectView)
	{
		auto [objPos, objVel] = objectView.get(objEntity);

		EXPECT_NEAR(objVel.vel, 1.f, 0.0001f);
		EXPECT_NEAR(objVel.ang, 0.f, 0.0001f);
	}
}

TEST(system_test, collision_update)
{
	entt::registry reg;

	PositionAngle asteroid_pos = {0, 0};
	PositionAngle bullet_pos = {0, 0};
	Velocity vel = {0, 0};

	auto ast = makeAsteroid(reg, asteroid_pos, vel);
	auto bul = makeBullet(reg, bullet_pos, vel);

	ASSERT_TRUE(SAT(ast.hitbox, bul.hitbox));

	collision_system(reg);

	auto objectView = reg.view<PositionAngle, Velocity, is_Dead>();

	for (auto ent : objectView)
	{
		auto [_, _, is_dead] = objectView.get(objEntity);

		EXPECT_TRUE(is_dead);
	}
}

TEST(system_test, graphics_update)
{
	entt::registry reg;

	Velocity vel = {0, 0};

	PositionAngle asteroid_pos = {0, 0};
	makeAsteroid(reg, asteroid_pos, vel);

	PositionAngle asteroid_pos = {1, 0};
	makeAsteroid(reg, asteroid_pos, vel);

	PositionAngle asteroid_pos = {2, 0};
	makeAsteroid(reg, asteroid_pos, vel);

	PositionAngle asteroid_pos = {3, 0};
	makeAsteroid(reg, asteroid_pos, vel);

	PositionAngle asteroid_pos = {4, 0};
	makeAsteroid(reg, asteroid_pos, vel);

	GraphicsMap map;

	graphics_system(reg, map);

	EXPECT_EQ(map.size(), 5);
}

#endif // TESTS_SYSTEM_TEST_HPP
