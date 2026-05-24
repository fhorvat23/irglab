#include "TriangleObject.h"

TriangleObject::TriangleObject(Shader* shader, std::vector<Renderable*> rends) : Object(shader) {
	renderables = rends;
}

void TriangleObject::render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light) {
	glUseProgram(shader->ID);

	glUniformMatrix4fv(glGetUniformLocation(shader->ID, "projMat"), 1, GL_FALSE, &perspectiveMatrix[0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shader->ID, "viewMat"), 1, GL_FALSE, &viewMatrix[0][0]);

	for (auto renderable : renderables)
		renderable->draw();
}