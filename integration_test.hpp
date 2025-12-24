#ifndef TESTS_INTEGRATION_TEST_HPP
#define TESTS_INTEGRATION_TEST_HPP

#include <gtest/gtest.h>

#include "factories.hpp" // makePlayer, makeUFO
#include "systems.hpp"   // ai_system, movement_system

// Тест И1
TEST(integration_test, Bullet_Hits_Asteroid)
{
	entt::registry registry;
	float dt = 1.0f;

	auto asteroid = registry.create();
	registry.emplace<Position>(asteroid, 10.0f, 0.0f);
	registry.emplace<Hitbox>(asteroid, ASTEROID_HITBOX);
	registry.emplace<AsteroidTag>(asteroid);

	auto bullet = registry.create();
	registry.emplace<Position>(bullet, 0.0f, 0.0f);
	registry.emplace<Velocity>(bullet, 10.0f, 0.0f);
	registry.emplace<Hitbox>(bullet, BULLET_HITBOX);
	registry.emplace<BulletTag>(bullet);

	movement_system(registry);

	collision_system(registry);

	bool isAsteroidAlive = registry.valid(asteroid);
	EXPECT_FALSE(isAsteroidAlive);
}

// Тест И2
TEST(AsteroidsIntegration, ControlsToMovement)
{
	entt::registry registry;
	auto player = registry.create();
	registry.emplace<PositionAngle>(player, 0.0f, 0.0f, 0.0f);
	registry.emplace<Velocity>(player, 0.0f, 0.0f, 0.0f);

	controls_system(registry, 1.0f, 0.0f);
	movement_system(registry);

	auto &pos = registry.get<PositionAngle>(player);
	EXPECT_EQ(pos.x, 1.0f);
}

// Тест И3
TEST(integration_test, bullet_movement)
{
	entt::registry registry;
	float dt = 1.0f;

	auto bullet = registry.create();
	registry.emplace<Position>(bullet, 0.0f, 0.0f);
	registry.emplace<Velocity>(bullet, 10.0f, 0.0f);
	registry.emplace<Bullet>(bullet);

	movement_system(registry);

	auto &pos = registry.get<PositionAngle>(bullet);
	EXPECT_EQ(pos.x, 10.0f);
	EXPECT_EQ(pos.y, 0.0f);
}

// Тест И4
TEST(integration_test, AI_Chain_Movement)
{
	entt::registry registry;
	float dt = 1.0f;

	auto playerEntity = registry.create();
	registry.emplace<Position>(playerEntity, 0.0f, 0.0f);

	auto ufoEntity = registry.create();
	registry.emplace<Position>(ufoEntity, 100.0f, 0.0f);

	auto &ai = registry.emplace<AIComponent>(ufoEntity);
	ai.currentState = AIState::CHASE;
	ai.speed = 10.0f;
	ai.detectionRadius = 500.0f;

	ai_system(registry, dt, {0.0f, 0.0f});

	movement_system(registry);

	const auto &newPos = registry.get<Position>(ufoEntity);

	EXPECT_NEAR(newPos.x, 90.0f, 0.1f);
	EXPECT_EQ(newPos.y, 0.0f);
}

// Тест И5
TEST(integration_test, AI_chain_attack)
{
	entt::registry registry;
	float dt = 1.0f;

	auto playerEntity = registry.create();
	registry.emplace<Position>(playerEntity, 0.0f, 0.0f);

	auto ufoEntity = registry.create();
	registry.emplace<Position>(ufoEntity, 100.0f, 0.0f);

	auto &ai = registry.emplace<AIComponent>(ufoEntity);
	ai.currentState = AIState::ATTACK;
	ai.speed = 10.0f;
	ai.detectionRadius = 500.0f;

	ai_system(registry, dt, {0.0f, 0.0f});

	movement_system(registry);

	collision_system(registry);

	bool isPlayerAlive = registry.valid(player);
	EXPECT_FALSE(isPlayerAlive);
}

#endif // TESTS_INTEGRATION_TEST_HPP
