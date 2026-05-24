#pragma once

#include "Object.h"
#include "Renderable.h"

class TriangleObject : public Object {
public:
	TriangleObject() = default;
	TriangleObject(Shader* shader, std::vector<Renderable*> renderables);
	void render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light);
};