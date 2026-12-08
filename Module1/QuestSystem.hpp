#pragma once

#include "Observer.hpp"
#include "EventQueue.hpp"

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

public:
	void OnNotify(const Event& event);

	void update(entt::registry& registry);
};

