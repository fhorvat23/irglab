#pragma once

#include "Transform.h"

#include <glm/glm.hpp>

class Light : public Transform {
private:
public:
	glm::vec3 intensity;
	glm::vec3 ambientIntensity;
	Light() = default;
	Light(glm::vec3 intense, glm::vec3 aI, glm::vec3 pos);
};