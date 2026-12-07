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

		else if (event.eventType == Event::EventType::NPCSpeedChanged)
		{
			if (!std::holds_alternative<float>(event.value))
				return;

			float newSpeedValue = std::get<float>(event.value);
			NPCMoveSpeed = newSpeedValue;
			npcID = event.id;
		}

		else if (event.eventType == Event::EventType::NPCScaleChanged)
		{
			if (!std::holds_alternative<glm::vec3>(event.value))
				return;

			glm::vec3 newScaleValue = std::get<glm::vec3>(event.value);
			npcTransform = newScaleValue;
			npcID = event.id;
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

	//player speed
	bool playerSpeedChanged = 
		ImGui::SliderFloat(
			"Player move speed",
			&playerMoveSpeed,
			0.01f,
			10.0f
		);

	if (playerSpeedChanged && playerID != entt::null)
	{
		Event newEvent(Event::EventType::ChangePlayerSpeed, playerID, playerMoveSpeed);
		eventQueue.AddToQueue(newEvent);
	}

	//NPC speed
	bool npcSpeedChanged =
		ImGui::SliderFloat(
			"Fox move speed",
			&NPCMoveSpeed,
			0.01f,
			10.0f
		);

	if (npcSpeedChanged && npcID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeNPCSpeed, npcID, NPCMoveSpeed);
		eventQueue.AddToQueue(newEvent);
	}


	//NPC scale
	bool scaleChanged =
		ImGui::DragFloat3(
			"NPC scale",
			&npcTransform.x,
			0.01f,
			0.001f,
			0.1f
		);

	if (scaleChanged && npcID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeNPCScale, npcID, npcTransform);
		eventQueue.AddToQueue(newEvent);
	}

	ImGui::End();
}