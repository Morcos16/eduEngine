#pragma once

#include "Observer.hpp"
#include "EventQueue.hpp"
#include "Components.hpp"

class GUISystem : public Observer
{
private:
	//player
	float playerMoveSpeed = 0.0f;
	entt::entity playerID = entt::null;


	//npc
	float NPCMoveSpeed = 0.0f;
	entt::entity npcID = entt::null;

	glm::vec3 npcTransform = glm::vec3(0.0f, 0.0f, 0.0f);

	//anim
	entt::entity animationID = entt::null;
	float blendFactor = 0.0f;
	float walkSpeed = 0.0f;

	bool useLayering = false;
	bool useSpeedBlending = false;

	int baseAnimation = 1;
	int secondaryAnimation = 2;

	float currentSpeed = 0.0f;

	//state
	QuestState cashedQuestState = QuestState::FindFood;

public:
	void OnNotify(const Event& event) override;

	void renderUI(EventQueue& eventQueue);
};