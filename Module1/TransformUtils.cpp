#include "Systems.hpp"
#include "Components.hpp"
#include "TransformUtils.hpp"

glm::mat4 TransformUtils::CreateWorldMatrix(TransformComponent& transform)
{
    glm::mat4 worldMatrix{ 1.0f };

    worldMatrix = glm::translate(worldMatrix, transform.position);

    worldMatrix = glm::rotate(worldMatrix, transform.rotationY, glm_aux::vec3_010);

    worldMatrix = glm::scale(worldMatrix, transform.scale);

    return worldMatrix;
}