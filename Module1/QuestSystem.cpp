#include "QuestSystem.hpp"
#include "Components.hpp"
#include "InputManager.hpp"

void QuestSystem::OnNotify(const Event& event)
{
	if (event.eventType == Event::EventType::TriggerOverlap)
	{
		localEventQueue.push(event);
	}
}

void QuestSystem::update(entt::registry& registry, InputManagerPtr input)
{
    playerNearHorse = false;

    while (!localEventQueue.empty())
    {
        Event eventToProcess = localEventQueue.front();
        localEventQueue.pop();

        if (registry.valid(eventToProcess.id) && registry.valid(eventToProcess.otherEntity))
        {
            if (registry.all_of<PlayerControllerComponent>(eventToProcess.otherEntity))
            {
                auto* questTrigger = registry.try_get<QuestTriggerComponent>(eventToProcess.id);

                if (questTrigger != nullptr)
                {
                    if (questTrigger->type == QuestTriggerComponent::TriggerType::Food && currentState == QuestState::FindFood)
                    {
                        currentState = QuestState::BringFood;
                    }

                    if (currentState == QuestState::BringFood && questTrigger->type == QuestTriggerComponent::TriggerType::HorseInteraction)
                    {
                        playerNearHorse = true;
                    }
                }
            }
            continue;
        }
        continue;
    }

    using Key = eeng::InputManager::Key;

    bool interactionKeyPressed = input->IsKeyPressed(Key::E);
    if (interactionKeyPressed &&
        interactionKeyPreviouslyPressed &&
        playerNearHorse &&
        currentState == QuestState::BringFood
        )
    {
        currentState = QuestState::Feeding;
    }
    interactionKeyPreviouslyPressed = interactionKeyPressed;

}