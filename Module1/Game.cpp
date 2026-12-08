
#include <entt/entt.hpp>
#include "glmcommon.hpp"
#include "imgui.h"
#include "Log.hpp"
#include "Game.hpp"
#include "Components.hpp"
#include "Camera.hpp"

#include "TestObserver.hpp"
#include "EventQueue.hpp"
#include "Event.hpp"
#include "GUISystem.hpp"

bool Game::init()
{
    forwardRenderer = std::make_shared<eeng::ForwardRenderer>();
    forwardRenderer->init("shaders/phong_vert.glsl", "shaders/phong_frag.glsl");

    shapeRenderer = std::make_shared<ShapeRendering::ShapeRenderer>();
    shapeRenderer->init();

    sceneInit.Initialize(registry);

    eventQueue.RegisterObserver(&playerControllerSystem);
    eventQueue.RegisterObserver(&npcControllerSystem);
    eventQueue.RegisterObserver(&guiSystem);
    eventQueue.RegisterObserver(&animationSystem);
    eventQueue.RegisterObserver(&questSystem);

    auto animationView = registry.view<AnimationComponent, PlayerControllerComponent>();
    for (auto entity : animationView)
    {
        auto& animationComponent = animationView.get<AnimationComponent>(entity);

        bool currentLayeringVal = animationComponent.useLayering;
        bool currentSpeedBlendVal = animationComponent.useSpeedBlending;

        float currentBlendFacVal = animationComponent.blendFactor;
        float currentWalkSpeedVal = animationComponent.walkSpeed;

        int currentBaseAnim = animationComponent.baseAnimation;
        int currentSecAnim = animationComponent.secondaryAnimation;

        Event layerEvent(Event::EventType::UseLayeringChanged, entity, currentLayeringVal);
        Event speedBlendEvent(Event::EventType::SpeedBlendingChanged, entity, currentSpeedBlendVal);
        eventQueue.AddToQueue(layerEvent);
        eventQueue.AddToQueue(speedBlendEvent);

        Event blendFacEvent(Event::EventType::BLendFactorChanged, entity, currentBlendFacVal);
        Event walkSpeedEvent(Event::EventType::WalkSpeedChanged, entity, currentWalkSpeedVal);
        eventQueue.AddToQueue(blendFacEvent);
        eventQueue.AddToQueue(walkSpeedEvent);

        Event baseAnimEvent(Event::EventType::BaseAnimationChanged, entity, currentBaseAnim);
        Event secAnimEvent(Event::EventType::SecondaryAnimationChanged, entity, currentSecAnim);
        eventQueue.AddToQueue(baseAnimEvent);
        eventQueue.AddToQueue(secAnimEvent);

        Event currentSpeedEvent(Event::EventType::CurrentSpeedChanged, entity, animationComponent.speed);
        eventQueue.AddToQueue(currentSpeedEvent);

        break;
    }

    auto playerView = registry.view<PlayerControllerComponent>();
    for (auto entity : playerView)
    {
        auto& playerController = playerView.get<PlayerControllerComponent>(entity);

        float currentSpeed = playerController.moveSpeed;

        Event startEvent(Event::EventType::PlayerSpeedChanged, entity, currentSpeed);
        eventQueue.AddToQueue(startEvent);

        break;
    }
    auto npcView = registry.view<NPCControllerComponent>();
    for (auto entity : npcView)
    {
        auto& npcController = npcView.get<NPCControllerComponent>(entity);

        float currentSpeed = npcController.moveSpeed;

        Event startEvent(Event::EventType::NPCSpeedChanged, entity, currentSpeed);
        eventQueue.AddToQueue(startEvent);

        break;
    }

    auto npcViewTransform = registry.view<NPCControllerComponent, TransformComponent>();
    for (auto entity : npcViewTransform)
    {
        auto& npcTransform = npcViewTransform.get<TransformComponent>(entity);

        glm::vec3 currentScale = npcTransform.scale;

        Event startEvent(Event::EventType::NPCScaleChanged, entity, currentScale);
        eventQueue.AddToQueue(startEvent);

        break;
    }

    eventQueue.ProcessEvents();

    return true;
}

void Game::update(
    float time,
    float deltaTime,
    InputManagerPtr input)
{

    eventQueue.ProcessEvents();
    playerControllerSystem.update(registry, deltaTime, input, camera, eventQueue);
    npcControllerSystem.update(registry, deltaTime, eventQueue);
    movementSystem.update(registry, deltaTime);
    collisionSystem.update(registry, eventQueue);
    cameraSystem.update(registry, input, camera);

    animationSystem.update(registry, deltaTime, eventQueue);
    questSystem.update(registry, input, eventQueue, deltaTime);
    //updateCamera(input);



    using Key = eeng::InputManager::Key;

    bool skeletonKeyPressed = input->IsKeyPressed(Key::B);

    if (skeletonKeyPressed && !skeletonKeyPreviouslyPressed)
    {
        drawSkeleton = !drawSkeleton;
    }

    skeletonKeyPreviouslyPressed = skeletonKeyPressed;

    //updatePlayer(deltaTime, input);

    pointlight.pos = glm::vec3(
        glm_aux::R(time * 0.1f, { 0.0f, 1.0f, 0.0f }) *
        glm::vec4(100.0f, 100.0f, 100.0f, 1.0f));

    // Intersect player view ray with AABBs of other objects 
    // Intersection results are stored in the ray's point_of_contact and can be used for picking, shooting, etc.
    //glm_aux::intersect_ray_AABB(player.viewRay, character_aabb2.min, character_aabb2.max);
    //glm_aux::intersect_ray_AABB(player.viewRay, character_aabb3.min, character_aabb3.max);
    //glm_aux::intersect_ray_AABB(player.viewRay, horse_aabb.min, horse_aabb.max);

    // We can also compute a ray from the current mouse position picking etc
    // Let's try it: if the left mouse button is pressed, 
    // compute a ray from the camera through the mouse cursor and log it
    if (input->GetMouseState().rightButton)
    {
        // Note: mouse Y is typically inverted in window coordinates, so we flip it here to get the correct ray direction
        glm::ivec2 windowPos(camera.mouse_xy_prev.x, matrices.windowSize.y - camera.mouse_xy_prev.y);
        
        // Compute a ray from the camera through the mouse cursor
        auto ray = glm_aux::world_ray_from_window_coords(windowPos, matrices.V, matrices.P, matrices.VP);
        
        // Now we can use the ray for picking, intersection tests, etc. For now, let's just log it.
        eeng::Log("Picking ray origin = %s, dir = %s",
            glm_aux::to_string(ray.origin).c_str(),
            glm_aux::to_string(ray.dir).c_str());
    }
}

void Game::render(
    float time,
    int windowWidth,
    int windowHeight)
{
    guiSystem.renderUI(eventQueue);

    matrices.windowSize = glm::ivec2(windowWidth, windowHeight);


    // Projection matrix
    const float aspectRatio = float(windowWidth) / windowHeight;
    matrices.P = glm::perspective(glm::radians(60.0f), aspectRatio, camera.nearPlane, camera.farPlane);
    // View matrix
    matrices.V = glm::lookAt(camera.pos, camera.lookAt, camera.up);
    // Viewport matrix
    matrices.VP = glm_aux::create_viewport_matrix(0.0f, 0.0f, windowWidth, windowHeight, 0.0f, 1.0f);
    // Begin rendering pass
    forwardRenderer->beginPass(matrices.P, matrices.V, pointlight.pos, pointlight.color, camera.pos);

    renderSystem.render(registry, forwardRenderer.get(), transformUtils);

    //// Explanation: Nodes in the "mixamorig:Spine" branch (upper body) gets the 'wave' clip, while the rest (lower body) gets the 'walk' clip.
    //eeng::AnimationBranchDesc upperBodyFilter;
    //upperBodyFilter.root_node_name = "mixamorig:Spine";
    //upperBodyFilter.mode = rightCharacterSubtreeUsesWave
    //    ? eeng::AnimationBranchDesc::Mode::IncludeSubtree
    //    : eeng::AnimationBranchDesc::Mode::ExcludeSubtree;

    //// End rendering pass
    //drawcallCount = forwardRenderer->endPass();

    forwardRenderer->endPass();

    // Debug draw player view ray
    // Green line if the ray hits an object, white line if it doesn't.
    //if (player.viewRay)
    //{
    //    shapeRenderer->push_states(ShapeRendering::Color4u{ 0xff00ff00 });
    //    shapeRenderer->push_line(player.viewRay.origin, player.viewRay.point_of_contact());
    //}
    //else
    //{
    //    shapeRenderer->push_states(ShapeRendering::Color4u{ 0xffffffff });
    //    shapeRenderer->push_line(player.viewRay.origin, player.viewRay.origin + player.viewRay.dir * 100.0f);
    //}
    //shapeRenderer->pop_states<ShapeRendering::Color4u>();

    // Debug draw object bases
    //{
    //    shapeRenderer->push_basis_basic(characterWorldMatrix1, 1.0f);
    //    shapeRenderer->push_basis_basic(characterWorldMatrix2, 1.0f);
    //    shapeRenderer->push_basis_basic(characterWorldMatrix3, 1.0f);
    //    shapeRenderer->push_basis_basic(grassWorldMatrix, 1.0f);
    //    shapeRenderer->push_basis_basic(horseWorldMatrix, 1.0f);
    //    shapeRenderer->push_basis_basic(foxWorldMatrix, 1.0f);
    //}

    // Debug draw AABBs
    //{
    //    shapeRenderer->push_states(ShapeRendering::Color4u{ 0xFFE61A80 });
    //    shapeRenderer->push_AABB(character_aabb1.min, character_aabb1.max);
    //    shapeRenderer->push_AABB(character_aabb2.min, character_aabb2.max);
    //    shapeRenderer->push_AABB(character_aabb3.min, character_aabb3.max);
    //    shapeRenderer->push_AABB(horse_aabb.min, horse_aabb.max);
    //    shapeRenderer->push_AABB(grass_aabb.min, grass_aabb.max);
    //    shapeRenderer->pop_states<ShapeRendering::Color4u>();inget.taskigt!
    //}

    //sphere collider visual
    auto viewSphere = registry.view<
        SphereColliderComponent,
        TransformComponent
        >();

    for (auto entity : viewSphere)
    {
        auto& sphereCol = viewSphere.get<SphereColliderComponent>(entity);
        auto& sphereTransform = viewSphere.get<TransformComponent>(entity);

        glm::vec3 sphereCenter = (sphereTransform.position + sphereCol.centerOffset);
        glm::mat4 sphereMatrix = glm_aux::T(sphereCenter);

        if (sphereCol.isColliding)
            shapeRenderer->push_states(ShapeRendering::Color4u::Red);
        else
            shapeRenderer->push_states(ShapeRendering::Color4u::Green);
        shapeRenderer->push_states(sphereMatrix);
        shapeRenderer->push_sphere_wireframe(sphereCol.radius, sphereCol.radius);
        shapeRenderer->pop_states<glm::mat4>();
        shapeRenderer->pop_states<ShapeRendering::Color4u>();
    }

    //AABB collider visual
    auto viewAABB = registry.view<
        AABBColliderComponent,
        TransformComponent
        >();

    for (auto entity : viewAABB)
    {
        auto& aabbCol = viewAABB.get<AABBColliderComponent>(entity);
        auto& aabbTransform = viewAABB.get<TransformComponent>(entity);

        glm::vec3 wordlMin = aabbTransform.position + aabbCol.min;
        glm::vec3 wordlMax = aabbTransform.position + aabbCol.max;

        if (aabbCol.isColliding)
            shapeRenderer->push_states(ShapeRendering::Color4u::Red);
        else if (aabbCol.isTrigger)
            shapeRenderer->push_states(ShapeRendering::Color4u::Purple);
        else
            shapeRenderer->push_states(ShapeRendering::Color4u::Green);
        shapeRenderer->push_AABB(wordlMin, wordlMax);
        shapeRenderer->pop_states<ShapeRendering::Color4u>();
    }

    //BVH visualization
    const auto& currentBVH = collisionSystem.GetBVH();
    const auto& bvhNodes = currentBVH.GetNodes();

    for (const auto& node : bvhNodes)
    {
        if (node.left >= 0 && node.right >= 0)
        {
            shapeRenderer->push_states(ShapeRendering::Color4u::Yellow);
            shapeRenderer->push_AABB(node.min, node.max);
            shapeRenderer->pop_states<ShapeRendering::Color4u>();
        }

    }
#if 0
    // Demo draw other shapes
    {
        shapeRenderer->push_states(glm_aux::T(glm::vec3(0.0f, 0.0f, -5.0f)));
        ShapeRendering::DemoDraw(shapeRenderer);
        shapeRenderer->pop_states<glm::mat4>();
    }
#endif
    if (drawSkeleton)
    {
        auto view = registry.view<
            TransformComponent,
            MeshComponent>();

        for (auto entity : view)
        {
            auto& transform = view.get<TransformComponent>(entity);

            auto& meshComponent = view.get<MeshComponent>(entity);

            auto& mesh = meshComponent.mesh;

            if (!mesh || mesh->boneMatrices.empty())
            {
                continue;
            }

            glm::mat4 worldMatrix = transformUtils.CreateWorldMatrix(transform);

            for (size_t i = 0; i < mesh->boneMatrices.size(); i++)
            {
                auto IBverse = glm::inverse(mesh->m_bones[i].inversebind_tfm);

                glm::mat4 global = worldMatrix * mesh->boneMatrices[i] * IBverse;

                glm::vec3 pos = glm::vec3(global[3]);

                glm::vec3 right = glm::normalize(glm::vec3(global[0]));
                glm::vec3 up = glm::normalize(glm::vec3(global[1]));
                glm::vec3 fwd = glm::normalize(glm::vec3(global[2]));

                shapeRenderer->push_states(ShapeRendering::Color4u::Red);
                shapeRenderer->push_line(pos, pos + axisLen * right);

                shapeRenderer->push_states(ShapeRendering::Color4u::Green);
                shapeRenderer->push_line(pos, pos + axisLen * up);

                shapeRenderer->push_states(ShapeRendering::Color4u::Blue);
                shapeRenderer->push_line(pos, pos + axisLen * fwd);

                shapeRenderer->pop_states <ShapeRendering::Color4u>();
                shapeRenderer->pop_states <ShapeRendering::Color4u>();
                shapeRenderer->pop_states <ShapeRendering::Color4u>();
            }
        }
    }

    // Draw shape batches (lines etc)
    shapeRenderer->render(matrices.P * matrices.V);
    shapeRenderer->post_render();
}

//void Game::renderUI()
//{
    //// Begin game info ImGui window
    //ImGui::Begin("Game Info");

    //ImGui::Text("Drawcall count %i", drawcallCount);

    //// Color picker for light color
    //if (ImGui::ColorEdit3("Light color",
    //    glm::value_ptr(pointlight.color),
    //    ImGuiColorEditFlags_NoInputs))
    //{
    //}

    //auto view = registry.view<MeshComponent, PlayerControllerComponent>();

    //for (auto entity : view)
    //{
    //    auto& meshComponent = registry.get<MeshComponent>(entity);
    //    auto& characterMesh = meshComponent.mesh;

    //    ImGui::Separator();
    //    ImGui::Text("Middle Character (controllable): Single Clip");

    //    // Combo (drop-down) for animation clip
    //    int curAnimIndex = middleCharacterAnimIndex;
    //    std::string label = (curAnimIndex == -1 ? "Bind pose" : characterMesh->getAnimationName(curAnimIndex));
    //    if (ImGui::BeginCombo("Clip##middle_animclip", label.c_str()))
    //    {
    //        // Bind pose item
    //        const bool isSelected = (curAnimIndex == -1);
    //        if (ImGui::Selectable("Bind pose", isSelected))
    //            curAnimIndex = -1;
    //        if (isSelected)
    //            ImGui::SetItemDefaultFocus();

    //        // Clip items
    //        for (int i = 0; i < characterMesh->getNbrAnimations(); i++)
    //        {
    //            const bool isSelected = (curAnimIndex == i);
    //            const auto label = characterMesh->getAnimationName(i) + "##" + std::to_string(i);
    //            if (ImGui::Selectable(label.c_str(), isSelected))
    //                curAnimIndex = i;
    //            if (isSelected)
    //                ImGui::SetItemDefaultFocus();
    //        }
    //        ImGui::EndCombo();
    //    }
    //    middleCharacterAnimIndex = curAnimIndex;
    //    ImGui::SliderFloat("Animation speed##middle_speed", &characterAnimSpeed, 0.1f, 5.0f);
    //}

    //ImGui::Separator();
    //ImGui::Text("Left Character: 2-Clip Blend");
    //ImGui::Text("Idle (1) + Walking (2)");
    //ImGui::SliderFloat("Blend factor##left_blend", &leftCharacterAnimBlend, 0.0f, 1.0f);

    //ImGui::Separator();
    //ImGui::Text("Right Character: Filtered Blend");
    //ImGui::Text("Walking (2) + Waving (3)");
    //ImGui::Text("Branch root: mixamorig:Spine");
    //ImGui::Checkbox("Spine subtree uses waving", &rightCharacterSubtreeUsesWave);

    //ImGui::End(); // end info window

    //// In-world position label at horse position
    //const auto VP_P_V = matrices.VP * matrices.P * matrices.V;
    //auto world_pos = glm::vec3(0,0,0);
    //glm::ivec2 window_coords;
    //if (glm_aux::window_coords_from_world_pos(world_pos, VP_P_V, window_coords))
    //{
    //    // Draw an ImGui label at the projected window coordinates of the horse
    //    ImGui::SetNextWindowPos(
    //        ImVec2{ float(window_coords.x), float(matrices.windowSize.y - window_coords.y) },
    //        ImGuiCond_Always,
    //        ImVec2{ 0.0f, 0.0f });
    //    ImGui::PushStyleColor(ImGuiCol_WindowBg, 0x80000000);
    //    ImGui::PushStyleColor(ImGuiCol_Text, 0xffffffff);

    //    ImGuiWindowFlags flags =
    //        ImGuiWindowFlags_NoDecoration |
    //        ImGuiWindowFlags_NoInputs |
    //        // ImGuiWindowFlags_NoBackground |
    //        ImGuiWindowFlags_AlwaysAutoResize;

    //    if (ImGui::Begin("window_name", nullptr, flags))
    //    {
    //        ImGui::Text("In-world GUI element");
    //        ImGui::Text("Window pos (%i, %i)", window_coords.x, window_coords.y);
    //        ImGui::Text("World pos (%1.1f, %1.1f, %1.1f)", world_pos.x, world_pos.y, world_pos.z);
    //        ImGui::End();
    //    }
    //    ImGui::PopStyleColor(2);
    //}
//
//}

void Game::destroy()
{
    eventQueue.UnregisterObserver(&playerControllerSystem);
    eventQueue.UnregisterObserver(&npcControllerSystem);
    eventQueue.UnregisterObserver(&guiSystem);
    eventQueue.UnregisterObserver(&animationSystem);
    eventQueue.UnregisterObserver(&questSystem);
}
