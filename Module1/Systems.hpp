#pragma once

#include <entt/entt.hpp>
#include "InputManager.hpp"
#include "Camera.hpp"
#include "TransformUtils.hpp"
#include "EventQueue.hpp"
#include "Event.hpp"
#include "BVH.hpp"

namespace eeng 
{
	class ForwardRenderer;
}

class MovementSystem 
{
public:
	void update(entt::registry& registry, float dt);
};

class RenderSystem 
{
public: 
	void render(entt::registry& registry, eeng::ForwardRenderer* forwardrenderer, TransformUtils transformUtils);
};

class PlayerControllerSystem : public Observer
{
private:
	std::queue<Event> localEventQueue;

public:
	void update(entt::registry& registry, float dt, InputManagerPtr input, Camera& camera, EventQueue& eventQueue);

	void OnNotify(const Event& event) override;
};

class NPCControllerSystem : public Observer
{
private:
	std::queue<Event> localEventQueue;

public:
	void update(entt::registry& registry, float dt, EventQueue& eventQueue);

	void OnNotify(const Event& event) override;
};

class CameraSystem
{
public:
	void update(entt::registry& registry, InputManagerPtr input, Camera& camera);
};

class AnimationSystem : public Observer
{
private:
	std::queue<Event> localEventQueue;

public:
	void update(entt::registry& registry, float dt, EventQueue& eventQueue);

	void OnNotify(const Event& event) override;
};

class CollisionSystem
{
private:
	bool SphereSphereTest(const glm::vec3& sphereCentrA, const glm::vec3& sphereCentrB, float radiusA, float radiusB);

	bool AABBtoAABBTest(const glm::vec3& AABBminA, const glm::vec3& AABBminB, const glm::vec3& AABBmaxA, const glm::vec3& AABBmaxB);

	BVH bvh;

public:
	void update(entt::registry& registry, EventQueue& eventQueue);

	const BVH& GetBVH() const;
};
