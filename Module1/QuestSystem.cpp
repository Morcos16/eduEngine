#include "QuestSystem.hpp"
#include "Components.hpp"

void QuestSystem::OnNotify(const Event& event)
{
	if (event.eventType == Event::EventType::TriggerOverlap)
	{
		localEventQueue.push(event);
	}
}

void QuestSystem::update(entt::registry& registry)
{
    while (!localEventQueue.empty())
    {
        Event eventToProcess = localEventQueue.front();
        localEventQueue.pop();

        if (registry.valid(eventToProcess.id) && registry.valid(eventToProcess.otherEntity))
        {
            if (registry.all_of<PlayerControllerComponent>(eventToProcess.otherEntity))
            {
                auto* questTrigger = registry.try_get<QuestTriggerComponent>(eventToProcess.id);

                if (questTrigger->type == QuestTriggerComponent::TriggerType::Food && currentState == QuestState::FindFood)
                {
                    currentState = QuestState::BringFood;
                }
            }
            continue;
        }
        continue;
    }
}