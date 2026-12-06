#include "Observer.hpp"
#include "EventQueue.hpp"
#include "GUISystem.hpp"
#include "Event.hpp"
#include "Systems.hpp"
#include "imgui.h"

#include <iostream>
#include <string>

void GUISystem::OnNotify(const Event& event)
{
	{
		if (event.eventType == Event::EventType::PlayerSpeedChanged)
		{
			if (!std::holds_alternative<float>(event.value))
				return;

			float newSpeedValue = std::get<float>(event.value);
			playerMoveSpeed = newSpeedValue;
			playerID = event.id;
		}

		else if (event.eventType == Event::EventType::ChangePlayerSpeed)
		{
			return;
		}

		else if (event.eventType == Event::EventType::NPCSpeedChanged)
		{
			return;
		}

		else if (event.eventType == Event::EventType::ChangeNPCSpeed)
		{
			return;
		}

		else if (event.eventType == Event::EventType::CollisionDetected)
		{
			return;
		}

		else if (event.eventType == Event::EventType::AnimationFInished)
		{
			return;
		}
	}
}

void GUISystem::renderUI(EventQueue& eventQueue)
{
	ImGui::Begin("Test");

	bool speedChanged = 
		ImGui::SliderFloat(
			"Player move speed",
			&playerMoveSpeed,
			0.01f,
			10.0f
		);

	if (speedChanged && playerID != entt::null)
	{
		Event newEvent(Event::EventType::ChangePlayerSpeed, playerID, playerMoveSpeed);
		eventQueue.AddToQueue(newEvent);
	}

	ImGui::End();
}