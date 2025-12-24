#ifndef TESTS_AI_TEST_HPP
#define TESTS_AI_TEST_HPP

#include "gtest/gtest.h"

#include "AI.hpp"

TEST(ai_test, calculate_shooting_vec_standing)
{
	PositionAngle ap = {100, 0};
	Velocity av = {0, 0};

	PositionAngle b = {0, 0};
	float bullet_speed = 10.f;

	Vector2 result = CalculateInterceptDir(ap, av, b, bullet_speed);

	EXPECT_NEAR(result.x, 1.0f, 0.001f);
	EXPECT_NEAR(result.y, 0.0f, 0.001f);
}

TEST(ai_test, calculate_shooting_vec_moving)
{
	PositionAngle ap = {10, 0};
	Velocity av = {0, 10};

	PositionAngle b = {0, 0};
	float bullet_speed = 20.f;

	Vector2 result = CalculateInterceptDir(ap, av, b, bullet_speed);

	EXPECT_GE(result.x, 0.0f);
	EXPECT_GE(result.y, 0.0f);
}

TEST(ai_test, calculate_shooting_impossible)
{
	PositionAngle ap = {10, 0};
	Velocity av = {50, 0};

	PositionAngle b = {0, 0};
	float bullet_speed = 10.f;

	Vector2 result = CalculateInterceptDir(ap, av, b, bullet_speed);

	EXPECT_NEAR(result.x, 0.0f, 0.001f);
	EXPECT_NEAR(result.y, 0.0f, 0.001f);
}

TEST(ai_test, ai_transition_patrol_pursuit)
{
	AIState ai = {.state = AISTATE::PATROL, .pursuit_dist = 400.f};
	float distance_to_player = 300.f;

	EXPECT_EQ(get_next_state(ai, distance_to_player), AISTATE::PURSUIT);
}

TEST(ai_test, ai_transition_pursuit_attack)
{
	AIState ai = {.state = AISTATE::PATROL, .attack_dist = 200.f};
	float distance_to_player = 150.f;

	EXPECT_EQ(get_next_state(ai, distance_to_player), AISTATE::ATTACK);
}

#endif // TESTS_AI_TEST_HPP
