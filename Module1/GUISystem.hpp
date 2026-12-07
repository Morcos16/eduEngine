#pragma once

#include "Observer.hpp"
#include "EventQueue.hpp"

class GUISystem : public Observer
{
private:
	float playerMoveSpeed = 0.0f;
	entt::entity playerID = entt::null;

	float NPCMoveSpeed = 0.0f;
	entt::entity npcID = entt::null;

	glm::vec3 npcTransform = glm::vec3(0.0f, 0.0f, 0.0f);

public:
	void OnNotify(const Event& event) override;

	void renderUI(EventQueue& eventQueue);
};