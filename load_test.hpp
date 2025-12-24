#ifndef TESTS_LOAD_TEST_HPP
#define TESTS_LOAD_TEST_HPP

#include <chrono> // Для замеров времени
#include <gtest/gtest.h>

// Тест Н1
TEST(load_test, MovementSystem_Performance)
{
	entt::registry registry;
	const int OBJECT_COUNT = 1000;

	for (int i = 0; i < OBJECT_COUNT; ++i)
	{
		auto entity = registry.create();
		registry.emplace<Position>(entity, (float)i, (float)i);
		registry.emplace<Velocity>(entity, 1.0f, 1.0f);
	}

	auto start = std::chrono::high_resolution_clock::now();

	movement_system(registry);

	auto end = std::chrono::high_resolution_clock::now();

	std::chrono::duration<double, std::milli> duration = end - start;

	std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
	EXPECT_LT(duration.count(), 5.0);
}

// Тест Н2
TEST(load_test, MovementSystem_Performance)
{
	entt::registry registry;

	{
		auto entity = registry.create();
		registry.emplace<Position>(entity, (float)24, (float)26);
		registry.emplace<Velocity>(entity, 1.0f, 1.0f);
		registry.emplate<Player>(entity);
	}

	const int OBJECT_COUNT = 50;

	for (int i = 0; i < OBJECT_COUNT; ++i)
	{
		auto entity = registry.create();
		registry.emplace<Position>(entity, (float)i, (float)i);
		registry.emplace<Velocity>(entity, 1.0f, 1.0f);
		registry.emplate<AIState>(entity);
	}

	auto start = std::chrono::high_resolution_clock::now();

	ai_system(registry);

	auto end = std::chrono::high_resolution_clock::now();

	std::chrono::duration<double, std::milli> duration = end - start;

	std::cout << "Time taken: " << duration.count() << " ms" << std::endl;
	EXPECT_LT(duration.count(), 5.0);
}

#endif // TESTS_LOAD_TEST_HPP
