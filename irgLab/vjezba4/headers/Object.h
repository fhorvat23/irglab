#pragma once

#include "Transform.h"
#include "Shader.h"
#include "Light.h"
#include "Renderable.h"

#include <glm/glm.hpp>

class Object : public Transform {
protected:
	Shader* shader;
	std::vector<Renderable*> renderables;
public:
	Object(Shader* shader);
	virtual void render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light) = 0;
	int getShaderID();
};