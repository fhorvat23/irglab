#pragma once

#include "Transform.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera : public Transform {
private:
	float zoom = 45.0f;
public:
	Camera() = default;
	Camera(glm::vec3 position, glm::vec3 front, glm::vec3 up, glm::vec3 right = glm::vec3(0.0f));
	glm::mat4 getPerspectiveMatrix(glm::vec2 screenSize);
	float getZoom();
	void setZoom(float zoom);
};