#pragma once

#include "Components.hpp"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "glmcommon.hpp"

class TransformUtils
{
public:
	glm::mat4 CreateWorldMatrix(TransformComponent& transform);
};