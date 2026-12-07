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
		AnimationFInished,
		NPCScaleChanged,
		ChangeNPCScale
	};

	EventType eventType;

	entt::entity id;

	std::variant<int, float, bool, glm::vec3> value;
};