#pragma once

#include <entt/entt.hpp>
#include "InputManager.hpp"
#include "Camera.hpp"
#include "TransformUtils.hpp"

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

class PlayerControllerSystem
{
public:
	void update(entt::registry& registry, float dt, InputManagerPtr input, Camera& camera);
};

class NPCControllerSystem
{
public:
	void update(entt::registry& registry, float dt);
};

class CameraSystem
{
public:
	void update(entt::registry& registry, InputManagerPtr input, Camera& camera);
};

class AnimationSystem
{
public:
	void update(entt::registry& registry, float dt);
};
