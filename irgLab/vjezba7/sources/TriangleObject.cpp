#include "TriangleObject.h"

TriangleObject::TriangleObject(Shader* shader, std::vector<Renderable*> rends, 
	glm::vec3 pos, glm::vec3 front, glm::vec3 view_up) : Object(shader, pos, front, view_up) {
	renderables = rends;
	setPosition(glm::vec3(0.0f, 0.f, 0.0f));
}

void TriangleObject::render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light, Shader* shader, Shader* shader_curve) {
	setShader(shader);
	glUseProgram(shader->ID);

	glUniformMatrix4fv(glGetUniformLocation(shader->ID, "projMat"), 1, GL_FALSE, &perspectiveMatrix[0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shader->ID, "viewMat"), 1, GL_FALSE, &viewMatrix[0][0]);

	for (auto renderable : renderables)
		renderable->draw(this);
}