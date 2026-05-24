#include "TriangleObject.h"

TriangleObject::TriangleObject(Shader* shader, std::vector<Renderable*> rends, 
	glm::vec3 pos, glm::vec3 front, glm::vec3 view_up, Material material) : Object(shader, pos, front, view_up, material) {
	renderables = rends;
	setPosition(glm::vec3(0.0f, 0.f, 0.0f));
}

void TriangleObject::render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light, Shader* shader, Shader* shader_curve) {
	setShader(shader);
	glUseProgram(shader->ID);

	glUniformMatrix4fv(glGetUniformLocation(shader->ID, "projMat"), 1, GL_FALSE, &perspectiveMatrix[0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shader->ID, "viewMat"), 1, GL_FALSE, &viewMatrix[0][0]);

	glUniform3f(glGetUniformLocation(shader->ID, "intensity"), light.intensity.r, light.intensity.g, light.intensity.b);
	glUniform3f(glGetUniformLocation(shader->ID, "ambientIntensity"), light.ambientIntensity.r, light.ambientIntensity.g, light.ambientIntensity.b);
	glUniform3f(glGetUniformLocation(shader->ID, "ambientColor"), material.ambientColor.r, material.ambientColor.g, material.ambientColor.b);
	glUniform3f(glGetUniformLocation(shader->ID, "diffuseColor"), material.diffuseColor.r, material.diffuseColor.g, material.diffuseColor.b);
	glUniform3f(glGetUniformLocation(shader->ID, "specularColor"), material.specularColor.r, material.specularColor.g, material.specularColor.b);
	glUniform1f(glGetUniformLocation(shader->ID, "specularExponent"), material.specularExponent);
	glUniform3f(glGetUniformLocation(shader->ID, "lightPos"), light.position.x, light.position.y, light.position.z);

	for (auto renderable : renderables)
		renderable->draw(this);
}