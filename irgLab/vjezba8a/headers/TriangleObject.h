#pragma once

#include "Object.h"
#include "Renderable.h"

class TriangleObject : public Object {
public:
	TriangleObject() = default;
	TriangleObject(Shader* shader, std::vector<Renderable*> renderables, glm::vec3 pos, glm::vec3 front, glm::vec3 view_up, Material material);
	void render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light, Shader* shader, Shader* shader_curve);
};