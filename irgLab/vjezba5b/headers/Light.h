#pragma once

#include "Transform.h"

#include <glm/glm.hpp>

class Light : public Transform {
private:
	glm::vec3 intensity;
	glm::vec3 ambientIntensity;
};