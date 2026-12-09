#include "QuestSystem.hpp"
#include "Components.hpp"
#include "InputManager.hpp"
#include <cmath>

void QuestSystem::OnNotify(const Event& event)
{
	if (event.eventType == Event::EventType::TriggerOverlap ||
        event.eventType == Event::EventType::AnimationFinished)
	{
		localEventQueue.push(event);
	}
}

void QuestSystem::update(entt::registry& registry, InputManagerPtr input, EventQueue& eventQueue, float dt)
{
    playerNearHorse = false;
    QuestState previousState = currentState;

    while (!localEventQueue.empty())
    {
        Event eventToProcess = localEventQueue.front();
        localEventQueue.pop();

        if (registry.valid(eventToProcess.id) && eventToProcess.eventType == Event::EventType::AnimationFinished)
        {
            //animation completion

            if (std::holds_alternative<int>(eventToProcess.value))
            {
                int value = std::get<int>(eventToProcess.value);

                if (currentState == QuestState::Feeding &&
                    eventToProcess.id == playerEntity &&
                    value == 3)
                {
                    if (registry.valid(horseEntity) &&
                        registry.all_of<TransformComponent>(horseEntity) &&
                        registry.all_of<MeshComponent>(horseEntity))
                    {
                        auto& horseTransform = registry.get<TransformComponent>(horseEntity);
                        horseOriginalRotation = horseTransform.rotationY;
                        horseReactionTime = 0.0f;

                        currentState = QuestState::HorseReaction;
                    }



                }
            }

        }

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
                        playerEntity = eventToProcess.otherEntity;
                        horseEntity = questTrigger->targetEntity;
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
        !interactionKeyPreviouslyPressed &&
        playerNearHorse &&
        currentState == QuestState::BringFood
        )
    {
        currentState = QuestState::Feeding;
        Event feedReq(Event::EventType::PlayAnimationOnce, playerEntity, 3); //waving animation index is 3
        eventQueue.AddToQueue(feedReq);
    }
    interactionKeyPreviouslyPressed = interactionKeyPressed;

    //horse anim
    if (currentState == QuestState::HorseReaction)
    {
        if (horseEntity != entt::null && registry.all_of<TransformComponent>(horseEntity))
        {
            auto& horseTransform = registry.get<TransformComponent>(horseEntity);
            horseReactionTime += dt;
            
            //mmath
            const float Amplitude = glm::radians(20.0f);
            const float frequency = 1.5;
            const float pi = 2 * acos(0.0);

            float phase = 2 * pi * frequency * horseReactionTime;
             
            float sineValue = std::sin(phase);

            float rotationOffset = Amplitude * sineValue;

            horseTransform.rotationY = horseOriginalRotation + rotationOffset;

            if (horseReactionTime >= horseReactionDuration)
            {
                horseTransform.rotationY = horseOriginalRotation;
                currentState = QuestState::Completed;
            }
        }

    }
    if (currentState != previousState)
    {
        Event event(Event::EventType::QuestStateChanged, playerEntity, static_cast<int>(currentState));
        eventQueue.AddToQueue(event);
    }

}