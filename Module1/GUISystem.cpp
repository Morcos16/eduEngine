#include "Observer.hpp"
#include "EventQueue.hpp"
#include "GUISystem.hpp"
#include "Event.hpp"
#include "Systems.hpp"
#include "imgui.h"
#include "Components.hpp"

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

		else if (event.eventType == Event::EventType::BLendFactorChanged)
		{
			if (!std::holds_alternative<float>(event.value))
				return;

			float newBlendFactor = std::get<float>(event.value);
			blendFactor = newBlendFactor;
			animationID = event.id;
		}

		else if (event.eventType == Event::EventType::WalkSpeedChanged)
		{
			if (!std::holds_alternative<float>(event.value))
				return;

			float newWalkSpeed = std::get<float>(event.value);
			walkSpeed = newWalkSpeed;
			animationID = event.id;
		}

		else if (event.eventType == Event::EventType::UseLayeringChanged)
		{
			if (!std::holds_alternative<bool>(event.value))
				return;

			bool newBool = std::get<bool>(event.value);
			useLayering = newBool;
			animationID = event.id;
		}

		else if (event.eventType == Event::EventType::SpeedBlendingChanged)
		{
			if (!std::holds_alternative<bool>(event.value))
				return;

			bool newBool = std::get<bool>(event.value);
			useSpeedBlending = newBool;
			animationID = event.id;
		}

		else if (event.eventType == Event::EventType::BaseAnimationChanged)
		{
			if (!std::holds_alternative<int>(event.value))
				return;

			int newBaseAnim = std::get<int>(event.value);
			baseAnimation = newBaseAnim;
			animationID = event.id;
		}

		else if (event.eventType == Event::EventType::SecondaryAnimationChanged)
		{
			if (!std::holds_alternative<int>(event.value))
				return;

			int newSecondaryAnim = std::get<int>(event.value);
			secondaryAnimation = newSecondaryAnim;
			animationID = event.id;
		}

		else if (event.eventType == Event::EventType::CurrentSpeedChanged)
		{
			if (!std::holds_alternative<float>(event.value))
				return;

			float newSpeed = std::get<float>(event.value);
			currentSpeed = newSpeed;
		}

		else if (event.eventType == Event::EventType::QuestStateChanged)
		{
			if (!std::holds_alternative<int>(event.value))
				return;
			
			QuestState questState = static_cast<QuestState>(std::get<int>(event.value));
			cashedQuestState = questState;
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

	ImGui::Begin("Anim Test");
	
	//Checkboxes
	bool layeringChangeReq =
		ImGui::Checkbox(
			"Use Layering",
			&useLayering
		);

	if (layeringChangeReq && animationID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeUseLayering, animationID, useLayering);
		eventQueue.AddToQueue(newEvent);
	}
	
	bool speedBlendReq =
		ImGui::Checkbox(
			"Use SpeedBlending",
			&useSpeedBlending
		);

	if (speedBlendReq && animationID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeSpeedBlending, animationID, useSpeedBlending);
		eventQueue.AddToQueue(newEvent);
	}

	//Sliders (float)
	bool blendFactorChanged =
		ImGui::SliderFloat(
			"Blend Factor",
			&blendFactor,
			0.0f,
			1.0f
		);

	if (blendFactorChanged && animationID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeBlendFactor, animationID, blendFactor);
		eventQueue.AddToQueue(newEvent);
	}

	bool walkSpeedChanged =
		ImGui::SliderFloat(
			"Walk Speed",
			&walkSpeed,
			0.1f,
			7.0f
		);

	if (walkSpeedChanged && animationID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeWalkSpeed, animationID, walkSpeed);
		eventQueue.AddToQueue(newEvent);
	}

	//SLiders (int)
	bool baseAnimChanged = 
		ImGui::SliderInt(
			"Base Animation",
			&baseAnimation,
			1,
			4
		);

	if (baseAnimChanged && animationID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeBaseAnimation, animationID, baseAnimation);
		eventQueue.AddToQueue(newEvent);
	}

	bool secondaryAnimChanged = 
		ImGui::SliderInt(
			"Secondary Animation",
			&secondaryAnimation,
			1,
			4
		);

	if (secondaryAnimChanged && animationID != entt::null)
	{
		Event newEvent(Event::EventType::ChangeSecondaryAnimation, animationID, secondaryAnimation);
		eventQueue.AddToQueue(newEvent);
	}

	ImGui::Text(
		"Current speed: %.2f",
		currentSpeed
	);
	
	ImGui::End();

	ImGui::Begin("Quest");

	switch (cashedQuestState)
	{
	case QuestState::FindFood:
		ImGui::Text("Get free food from the fox");
		break;
	case QuestState::BringFood:
		ImGui::Text("Feed the horse by pressing [ E ] near it");
		break;
	case QuestState::Feeding:
		ImGui::Text("Feeding...");
		break;
	case QuestState::HorseReaction:
		ImGui::Text("Wait for horse reaction!");
		break;
	case QuestState::Completed:
		ImGui::Text("Quest Completed!");
		break;

	}

	ImGui::End();
}