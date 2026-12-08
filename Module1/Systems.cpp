#include "Systems.hpp"
#include "Components.hpp"

#include <cmath>
#include <algorithm>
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

void AnimationSystem::update(entt::registry& registry, float dt, EventQueue& eventQueue)
{
    while (!localEventQueue.empty())
    {
        Event eventToProcess = localEventQueue.front();
        localEventQueue.pop();

        if (registry.valid(eventToProcess.id))
        {
            auto* animationComponent = registry.try_get<AnimationComponent>(eventToProcess.id);

            //layering
            if (std::holds_alternative<bool>(eventToProcess.value) && 
                animationComponent != nullptr &&
                eventToProcess.eventType == Event::EventType::ChangeUseLayering)
            {
                bool reqValue = std::get<bool>(eventToProcess.value);
                animationComponent->useLayering = reqValue;

                Event sendEvent(Event::EventType::UseLayeringChanged, eventToProcess.id, reqValue);
                eventQueue.AddToQueue(sendEvent);
            }

            //speed blending
            if (std::holds_alternative<bool>(eventToProcess.value) &&
                animationComponent != nullptr &&
                eventToProcess.eventType == Event::EventType::ChangeSpeedBlending)
            {
                bool reqValue = std::get<bool>(eventToProcess.value);
                animationComponent->useSpeedBlending = reqValue;

                Event sendEvent(Event::EventType::SpeedBlendingChanged, eventToProcess.id, reqValue);
                eventQueue.AddToQueue(sendEvent);
            }

            //blend factor
            if (std::holds_alternative<float>(eventToProcess.value) &&
                animationComponent != nullptr &&
                eventToProcess.eventType == Event::EventType::ChangeBlendFactor)
            {
                float reqValue = std::get<float>(eventToProcess.value);
                animationComponent->blendFactor = reqValue;

                Event sendEvent(Event::EventType::BLendFactorChanged, eventToProcess.id, reqValue);
                eventQueue.AddToQueue(sendEvent);
            }

            //walk speed
            if (std::holds_alternative<float>(eventToProcess.value) &&
                animationComponent != nullptr &&
                eventToProcess.eventType == Event::EventType::ChangeWalkSpeed)
            {
                float reqValue = std::get<float>(eventToProcess.value);
                animationComponent->walkSpeed = reqValue;

                Event sendEvent(Event::EventType::WalkSpeedChanged, eventToProcess.id, reqValue);
                eventQueue.AddToQueue(sendEvent);
            }

            //base anim
            if (std::holds_alternative<int>(eventToProcess.value) &&
                animationComponent != nullptr &&
                eventToProcess.eventType == Event::EventType::ChangeBaseAnimation)
            {
                int reqValue = std::get<int>(eventToProcess.value);
                animationComponent->baseAnimation = reqValue;

                Event sendEvent(Event::EventType::BaseAnimationChanged, eventToProcess.id, reqValue);
                eventQueue.AddToQueue(sendEvent);
            }

            //secondary anim
            if (std::holds_alternative<int>(eventToProcess.value) &&
                animationComponent != nullptr &&
                eventToProcess.eventType == Event::EventType::ChangeSecondaryAnimation)
            {
                int reqValue = std::get<int>(eventToProcess.value);
                animationComponent->secondaryAnimation = reqValue;

                Event sendEvent(Event::EventType::SecondaryAnimationChanged, eventToProcess.id, reqValue);
                eventQueue.AddToQueue(sendEvent);
            }

            //feeding anim (waving)
            if (std::holds_alternative<int>(eventToProcess.value) &&
                animationComponent != nullptr &&
                eventToProcess.eventType == Event::EventType::PlayAnimationOnce)
            {
                animationComponent->playingOneShot = true;
                int reqValue = std::get<int>(eventToProcess.value);
                animationComponent->oneShotAnimationIndex = reqValue;
                animationComponent->oneShotTime = 0.0f;
                animationComponent->oneShotDuration = 3.0f;
            }
        }
    }


    auto view = registry.view<MeshComponent, AnimationComponent>();

    for (auto entity : view)
    {
        auto& mesh = view.get <MeshComponent>(entity);
        auto& animation = view.get<AnimationComponent>(entity);

        if (!mesh.mesh)
            continue;

        if (animation.playingOneShot)
        {
            animation.oneShotTime += dt;
            mesh.mesh->animate(
                animation.oneShotAnimationIndex,
                animation.oneShotTime
            );
            if (animation.oneShotTime >= animation.oneShotDuration)
            {
                animation.playingOneShot = false;
                Event animEvent(Event::EventType::AnimationFinished, entity, animation.oneShotAnimationIndex);
                eventQueue.AddToQueue(animEvent);
            }
            continue;
        }

        animation.time += dt;
        auto* velocity = registry.try_get<LinearVelocityComponent>(entity);
        if (velocity)
        {
            float tempStorage = glm::length(velocity->velocity);

            float speedDifABS = std::abs(animation.speed - tempStorage);

            if (speedDifABS >= 0.01f)
            {
                Event sendEvent(Event::EventType::CurrentSpeedChanged, entity, tempStorage);
                eventQueue.AddToQueue(sendEvent);
            }

            animation.speed = tempStorage;
        }

        int oldBaseAnim = animation.baseAnimation;
        int oldSecondaryAnim = animation.secondaryAnimation;
        float oldBlendFactor = animation.blendFactor;

        if (animation.useSpeedBlending && !animation.useLayering)
        {
            if (velocity)
            {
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
                        (animation.speed - animation.walkSpeed) /
                        (animation.runSpeed - animation.walkSpeed),
                        0.0f,
                        1.0f
                    );
                }
            }
        }

        if (oldBaseAnim != animation.baseAnimation)
        {
            Event sendEvent(Event::EventType::BaseAnimationChanged, entity, animation.baseAnimation);
            eventQueue.AddToQueue(sendEvent);
        }

        if (oldSecondaryAnim != animation.secondaryAnimation)
        {
            Event sendEvent(Event::EventType::SecondaryAnimationChanged, entity, animation.secondaryAnimation);
            eventQueue.AddToQueue(sendEvent);
        }

        float blendDif = std::abs(animation.blendFactor - oldBlendFactor);

        if (blendDif >= 0.01f)
        {
            Event sendEvent(Event::EventType::BLendFactorChanged, entity, animation.blendFactor);
            eventQueue.AddToQueue(sendEvent);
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

void AnimationSystem::OnNotify(const Event& event)
{
    if (event.eventType == Event::EventType::ChangeUseLayering || 
        event.eventType == Event::EventType::ChangeSpeedBlending ||
        event.eventType == Event::EventType::ChangeBlendFactor || 
        event.eventType == Event::EventType::ChangeWalkSpeed || 
        event.eventType == Event::EventType::ChangeBaseAnimation || 
        event.eventType == Event::EventType::PlayAnimationOnce || 
        event.eventType == Event::EventType::ChangeSecondaryAnimation)
    {
        localEventQueue.push(event);
    }
}
bool CollisionSystem::SphereSphereTest(const glm::vec3& sphereCentrA, const glm::vec3& sphereCentrB, float radiusA, float radiusB)
{
    glm::vec3 vecDiff = sphereCentrA - sphereCentrB;
    float vecLength = glm::length(vecDiff);

    if (vecLength < radiusA + radiusB)
        return true;
    else
        return false;
}

bool CollisionSystem::AABBtoAABBTest(const glm::vec3& AABBminA, const glm::vec3& AABBminB, const glm::vec3& AABBmaxA, const glm::vec3& AABBmaxB)
{
    bool xCol = false;
    bool yCol = false;
    bool zCol = false;

    if (AABBminA.x < AABBmaxB.x && AABBmaxA.x > AABBminB.x)
        xCol = true;

    if (AABBminA.y < AABBmaxB.y && AABBmaxA.y > AABBminB.y)
        yCol = true;

    if (AABBminA.z < AABBmaxB.z && AABBmaxA.z > AABBminB.z)
        zCol = true;

    if (xCol && yCol && zCol)
        return true;
    else
        return false;
}

void CollisionSystem::update(entt::registry& registry, EventQueue& eventQueue)
{
    const int maxIterations = 5;
    
    std::vector<std::pair<entt::entity, entt::entity>> emittedPairs;

    auto viewSphere = registry.view<
        SphereColliderComponent,
        TransformComponent
        >();

    for (auto entity : viewSphere)
    {
        auto& sphereCol = viewSphere.get<SphereColliderComponent>(entity);
        sphereCol.isColliding = false;
    }

    auto viewAABB = registry.view<
        AABBColliderComponent,
        TransformComponent
    >();

    for (auto entity : viewAABB)
    {
        auto& aabbCol = viewAABB.get<AABBColliderComponent>(entity);
        aabbCol.isColliding = false;
    }
    
    for (int i = 0; i < maxIterations; i++)
    {
        bvh.Build(registry);

        bool collisionResolved = false;
    
        auto potentialPairs = bvh.FindCollisionPair();

        for (const auto& pair : potentialPairs)
        {
            entt::entity entityA = pair.first;
            entt::entity entityB = pair.second;

            auto* entityASphere = registry.try_get<SphereColliderComponent>(entityA);
            auto* entityBSphere = registry.try_get<SphereColliderComponent>(entityB);

            auto& entityAAABB = registry.get<AABBColliderComponent>(entityA);
            auto& entityBAABB = registry.get<AABBColliderComponent>(entityB);

            auto& entityATransform = registry.get<TransformComponent>(entityA);
            auto& entityBTransform = registry.get<TransformComponent>(entityB);

            if (entityASphere == nullptr || entityBSphere == nullptr)
                continue;

            
            auto pairLocation = std::find(emittedPairs.begin(), emittedPairs.end(), pair);
            bool alreadyEmitted = pairLocation != emittedPairs.end();
                
            glm::vec3 sphereCenterA = (entityATransform.position + entityASphere->centerOffset);
            glm::vec3 sphereCenterB = (entityBTransform.position + entityBSphere->centerOffset);

            if (SphereSphereTest(sphereCenterA, sphereCenterB, entityASphere->radius, entityBSphere->radius))
            {
                glm::vec3 worldMinA = entityATransform.position + entityAAABB.min;
                glm::vec3 worldMaxA = entityATransform.position + entityAAABB.max;

                glm::vec3 worldMinB = entityBTransform.position + entityBAABB.min;
                glm::vec3 worldMaxB = entityBTransform.position + entityBAABB.max;

                if (AABBtoAABBTest(worldMinA, worldMinB, worldMaxA, worldMaxB))
                {
                    bool isTriggerA = entityAAABB.isTrigger;
                    bool isTriggerB = entityBAABB.isTrigger;

                    if (isTriggerA && isTriggerB)
                        continue;

                    entityASphere->isColliding = true;
                    entityBSphere->isColliding = true;

                    entityAAABB.isColliding = true;
                    entityBAABB.isColliding = true;

                    if (isTriggerA || isTriggerB)
                    {
                        if (!alreadyEmitted)
                        {
                            if (isTriggerA)
                            {
                                Event colTrigEvent(Event::EventType::TriggerOverlap, entityA, true, entityB);
                                eventQueue.AddToQueue(colTrigEvent);
                            }
                            else
                            {
                                Event colTrigEvent(Event::EventType::TriggerOverlap, entityB, true, entityA);
                                eventQueue.AddToQueue(colTrigEvent);
                            }
                            emittedPairs.emplace_back(entityA, entityB);
                        }
                        continue;
                    }

                    if(!alreadyEmitted)
                    { 
                        Event colEventA(Event::EventType::CollisionDetected, entityA, true, entityB);
                        Event colEventB(Event::EventType::CollisionDetected, entityB, true, entityA);
                        eventQueue.AddToQueue(colEventA);
                        eventQueue.AddToQueue(colEventB);
                        emittedPairs.emplace_back(entityA, entityB);
                    }

                    bool isMovableA = registry.all_of<LinearVelocityComponent>(pair.first);
                    bool isMovableB = registry.all_of<LinearVelocityComponent>(pair.second);

                    float penetrationXNegative = std::abs(worldMaxA.x - worldMinB.x);
                    float penetrationXPositive = std::abs(worldMaxB.x - worldMinA.x);

                    float penetrationZNegative = std::abs(worldMaxA.z - worldMinB.z);
                    float penetrationZPositive = std::abs(worldMaxB.z - worldMinA.z);

                    float minPenetrationX = penetrationXNegative < penetrationXPositive ? -penetrationXNegative : penetrationXPositive;
                    float minPenetrationZ = penetrationZNegative < penetrationZPositive ? -penetrationZNegative : penetrationZPositive;

                    glm::vec3 correction = std::abs(minPenetrationX) < std::abs(minPenetrationZ) ? glm::vec3{ minPenetrationX, 0, 0 } : glm::vec3{ 0, 0, minPenetrationZ };

                    if (isMovableA && isMovableB)
                    {
                        entityATransform.position += (correction / 2.0f);
                        entityBTransform.position -= (correction / 2.0f);
                        collisionResolved = true;
                    }
                    else if (isMovableA && !isMovableB)
                    {
                        entityATransform.position += correction;
                        collisionResolved = true;
                    }
                    else if (isMovableB && !isMovableA)
                    {
                        entityBTransform.position -= correction;
                        collisionResolved = true;
                    }
                }
            }
            else
                continue;
        }
        if (!collisionResolved)
            break;
    }
    bvh.Build(registry);
}

const BVH& CollisionSystem::GetBVH() const
{
    return bvh;
}
