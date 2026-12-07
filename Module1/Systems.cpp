#include "Systems.hpp"
#include "Components.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "ForwardRenderer.hpp"
#include "InputManager.hpp"
#include "glmcommon.hpp"
#include "Camera.hpp"
#include "RenderableMesh.hpp"
#include "TransformUtils.hpp"
#include "EventQueue.hpp"
#include "Event.hpp"

void MovementSystem::update(entt::registry& registry, float dt) 
{
    auto view = registry.view<TransformComponent, LinearVelocityComponent>();

    for (auto entity : view)
    {
        auto& transform = view.get<TransformComponent>(entity);
        auto& velocity = view.get<LinearVelocityComponent>(entity);

        transform.position += velocity.velocity * dt;
    }
}

void RenderSystem::render(entt::registry& registry, eeng::ForwardRenderer* forwardRenderer, TransformUtils transformUtils) 
{
    auto view = registry.view<TransformComponent, MeshComponent>();

    for (auto entity : view)
    {
        auto& transform = view.get<TransformComponent>(entity);
        auto& mesh = view.get<MeshComponent>(entity);

        glm::mat4 worldMatrix = transformUtils.CreateWorldMatrix(transform);

        forwardRenderer->renderMesh(mesh.mesh, worldMatrix);
    }
}

void PlayerControllerSystem::update(entt::registry& registry, float dt, InputManagerPtr input, Camera& camera, EventQueue& eventQueue)
{
    while (!localEventQueue.empty())
    {
        Event eventToProcess = localEventQueue.front();
        localEventQueue.pop();

        if (registry.valid(eventToProcess.id))
        {
            auto* playerControllerComponent = registry.try_get<PlayerControllerComponent>(eventToProcess.id);
            if (std::holds_alternative<float>(eventToProcess.value) && playerControllerComponent != nullptr)
            {
                float requestedSpeed = std::get<float>(eventToProcess.value);
                playerControllerComponent->moveSpeed = requestedSpeed;

                Event sendEvent(Event::EventType::PlayerSpeedChanged, eventToProcess.id, requestedSpeed);
                eventQueue.AddToQueue(sendEvent);
            }
        }
    }



    using Key = eeng::InputManager::Key;
    bool W = input->IsKeyPressed(Key::W);
    bool A = input->IsKeyPressed(Key::A);
    bool S = input->IsKeyPressed(Key::S);
    bool D = input->IsKeyPressed(Key::D);

    auto view = registry.view <
        TransformComponent,
        LinearVelocityComponent,
        PlayerControllerComponent>();
    
    for (auto entity : view) 
    {
        auto& velocity = view.get<LinearVelocityComponent>(entity);
        auto& controller = view.get<PlayerControllerComponent>(entity);

        glm::vec3 fwd = glm::vec3(glm_aux::R(camera.yaw, glm_aux::vec3_010) * glm::vec4(0, 0, -1, 0));
        glm::vec3 right = glm::cross(fwd, glm_aux::vec3_010);

        glm::vec3 movementDirection{ 0.0f };

        movementDirection += fwd * ((W ? 1.0f : 0.0f) + (S ? -1.0f : 0.0f));
        movementDirection += right * ((A ? -1.0f : 0.0f) + (D ? 1.0f : 0.0f));

        if (glm::length(movementDirection) > 0.0f) {
            movementDirection = glm::normalize(movementDirection);
        }

        velocity.velocity = movementDirection * controller.moveSpeed;
    }
}

void PlayerControllerSystem::OnNotify(const Event& event)
{
    if (event.eventType == Event::EventType::ChangePlayerSpeed)
    {
        localEventQueue.push(event);
    }
}

void NPCControllerSystem::update(entt::registry& registry, float dt, EventQueue& eventQueue)
{
    while (!localEventQueue.empty())
    {
        Event eventToProcess = localEventQueue.front();
        localEventQueue.pop();

        if (registry.valid(eventToProcess.id))
        {
            auto* npcControllerComponent = registry.try_get<NPCControllerComponent>(eventToProcess.id);
            if (std::holds_alternative<float>(eventToProcess.value) && 
                npcControllerComponent != nullptr&&
                eventToProcess.eventType == Event::EventType::ChangeNPCSpeed)
            {
                float requestedSpeed = std::get<float>(eventToProcess.value);
                npcControllerComponent->moveSpeed = requestedSpeed;

                Event sendEvent(Event::EventType::NPCSpeedChanged, eventToProcess.id, requestedSpeed);
                eventQueue.AddToQueue(sendEvent);
            }

            auto* npcTransform = registry.try_get<TransformComponent>(eventToProcess.id);
            if (std::holds_alternative<glm::vec3>(eventToProcess.value) && 
                npcTransform != nullptr &&
                eventToProcess.eventType == Event::EventType::ChangeNPCScale)
            {
                glm::vec3 requestedTransform = std::get<glm::vec3>(eventToProcess.value);
                npcTransform->scale = requestedTransform;

                Event sendEvent(Event::EventType::NPCScaleChanged, eventToProcess.id, requestedTransform);
                eventQueue.AddToQueue(sendEvent);
            }
        }
    }


    auto view = registry.view <
        TransformComponent,
        NPCControllerComponent,
        LinearVelocityComponent>();

    for (auto entity : view)
    {
        auto& transform = view.get<TransformComponent>(entity);
        auto& velocity = view.get<LinearVelocityComponent>(entity);
        auto& npc = view.get<NPCControllerComponent>(entity);

        if (npc.waypoints.empty())
            continue;

        glm::vec3 target = npc.waypoints[npc.currentWaypoint];
        glm::vec3 direction = target - transform.position;

        float distance = glm::length(direction);

        if (distance < 0.5f) 
        {
            npc.currentWaypoint++;
            if (npc.currentWaypoint >= npc.waypoints.size())
                npc.currentWaypoint = 0;
        }

        if (distance > 0.001f)
        {
            direction = glm::normalize(direction);
        }

        velocity.velocity = direction * npc.moveSpeed;
    }
}

void NPCControllerSystem::OnNotify(const Event& event)
{
    if (event.eventType == Event::EventType::ChangeNPCSpeed || event.eventType == Event::EventType::ChangeNPCScale)
    {
        localEventQueue.push(event);
    }
}

void CameraSystem::update(entt::registry& registry, InputManagerPtr input, Camera& camera)
{
    auto view = registry.view <
        TransformComponent,
        PlayerControllerComponent,
        CameraComponent>();

    for (auto entity : view) 
    {
        auto& transform = view.get<TransformComponent>(entity);
        auto& cameraComponent = view.get<CameraComponent>(entity);

        auto mouse = input->GetMouseState();
        glm::ivec2 mouse_xy{ mouse.x, mouse.y };
        glm::ivec2 mouse_xy_diff{ 0, 0 };

        if (mouse.leftButton && cameraComponent.mouse_xy_prev.x >= 0)
        {
            mouse_xy_diff = cameraComponent.mouse_xy_prev - mouse_xy;
        }

        cameraComponent.mouse_xy_prev = mouse_xy;

        camera.yaw += mouse_xy_diff.x * cameraComponent.sensitivity;
        camera.pitch += mouse_xy_diff.y * cameraComponent.sensitivity;
        camera.pitch = glm::clamp(camera.pitch, -glm::radians(89.0f), 0.0f);

        camera.lookAt = transform.position + glm::vec3(0.0f, cameraComponent.height, 0.0f);

        const glm::vec4 rotatedPos =
            glm_aux::R(camera.yaw, camera.pitch) *
            glm::vec4(0.0f, 0.0f, cameraComponent.distance, 1.0f);

        camera.pos = camera.lookAt + glm::vec3(rotatedPos);

        break;
    }
}

void AnimationSystem::update(entt::registry& registry, float dt)
{
    auto view = registry.view<MeshComponent, AnimationComponent>();

    for (auto entity : view)
    {
        auto& mesh = view.get <MeshComponent>(entity);
        auto& animation = view.get<AnimationComponent>(entity);

        if (!mesh.mesh)
            continue;

        animation.time += dt;

        if (animation.useSpeedBlending && !animation.useLayering)
        {
            auto* velocity = registry.try_get<LinearVelocityComponent>(entity);

            if (velocity)
            {
                animation.speed = glm::length(velocity->velocity);

                if (animation.speed <= animation.walkSpeed)
                {
                    animation.baseAnimation = animation.ideAnimInt;
                    animation.secondaryAnimation = animation.walkingAnimInt;

                    animation.blendFactor = glm::clamp(
                        animation.speed / animation.walkSpeed,
                        0.0f,
                        1.0f
                    );
                }
                else
                {
                    animation.baseAnimation = animation.walkingAnimInt;
                    animation.secondaryAnimation = animation.runningAnimInt;

                    animation.blendFactor = glm::clamp(
                        animation.speed - animation.walkSpeed / 
                        animation.runSpeed - animation.walkSpeed,
                        0.0f,
                        1.0f
                    );
                }

            }
        }

        if (animation.useLayering)
        {
            eeng::AnimationBranchDesc upperBodyFilter;

            upperBodyFilter.root_node_name = "mixamorig:Spine";

            upperBodyFilter.mode = eeng::AnimationBranchDesc::Mode::IncludeSubtree;

            mesh.mesh->animateBlend(
                animation.baseAnimation,
                animation.secondaryAnimation,
                animation.time,
                animation.time,
                upperBodyFilter
            );
        }
        else
        {
            mesh.mesh->animateBlend(animation.baseAnimation, 
                animation.secondaryAnimation, 
                animation.time, 
                animation.time, 
                animation.blendFactor
            );
        }
    }
}