#include "Systems.hpp"
#include "Components.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "ForwardRenderer.hpp"
#include "InputManager.hpp"
#include "glmcommon.hpp"
#include "RenderableMesh.hpp"
#include "TransformUtils.hpp"
#include "SceneInit.hpp"


void SceneInit::Initialize(entt::registry& registry)
{

    auto amy = registry.create();
    auto amy2 = registry.create();
    auto moveableAmy = registry.create();
    auto fox = registry.create();
    auto grass = registry.create();
    auto horse = registry.create();
    auto horse2 = registry.create();
    auto foodTrigger = registry.create();
    auto horseTrigger = registry.create();

       
    // Horse
    auto horseMesh = std::make_shared<eeng::RenderableMesh>();
    horseMesh->load("assets/Animals/Horse.fbx", false);

    // Grass
    auto grassMesh = std::make_shared<eeng::RenderableMesh>();
    grassMesh->load("assets/grass/grass_trees_merged.fbx", false);

    //fox
    auto foxMesh = std::make_shared<eeng::RenderableMesh>();
    foxMesh->load("assets/Animals/Fox.fbx", false);

    //food trigger
    auto foodTriggerMesh = std::make_shared<eeng::RenderableMesh>();
    foodTriggerMesh->load("assets/Animals/Fox.fbx", false);
    
    // Character
    std::shared_ptr<eeng::RenderableMesh> characterMesh;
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

    //Horse 1 & 2
    auto& horseTransform = registry.emplace<TransformComponent>(horse);
    horseTransform.position = glm::vec3(10, 0, 0);
    horseTransform.scale = glm::vec3(0.01f, 0.01f, 0.01f);
    horseTransform.rotationY = 0.0f;

    auto& horseSphereCol = registry.emplace<SphereColliderComponent>(horse);
    horseSphereCol.radius = 3.5f;
    horseSphereCol.centerOffset = glm::vec3(0, 2.5f, 0);
    horseSphereCol.isTrigger = false;

    auto& horseAABBCol = registry.emplace<AABBColliderComponent>(horse);
    horseAABBCol.min = glm::vec3(-1.0f, 0.0f, -2.5f);
    horseAABBCol.max = glm::vec3(1.0f, 5.0f, 3.5f);
    horseAABBCol.isTrigger = false;

    auto& horseAnim = registry.emplace<AnimationComponent>(horse);
    horseAnim.baseAnimation = 11;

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

    //horse trigger
    auto& horseTriggerSphereCol = registry.emplace<SphereColliderComponent>(horseTrigger);
    horseTriggerSphereCol.radius = 5.0;
    horseTriggerSphereCol.centerOffset = glm::vec3(0, 1.0f, 0);
    horseTriggerSphereCol.isTrigger = true;

    auto& horseTriggerAABBCol = registry.emplace<AABBColliderComponent>(horseTrigger);
    horseTriggerAABBCol.min = glm::vec3(-4.0f, 0.0f, -4.0f);
    horseTriggerAABBCol.max = glm::vec3(4.0f, 4.0f, 4.0f);
    horseTriggerAABBCol.isTrigger = true;

    auto& horseTriggerTransform = registry.emplace<TransformComponent>(horseTrigger);
    horseTriggerTransform.position = glm::vec3(10.0f, 0.0f, 0.0f);
    horseTriggerTransform.scale = glm::vec3(0.01f, 0.01f, 0.01f);
    horseTriggerTransform.rotationY = 0.0f;

    auto& horseTriggerType = registry.emplace<QuestTriggerComponent>(horseTrigger);
    horseTriggerType.type = QuestTriggerComponent::TriggerType::HorseInteraction;
    horseTriggerType.targetEntity = horse;


    // Playable Amy
    auto playerMesh = std::make_shared<eeng::RenderableMesh>();

    playerMesh->load("assets/Amy/Ch46_nonPBR.fbx", false);

    playerMesh->load("assets/Amy/idle.fbx", true);
    playerMesh->load("assets/Amy/walking.fbx", true);
    playerMesh->load("assets/Amy/waving.fbx", true);
    playerMesh->load("assets/Amy/running.fbx", true);

    playerMesh->removeTranslationKeys("mixamorig:Hips");

    auto& amy3Transform = registry.emplace<TransformComponent>(moveableAmy);
    amy3Transform.position = glm::vec3(0.0f, 0.0f, 0.0f);
    amy3Transform.scale = glm::vec3(0.03f, 0.03f, 0.03f);
    amy3Transform.rotationY = 0.0f;
    
    auto& amy3SphereCol = registry.emplace<SphereColliderComponent>(moveableAmy);
    amy3SphereCol.radius = 1.0f;
    amy3SphereCol.centerOffset = glm::vec3(0, 2.3f, 0);
    amy3SphereCol.isTrigger = false;
    
    auto& amy3AABBCol = registry.emplace<AABBColliderComponent>(moveableAmy);
    amy3AABBCol.min = glm::vec3(-0.5f, 0.0f, -0.5f);
    amy3AABBCol.max = glm::vec3(0.5f, 4.5f, 0.5f);
    amy3AABBCol.isTrigger = false;

    registry.emplace<MeshComponent>(
        moveableAmy,
        playerMesh
    );

    registry.emplace<LinearVelocityComponent>(moveableAmy);
    registry.emplace<PlayerControllerComponent>(moveableAmy);
    registry.emplace<CameraComponent>(moveableAmy);

    registry.emplace<AnimationComponent>(moveableAmy);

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

    auto& foxSphereCol = registry.emplace<SphereColliderComponent>(fox);
    foxSphereCol.radius = 2.2f;
    foxSphereCol.centerOffset = glm::vec3(0, 1.2f, 0);
    foxSphereCol.isTrigger = false;

    auto& foxAABBCol = registry.emplace<AABBColliderComponent>(fox);
    foxAABBCol.min = glm::vec3(-1.0f, 0.0f, -2.5f);
    foxAABBCol.max = glm::vec3(0.5f, 2.0f, 2.0f);
    foxAABBCol.isTrigger = false;

    registry.emplace<LinearVelocityComponent>(fox);

    registry.emplace<MeshComponent>(
        fox,
        foxMesh
    );

    //food trigger
    auto& foodTriggerSphereCol = registry.emplace<SphereColliderComponent>(foodTrigger);
    foodTriggerSphereCol.radius = 3.0;
    foodTriggerSphereCol.centerOffset = glm::vec3(0, 1.0f, 0);
    foodTriggerSphereCol.isTrigger = true;

    auto& foodTriggerAABBCol = registry.emplace<AABBColliderComponent>(foodTrigger);
    foodTriggerAABBCol.min = glm::vec3(-2.0f, 0.0f, -2.0f);
    foodTriggerAABBCol.max = glm::vec3(2.0f, 2.0f, 2.0f);
    foodTriggerAABBCol.isTrigger = true;

    auto& foodTriggerTransform = registry.emplace<TransformComponent>(foodTrigger);
    foodTriggerTransform.position = glm::vec3(30, 0, 30);
    foodTriggerTransform.scale = glm::vec3(0.01f, 0.01f, 0.01f);
    foodTriggerTransform.rotationY = 0.0f;

    auto& foodTriggerType = registry.emplace<QuestTriggerComponent>(foodTrigger);
    foodTriggerType.type = QuestTriggerComponent::TriggerType::Food;

    registry.emplace<MeshComponent>(
            foodTrigger,
            foodTriggerMesh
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

    characterMesh->animate(-1, 0.0f);
}