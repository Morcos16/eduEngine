#ifndef Components_hpp
#define Components_hpp
#pragma once

#include <memory>
#include <glm/glm.hpp>
#include <vector>
#include <entt/entt.hpp>

namespace eeng 
{
	class RenderableMesh;
}

struct TransformComponent
{
	glm::vec3 position{ 0.f };
	glm::vec3 scale{ 1.f };
	float rotationY{ 0.f };//radians
};

struct LinearVelocityComponent
{
	glm::vec3 velocity{ 0.f };
};

struct MeshComponent
{
	std::shared_ptr<eeng::RenderableMesh> mesh;
};

struct PlayerControllerComponent
{
	float moveSpeed{ 5.0f };
};

struct NPCControllerComponent
{
	float moveSpeed{ 5.0f };

	std::vector<glm::vec3> waypoints;

	int currentWaypoint = 0;
};

struct CameraComponent
{
	float distance{ 10.0f };
	float height{ 2.0f };
	float sensitivity{ 0.01f };

	glm::ivec2 mouse_xy_prev{ -1, -1 };
};

struct AnimationComponent
{
	int baseAnimation{ 1 };
	int secondaryAnimation{ 2 };

	int ideAnimInt{ 1 };
	int walkingAnimInt{ 2 };
	int wavingAnimInt{ 3 };
	int runningAnimInt{ 4 };

	float blendFactor{ 0.0f };

	bool useLayering{ false };

	float time{ 0.0f };

	bool useSpeedBlending{ false };

	float speed{ 0.0f };
	float walkSpeed{ 4.0f };
	float runSpeed{ 7.5f };

	bool playingOneShot = false;
	int oneShotAnimationIndex = -1;
	float oneShotTime = 0.0f;
	float oneShotDuration = 0.0f;
	int feedingAnimationIndex = 3;
};

struct SphereColliderComponent
{
	float radius{ 1.0f };
	glm::vec3 centerOffset{ 0, 2, 0 };
	bool isColliding{ false };
	bool isTrigger{ false };
};

struct AABBColliderComponent
{
	glm::vec3 min{ 0, 0, 0 };
	glm::vec3 max{ 3, 3, 3 };
	bool isColliding{ false };
	bool isTrigger{ false };
};

struct QuestTriggerComponent
{
	enum class TriggerType
	{
		Food,
		HorseInteraction
	};

	TriggerType type;

	entt::entity targetEntity = entt::null;

};

enum class QuestState
{
	FindFood,
	BringFood,
	Feeding,
	HorseReaction,
	Completed
};
#endif