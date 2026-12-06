#pragma once

#include <entt/entt.hpp>
#include "glmcommon.hpp"
#include <variant>

class Event
{
public:

	enum class EventType
	{
		PlayerSpeedChanged,
		ChangePlayerSpeed,
		NPCSpeedChanged,
		ChangeNPCSpeed,
		CollisionDetected,
		AnimationFInished
	};

	EventType eventType;

	entt::entity id;

	std::variant<int, float, bool, glm::vec3> value;
};