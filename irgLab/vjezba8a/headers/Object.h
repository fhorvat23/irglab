#pragma once

#include "Transform.h"
#include "Shader.h"
#include "Light.h"
#include "Renderable.h"
#include "Material.h"

#include <glm/glm.hpp>

class Object : public Transform {
protected:
	Shader* shader;
	std::vector<Renderable*> renderables;
	Material material;
public:
	Object(Shader* shader, glm::vec3 pos, glm::vec3 front, glm::vec3 view_up, Material material);
	virtual void render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light, Shader* shader, Shader* shader_curve) = 0;
	int getShaderID();
	void drawLocalAxis(Shader* shader, glm::mat4 perspecitveMatrix, glm::mat4 viewMatrix);
	void deleteBuffers();
	void setShader(Shader* new_shader);
};