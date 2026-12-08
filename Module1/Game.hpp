#ifndef Game_hpp
#define Game_hpp
#pragma once

#include <entt/entt.hpp>
#include "GameBase.h"
#include "RenderableMesh.hpp"
#include "ForwardRenderer.hpp"
#include "ShapeRenderer.hpp"
#include "Systems.hpp"
#include "Camera.hpp"
#include "TransformUtils.hpp"
#include "SceneInit.hpp"
#include "GUISystem.hpp"
#include "EventQueue.hpp"
#include "QuestSystem.hpp"

/// @brief A Game may hold, update and render 3D geometry and GUI elements
class Game : public eeng::GameBase
{
public:
    /// @brief For game resource initialization
    /// @return 
    bool init() override;

    /// @brief General update method that is called each frame
    /// @param time Total time elapsed in seconds
    /// @param deltaTime Time elapsed since the last frame
    /// @param input Input from mouse, keyboard and controllers
    void update(
        float time,
        float deltaTime,
        InputManagerPtr input) override;

    /// @brief For rendering of game contents
    /// @param time Total time elapsed in seconds
    /// @param screenWidth Current width of the window in pixels
    /// @param screenHeight Current height of the window in pixels
    void render(
        float time,
        int windowWidth,
        int windowHeight) override;

    /// @brief For destruction of game resources
    void destroy() override;

private:
    
    // Registry
    entt::registry registry;
    
    // Systems
    MovementSystem movementSystem;
    RenderSystem renderSystem;
    PlayerControllerSystem playerControllerSystem;
    NPCControllerSystem npcControllerSystem;
    CameraSystem cameraSystem;
    AnimationSystem animationSystem;
    CollisionSystem collisionSystem;

    TransformUtils transformUtils;
    SceneInit sceneInit;

    EventQueue eventQueue;
    GUISystem guiSystem;
    QuestSystem questSystem;
    // Camera
    Camera camera;

    /// @brief For rendering of GUI elements
    //void renderUI();

    // Renderer for rendering imported animated or non-animated models
    eeng::ForwardRendererPtr forwardRenderer;

    // Immediate-mode renderer for basic 2D or 3D primitives
    ShapeRendererPtr shapeRenderer;

    // Entity registry - to use in labs
    std::shared_ptr<entt::registry> entity_registry;

    // Matrices for view, projection and viewport
    struct Matrices
    {
        glm::mat4 V;
        glm::mat4 P;
        glm::mat4 VP;
        glm::ivec2 windowSize;
    } matrices;

    // Light properties
    struct PointLight
    {
        glm::vec3 pos;
        glm::vec3 color{ 1.0f, 1.0f, 0.8f };
    } pointlight;

    // Game entity AABBs (for collision detection or visualization)
    eeng::AABB character_aabb1, character_aabb2, character_aabb3, horse_aabb, fox_aabb, grass_aabb;

    //// Placeholder animation demo state
    //int middleCharacterAnimIndex = 1;
    //float characterAnimSpeed = 1.0f;
    //float leftCharacterAnimBlend = 0.5f;
    //bool rightCharacterSubtreeUsesWave = true;

    //// Stats
    //int drawcallCount = 0;


    //skeleton debugging
    bool drawSkeleton{ true };
    bool skeletonKeyPreviouslyPressed{ false };
    float axisLen{ 0.5f };
};

#endif
