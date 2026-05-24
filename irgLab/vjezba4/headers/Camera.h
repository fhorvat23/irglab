#pragma once

#include "Transform.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera : public Transform {
private:
	float zoom = glm::radians(45.0f);
public:
	glm::mat4 getPerspectiveMatrix(glm::vec2 screenSize);
	void setZoom(float zoom);
};