#include "Curve.h"

void Curve::_load_buffers() {
	glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

		glEnableVertexAttribArray(0);
	glBindVertexArray(0);
}

Curve::Curve(std::vector<glm::vec3>& vertices, glm::vec3 color) : vertices(vertices), color(color) {
	glGenBuffers(1, &VBO);
	_load_buffers();
}

void Curve::draw(Object* obj) {
	glm::mat4 model(1.0);
	glUniformMatrix4fv(glGetUniformLocation(obj->getShaderID(), "modelMat"), 1, GL_FALSE, &model[0][0]);
	glUniform3f(glGetUniformLocation(obj->getShaderID(), "u_color"), color.x, color.y, color.z);

	glBindVertexArray(VAO);
	glDrawArrays(GL_LINE_STRIP, 0, vertices.size());
	glBindVertexArray(0);
}

glm::vec3 Curve::getPos() {
	return vertices[0];
}

std::vector<glm::vec3> Curve::getVertices() {
	return vertices;
}

void Curve::deleteBuffers() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(1, &VBO);
}