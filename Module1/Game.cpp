
#include <entt/entt.hpp>
#include "glmcommon.hpp"
#include "imgui.h"
#include "Log.hpp"
#include "Game.hpp"
#include "Components.hpp"
#include "Camera.hpp"

bool Game::init()
{
    forwardRenderer = std::make_shared<eeng::ForwardRenderer>();
    forwardRenderer->init("shaders/phong_vert.glsl", "shaders/phong_frag.glsl");

    shapeRenderer = std::make_shared<ShapeRendering::ShapeRenderer>();
    shapeRenderer->init();

    // Do some entt stuff
    //entity_registry = std::make_shared<entt::registry>();
    //auto ent1 = entity_registry->create();
    //struct Tfm
    //{
    //    float x, y, z;
    //};
    //entity_registry->emplace<Tfm>(ent1, Tfm{});

    auto amy = registry.create();
    auto amy2 = registry.create();
    auto moveableAmy = registry.create();
    auto horse = registry.create();
    auto fox = registry.create();
    auto grass = registry.create();
    auto horse2 = registry.create();

    // Grass
    auto grassMesh = std::make_shared<eeng::RenderableMesh>();
    grassMesh->load("assets/grass/grass_trees_merged.fbx", false);

    // Horse
    auto horseMesh = std::make_shared<eeng::RenderableMesh>();
    horseMesh->load("assets/Animals/Horse.fbx", false);

    //fox
    auto foxMesh = std::make_shared<eeng::RenderableMesh>();
    foxMesh->load("assets/Animals/Fox.fbx", false);

    // Character
    characterMesh = std::make_shared<eeng::RenderableMesh>();
    characterMesh->load("assets/Amy/Ch46_nonPBR.fbx");

    // Amy 1 & 2
    auto& amyTransform = registry.emplace<TransformComponent>(amy);
    amyTransform.position = glm::vec3(3, 0, 0);
    amyTransform.scale = glm::vec3(0.03f, 0.03f, 0.03f);
    amyTransform.rotationY = 0.0f;

    registry.emplace<MeshComponent>(
        amy,
        characterMesh
    );
    auto& amy2Transform = registry.emplace<TransformComponent>(amy2);
    amy2Transform.position = glm::vec3(-3, 0, 0);
    amy2Transform.scale = glm::vec3(0.03f, 0.03f, 0.03f);
    amy2Transform.rotationY = 0.0f;

    registry.emplace<MeshComponent>(
        amy2,
        characterMesh
    );

    auto playerMesh = std::make_shared<eeng::RenderableMesh>();

    playerMesh->load("assets/Amy/Ch46_nonPBR.fbx", false);

    playerMesh->load("assets/Amy/idle.fbx", true);
    playerMesh->load("assets/Amy/walking.fbx", true);
    playerMesh->load("assets/Amy/waving.fbx", true);
    playerMesh->load("assets/Amy/running.fbx", true);

    playerMesh->removeTranslationKeys("mixamorig:Hips");
    
    // Playable Amy
    auto& amy3Transform = registry.emplace<TransformComponent>(moveableAmy);
    amy3Transform.position = glm::vec3(0.0f, 0.0f, 0.0f);
    amy3Transform.scale = glm::vec3(0.03f, 0.03f, 0.03f);
    amy3Transform.rotationY = 0.0f;

    registry.emplace<MeshComponent>(
        moveableAmy,
        playerMesh
    );

    registry.emplace<LinearVelocityComponent>(moveableAmy);
    registry.emplace<PlayerControllerComponent>(moveableAmy);
    registry.emplace<CameraComponent>(moveableAmy);

    registry.emplace<AnimationComponent>(moveableAmy);

    //Horse 1 & 2
    auto& horseTransform = registry.emplace<TransformComponent>(horse);
    horseTransform.position = glm::vec3(10, 0, 0);
    horseTransform.scale = glm::vec3(0.01f, 0.01f, 0.01f);
    horseTransform.rotationY = 0.0f;

    registry.emplace<MeshComponent>(
        horse,
        horseMesh
    );

    auto& horseTransform2 = registry.emplace<TransformComponent>(horse2);
    horseTransform2.position = glm::vec3(15, 0, 0);
    horseTransform2.scale = glm::vec3(0.01f, 0.01f, 0.01f);
    horseTransform2.rotationY = 1.571f;

    registry.emplace<MeshComponent>(
        horse2,
        horseMesh
    );

    // Fox
    auto& foxTransform = registry.emplace<TransformComponent>(fox);
    foxTransform.position = glm::vec3(30, 0, 35);
    foxTransform.scale = glm::vec3(0.01f, 0.01f, 0.01f);
    foxTransform.rotationY = 0.0f;

    auto& npc = registry.emplace<NPCControllerComponent>(fox);
    npc.waypoints.push_back(glm::vec3(30, 0, -30));
    npc.waypoints.push_back(glm::vec3(-30, 0, -30));
    npc.waypoints.push_back(glm::vec3(-30, 0, 30));
    npc.waypoints.push_back(glm::vec3(30, 0, 30));

    registry.emplace<LinearVelocityComponent>(fox);

    registry.emplace<MeshComponent>(
        fox,
        foxMesh
    );

    // Grass
    auto& grassTransform = registry.emplace<TransformComponent>(grass);
    grassTransform.position = glm::vec3(0, 0, 0);
    grassTransform.scale = glm::vec3(100.0f, 100.0f, 100.0f);
    grassTransform.rotationY = 0.0f;

    registry.emplace<MeshComponent>(
        grass,
        grassMesh
    );

#if 0
    // Character
    characterMesh->load("assets/Ultimate Platformer Pack/Character/Character.fbx", false);
#endif
#if 0
    // Enemy
    characterMesh->load("assets/Ultimate Platformer Pack/Enemies/Bee.fbx", false);
#endif
#if 0
    // ExoRed 5.0.1 PACK FBX, 60fps, No keyframe reduction
    characterMesh->load("assets/ExoRed/exo_red.fbx");
    characterMesh->load("assets/ExoRed/idle (2).fbx", true);
    characterMesh->load("assets/ExoRed/walking.fbx", true);
    // Remove root motion
    characterMesh->removeTranslationKeys("mixamorig:Hips");
#endif
#if 1
    // Amy 5.0.1 PACK FBX
    //characterMesh->load("assets/Amy/Ch46_nonPBR.fbx");
    characterMesh->load("assets/Amy/idle.fbx", true);
    characterMesh->load("assets/Amy/walking.fbx", true);
    characterMesh->load("assets/Amy/waving.fbx", true);
    // Remove root motion
    characterMesh->removeTranslationKeys("mixamorig:Hips");
#endif
#if 0
    // Eve 5.0.1 PACK FBX
    // Fix for assimp 5.0.1 (https://github.com/assimp/assimp/issues/4486)
    // FBXConverter.cpp, line 648: 
    //      const float zero_epsilon = 1e-6f; => const float zero_epsilon = Math::getEpsilon<float>();
    characterMesh->load("assets/Eve/Eve By J.Gonzales.fbx");
    characterMesh->load("assets/Eve/idle.fbx", true);
    characterMesh->load("assets/Eve/walking.fbx", true);
    // Remove root motion
    characterMesh->removeTranslationKeys("mixamorig:Hips");
#endif

    //grassWorldMatrix = glm_aux::TRS(
    //    { 0.0f, 0.0f, 0.0f },
    //    0.0f, { 0, 1, 0 },
    //    { 100.0f, 100.0f, 100.0f });

    //horseWorldMatrix = glm_aux::TRS(
    //    { 30.0f, 0.0f, -35.0f },
    //    35.0f, { 0, 1, 0 },
    //    { 0.01f, 0.01f, 0.01f });

    //foxWorldMatrix = glm_aux::TRS(
    //    { 30.0f, 0.0f, 35.0f },
    //    35.0f, { 0, 1, 0 },
    //    { 0.01f, 0.01f, 0.01f });

    characterMesh->animate(-1, 0.0f);

    return true;
}

void Game::update(
    float time,
    float deltaTime,
    InputManagerPtr input)
{
    playerControllerSystem.update(registry, deltaTime, input, camera);
    npcControllerSystem.update(registry, deltaTime);
    movementSystem.update(registry, deltaTime);
    cameraSystem.update(registry, input, camera);

    animationSystem.update(registry, deltaTime);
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

    //characterWorldMatrix1 = glm_aux::TRS(
    //    player.pos,
    //    0.0f, { 0, 1, 0 },
    //    { 0.03f, 0.03f, 0.03f });

    //characterWorldMatrix2 = glm_aux::TRS(
    //    { -3, 0, 0 },
    //    time * glm::radians(50.0f), { 0, 1, 0 },
    //    { 0.03f, 0.03f, 0.03f });

    //characterWorldMatrix3 = glm_aux::TRS(
    //    { 3, 0, 0 },
    //    time * glm::radians(50.0f), { 0, 1, 0 },
    //    { 0.03f, 0.03f, 0.03f });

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
    renderUI();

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

    //temp<
    //auto view = registry.view<TransformComponent, MeshComponent>();

    //for (auto entity : view) 
    //{
    //    auto& transform = view.get<TransformComponent>(entity);
    //    auto& mesh = view.get<MeshComponent>(entity);
    //    
    //    glm::mat4 worldMatrix{ 1.0f };
    //    worldMatrix = glm::translate(worldMatrix, transform.position);
    //    worldMatrix = glm::rotate(worldMatrix, transform.rotationY, glm::vec3(0, 1, 0));
    //    worldMatrix = glm::scale(worldMatrix, transform.scale);

    //    forwardRenderer->renderMesh(mesh.mesh, worldMatrix);
    //}
    //temp>

    renderSystem.render(registry, forwardRenderer.get());

    // Grass
    /*forwardRenderer->renderMesh(grassMesh, grassWorldMatrix);
    grass_aabb = grassMesh->m_model_aabb.post_transform(grassWorldMatrix);*/

    // Horse
    /*horseMesh->animate(3, time);
    forwardRenderer->renderMesh(horseMesh, horseWorldMatrix);
    horse_aabb = horseMesh->m_model_aabb.post_transform(horseWorldMatrix);*/

    // Fox
    /*foxMesh->animate(3, time);
    forwardRenderer->renderMesh(foxMesh, foxWorldMatrix);
    fox_aabb = foxMesh->m_model_aabb.post_transform(foxWorldMatrix);*/

    // Character, instance 1 (middle, moving) - single clip demo
    /*characterMesh->animate(middleCharacterAnimIndex, time * characterAnimSpeed);
    forwardRenderer->renderMesh(characterMesh, characterWorldMatrix1);
    character_aabb1 = characterMesh->m_model_aabb.post_transform(characterWorldMatrix1);*/

    // Character, instance 2 (left) - two-clip full-body blend
    // Explanation: Both 'idle' and 'walk' clips are applied to the entire skeleton with a blend factor.
    /*characterMesh->animateBlend(1, 2, time, time, leftCharacterAnimBlend);
    forwardRenderer->renderMesh(characterMesh, characterWorldMatrix2);
    character_aabb2 = characterMesh->m_model_aabb.post_transform(characterWorldMatrix2);*/

    // Character, instance 3 (right) - filtered walk + wave
    // Explanation: Nodes in the "mixamorig:Spine" branch (upper body) gets the 'wave' clip, while the rest (lower body) gets the 'walk' clip.
    eeng::AnimationBranchDesc upperBodyFilter;
    upperBodyFilter.root_node_name = "mixamorig:Spine";
    upperBodyFilter.mode = rightCharacterSubtreeUsesWave
        ? eeng::AnimationBranchDesc::Mode::IncludeSubtree
        : eeng::AnimationBranchDesc::Mode::ExcludeSubtree;
    //characterMesh->animateBlend(2 /* walk */, 3 /* wave */, time, time, upperBodyFilter);
    //forwardRenderer->renderMesh(characterMesh, characterWorldMatrix3);
    //character_aabb3 = characterMesh->m_model_aabb.post_transform(characterWorldMatrix3);

    // End rendering pass
    drawcallCount = forwardRenderer->endPass();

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
    {
        shapeRenderer->push_states(ShapeRendering::Color4u{ 0xFFE61A80 });
        shapeRenderer->push_AABB(character_aabb1.min, character_aabb1.max);
        shapeRenderer->push_AABB(character_aabb2.min, character_aabb2.max);
        shapeRenderer->push_AABB(character_aabb3.min, character_aabb3.max);
        shapeRenderer->push_AABB(horse_aabb.min, horse_aabb.max);
        shapeRenderer->push_AABB(grass_aabb.min, grass_aabb.max);
        shapeRenderer->pop_states<ShapeRendering::Color4u>();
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

            glm::mat4 worldMatrix{ 1.0f };

            worldMatrix = glm::translate(worldMatrix, transform.position);

            worldMatrix = glm::rotate(worldMatrix, transform.rotationY, glm_aux::vec3_010);

            worldMatrix = glm::scale(worldMatrix, transform.scale);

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

void Game::renderUI()
{
    // Begin game info ImGui window
    ImGui::Begin("Game Info");

    ImGui::Text("Drawcall count %i", drawcallCount);

    // Color picker for light color
    if (ImGui::ColorEdit3("Light color",
        glm::value_ptr(pointlight.color),
        ImGuiColorEditFlags_NoInputs))
    {
    }

    if (characterMesh)
    {
        ImGui::Separator();
        ImGui::Text("Middle Character (controllable): Single Clip");

        // Combo (drop-down) for animation clip
        int curAnimIndex = middleCharacterAnimIndex;
        std::string label = (curAnimIndex == -1 ? "Bind pose" : characterMesh->getAnimationName(curAnimIndex));
        if (ImGui::BeginCombo("Clip##middle_animclip", label.c_str()))
        {
            // Bind pose item
            const bool isSelected = (curAnimIndex == -1);
            if (ImGui::Selectable("Bind pose", isSelected))
                curAnimIndex = -1;
            if (isSelected)
                ImGui::SetItemDefaultFocus();

            // Clip items
            for (int i = 0; i < characterMesh->getNbrAnimations(); i++)
            {
                const bool isSelected = (curAnimIndex == i);
                const auto label = characterMesh->getAnimationName(i) + "##" + std::to_string(i);
                if (ImGui::Selectable(label.c_str(), isSelected))
                    curAnimIndex = i;
                if (isSelected)
                    ImGui::SetItemDefaultFocus();
            }
            ImGui::EndCombo();
        }
        middleCharacterAnimIndex = curAnimIndex;
        ImGui::SliderFloat("Animation speed##middle_speed", &characterAnimSpeed, 0.1f, 5.0f);
    }

    ImGui::Separator();
    ImGui::Text("Left Character: 2-Clip Blend");
    ImGui::Text("Idle (1) + Walking (2)");
    ImGui::SliderFloat("Blend factor##left_blend", &leftCharacterAnimBlend, 0.0f, 1.0f);

    ImGui::Separator();
    ImGui::Text("Right Character: Filtered Blend");
    ImGui::Text("Walking (2) + Waving (3)");
    ImGui::Text("Branch root: mixamorig:Spine");
    ImGui::Checkbox("Spine subtree uses waving", &rightCharacterSubtreeUsesWave);

    ImGui::End(); // end info window

    ImGui::Begin("ECS stuff");
    
    ImGui::Text("Time: %.2f", time);

    auto playerView = registry.view<PlayerControllerComponent>();

    for (auto entity : playerView)
    {
        auto& playerController = playerView.get<PlayerControllerComponent>(entity);

        ImGui::SliderFloat(
            "Player move speed",
            &playerController.moveSpeed,
            0.01f,
            10.0f
        );

        break;
    }

    auto npcTransform = registry.view<
        NPCControllerComponent,
        TransformComponent>();

    for (auto entity : npcTransform)
    {
        auto& transform = npcTransform.get<TransformComponent>(entity);

        ImGui::DragFloat3(
            "NPC scale",
            &transform.scale.x,
            0.01f,
            0.001f,
            0.1f
        );

        break;
    }

    auto npcView = registry.view<NPCControllerComponent>();

    for (auto entity : npcView)
    {
        auto& npc = npcView.get<NPCControllerComponent>(entity);

        ImGui::SliderFloat(
            "NPC move speed",
            &npc.moveSpeed,
            0.01f,
            10.0f
        );

        break;
    }

    ImGui::End();

    // In-world position label at horse position
    const auto VP_P_V = matrices.VP * matrices.P * matrices.V;
    auto world_pos = glm::vec3(0,0,0);
    glm::ivec2 window_coords;
    if (glm_aux::window_coords_from_world_pos(world_pos, VP_P_V, window_coords))
    {
        // Draw an ImGui label at the projected window coordinates of the horse
        ImGui::SetNextWindowPos(
            ImVec2{ float(window_coords.x), float(matrices.windowSize.y - window_coords.y) },
            ImGuiCond_Always,
            ImVec2{ 0.0f, 0.0f });
        ImGui::PushStyleColor(ImGuiCol_WindowBg, 0x80000000);
        ImGui::PushStyleColor(ImGuiCol_Text, 0xffffffff);

        ImGuiWindowFlags flags =
            ImGuiWindowFlags_NoDecoration |
            ImGuiWindowFlags_NoInputs |
            // ImGuiWindowFlags_NoBackground |
            ImGuiWindowFlags_AlwaysAutoResize;

        if (ImGui::Begin("window_name", nullptr, flags))
        {
            ImGui::Text("In-world GUI element");
            ImGui::Text("Window pos (%i, %i)", window_coords.x, window_coords.y);
            ImGui::Text("World pos (%1.1f, %1.1f, %1.1f)", world_pos.x, world_pos.y, world_pos.z);
            ImGui::End();
        }
        ImGui::PopStyleColor(2);
    }

    ImGui::Begin("Animation ECS");

    auto animationView = registry.view<AnimationComponent>();

    for (auto& entity : animationView)
    {
        auto& animation = animationView.get<AnimationComponent>(entity);

        ImGui::SliderFloat(
            "Blend factor",
            &animation.blendFactor,
            0.0f,
            1.0f
        );

        ImGui::SliderFloat(
            "Reference walk speed",
            &animation.walkSpeed,
            0.1f,
            10.0f
        );

        ImGui::Checkbox(
            "Use Layering",
            &animation.useLayering
        );

        ImGui::Checkbox(
            "Speed-based blending",
            &animation.useSpeedBlending
        );

        ImGui::SliderInt(
            "Base Animation",
            &animation.baseAnimation,
            1,
            4
        );

        ImGui::SliderInt(
            "Secondary Animation",
            &animation.secondaryAnimation,
            1,
            4
        );

        ImGui::Text(
            "Current speed: %.2f",
            animation.speed
        );

        break;
    }

    ImGui::End();

}

void Game::destroy()
{

}

//void Game::updateCamera(
//    InputManagerPtr input)
//{
//    // Fetch mouse and compute movement since last frame
//    auto mouse = input->GetMouseState();
//    glm::ivec2 mouse_xy{ mouse.x, mouse.y };
//    glm::ivec2 mouse_xy_diff{ 0, 0 };
//    if (mouse.leftButton && camera.mouse_xy_prev.x >= 0)
//        mouse_xy_diff = camera.mouse_xy_prev - mouse_xy;
//    camera.mouse_xy_prev = mouse_xy;
//
//    // Update camera rotation from mouse movement
//    camera.yaw += mouse_xy_diff.x * camera.sensitivity;
//    camera.pitch += mouse_xy_diff.y * camera.sensitivity;
//    camera.pitch = glm::clamp(camera.pitch, -glm::radians(89.0f), 0.0f);
//
//    // Update camera position
//    const glm::vec4 rotatedPos = glm_aux::R(camera.yaw, camera.pitch) * glm::vec4(0.0f, 0.0f, camera.distance, 1.0f);
//    camera.pos = camera.lookAt + glm::vec3(rotatedPos);
//}

//void Game::updatePlayer(
//    float deltaTime,
//    InputManagerPtr input)
//{
//    // Fetch keys relevant for player movement
//    using Key = eeng::InputManager::Key;
//    bool W = input->IsKeyPressed(Key::W);
//    bool A = input->IsKeyPressed(Key::A);
//    bool S = input->IsKeyPressed(Key::S);
//    bool D = input->IsKeyPressed(Key::D);
//
//    // Compute vectors in the local space of the player
//    player.fwd = glm::vec3(glm_aux::R(camera.yaw, glm_aux::vec3_010) * glm::vec4(0.0f, 0.0f, -1.0f, 0.0f));
//    player.right = glm::cross(player.fwd, glm_aux::vec3_010);
//
//    // Compute the total movement as a 3D vector
//    auto movement =
//        player.fwd * player.velocity * deltaTime * ((W ? 1.0f : 0.0f) + (S ? -1.0f : 0.0f)) +
//        player.right * player.velocity * deltaTime * ((A ? -1.0f : 0.0f) + (D ? 1.0f : 0.0f));
//
//    // Update player position and forward view ray
//    player.pos += movement;
//    player.viewRay = glm_aux::Ray{ player.pos + glm::vec3(0.0f, 2.0f, 0.0f), player.fwd };
//
//    // Update camera to track the player
//    camera.lookAt += movement;
//    camera.pos += movement;
//
//}
