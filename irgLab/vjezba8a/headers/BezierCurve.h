#pragma once

#include "Object.h"
#include "Renderable.h"

class BezierCurve : public Object {
public:
	BezierCurve() = default;
	BezierCurve(Shader* shader, std::vector<Renderable*> renderables, glm::vec3 pos, Material material);
	void render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light, Shader* shader, Shader* shader_curve);
};