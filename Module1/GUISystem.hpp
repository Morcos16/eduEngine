#pragma once

#include "Observer.hpp"
#include "EventQueue.hpp"

class GUISystem : public Observer
{
private:
	float playerMoveSpeed = 0.0f;
	entt::entity playerID = entt::null;

public:
	void OnNotify(const Event& event) override;

	void renderUI(EventQueue& eventQueue);
};