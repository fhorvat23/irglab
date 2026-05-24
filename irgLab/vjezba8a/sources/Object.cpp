#include "Object.h"
#include "Shader.h"

Object::Object(Shader* shader, glm::vec3 pos, glm::vec3 front, glm::vec3 view_up, Material material) 
	: Transform(pos, front, view_up), shader(shader), material(material) {}

int Object::getShaderID() {
	return shader->ID;
}

void Object::drawLocalAxis(Shader* shader, glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix) {
	float x_axis[] = {
		-0.5f, 0.0f, 0.0f,
		0.5f, 0.0f, 0.0f,
	};
	float y_axis[] = {
		0.0f, -0.5f, 0.0f,
		0.0f, 0.5f, 0.0f,
	};
	float z_axis[] = {
		0.0f, 0.0f, -0.5f,
		0.0f, 0.0f, 0.5f
	};
	/*float x_axis[] = {
		position.x, position.y, position.z,
		right.x, right.y, right.z
	};
	float y_axis[] = {
		position.x, position.y, position.z,
		up.x, up.y, up.z
	};
	float z_axis[] = {
		position.x, position.y, position.z,
		front.x, front.y, front.z
	};*/

	GLuint VAO;
	GLuint VBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	float* axis[3] = { x_axis, y_axis, z_axis };

	glUseProgram(shader->ID);

	for (int i = 0; i < 3; i += 1) {
		glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, 6 * sizeof(float), axis[i], GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);
		glBindVertexArray(0);

		glBindVertexArray(VAO);

		glm::mat4 modelMat = getModelMatrix();
		glUniformMatrix4fv(glGetUniformLocation(shader->ID, "modelMat"), 1, GL_FALSE, &modelMat[0][0]);
		glUniformMatrix4fv(glGetUniformLocation(shader->ID, "projMat"), 1, GL_FALSE, &perspectiveMatrix[0][0]);
		glUniformMatrix4fv(glGetUniformLocation(shader->ID, "viewMat"), 1, GL_FALSE, &viewMatrix[0][0]);

		if (i == 0) glUniform3f(glGetUniformLocation(shader->ID, "u_color"), 1.0f, 0.0f, 0.0f);
		if (i == 1) glUniform3f(glGetUniformLocation(shader->ID, "u_color"), 0.0f, 1.0f, 0.0f);
		if (i == 2) glUniform3f(glGetUniformLocation(shader->ID, "u_color"), 0.0f, 0.0f, 1.0f);

		glDrawArrays(GL_LINES, 0, 2);
		glBindVertexArray(0);
	}

	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);
	
	glUseProgram(this->shader->ID);
}

void Object::deleteBuffers() {
	for (auto rend : renderables)
		rend->deleteBuffers();
}

void Object::setShader(Shader* new_shader) {
	shader = new_shader;
}