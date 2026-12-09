#pragma once

#include <entt/entt.hpp>
#include "glmcommon.hpp"
#include <variant>

class Event
{
public:

	enum class EventType
	{
		//Requests
		ChangePlayerSpeed,
		ChangeNPCSpeed,
		ChangeNPCScale,
		ChangeBlendFactor,
		ChangeWalkSpeed,
		ChangeUseLayering,
		ChangeSpeedBlending,
		ChangeBaseAnimation,
		ChangeSecondaryAnimation,
		PlayAnimationOnce,

		//Confirmations
		PlayerSpeedChanged,
		NPCSpeedChanged,
		CollisionDetected,
		TriggerOverlap,
		AnimationFinished,
		NPCScaleChanged,
		BLendFactorChanged,
		WalkSpeedChanged,
		UseLayeringChanged,
		SpeedBlendingChanged,
		BaseAnimationChanged,
		SecondaryAnimationChanged,
		CurrentSpeedChanged,
		QuestStateChanged
	};

	EventType eventType;

	entt::entity id;

	std::variant<int, float, bool, glm::vec3> value;

	entt::entity otherEntity = entt::null;
};