#pragma once

#include "Observer.hpp"
#include "EventQueue.hpp"
#include "InputManager.hpp"

class QuestSystem : public Observer
{
private:
	enum class QuestState
	{
		FindFood,
		BringFood,
		Feeding,
		HorseReaction,
		Completed
	};

	QuestState currentState = QuestState::FindFood;

	std::queue<Event> localEventQueue;

	bool playerNearHorse = false;

	bool interactionKeyPreviouslyPressed = false;

	entt::entity playerEntity = entt::null;
	entt::entity horseEntity = entt::null;

	float horseReactionTime = 0.0f;
	float horseReactionDuration = 2.0f;
	float horseOriginalRotation = 0.0f;

public:
	void OnNotify(const Event& event);

	void update(entt::registry& registry, InputManagerPtr input, EventQueue& eventQueue, float dt);
};

