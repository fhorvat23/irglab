#include "Renderer.h"
#include "MyGLM.h"

Renderer::Renderer(std::vector<Object*> objs, int width, int height) : objects(objs), width(width), height(height) {
	//glm::vec3 pos = glm::vec3(0.0f, 0.0f, -4.0f);
	glm::vec3 pos = glm::vec3(3.0f, 4.0f, 1.0f);
	glm::vec3 front = glm::normalize(pos - glm::vec3(0.0f, 0.0f, 0.0f));
	glm::vec3 up = glm::vec3(0.0, 1.0, 0.0);

	camera = Camera(pos, front, up);
}

//Renderer::Renderer(std::vector<std::vector<Renderable*>> rends) {
//	for (auto rend : rends) {
//
//	}
//}

void Renderer::render() {
	glm::mat4 perspectiveMatrix = camera.getPerspectiveMatrix(glm::vec2(width, height));
	glm::mat4 viewMatrix = camera.getViewMatrix();
	//glm::mat4 view_my = MyGLM::lookAtMatrix(glm::vec3(3.0f, 4.0f, 1.0f),
	//	glm::normalize(glm::vec3(3.0f, 4.0f, 1.0f) - glm::vec3(0.0f, 0.0f, 0.0f)),
	//	glm::vec3(0.0, 1.0, 0.0));
	//int a = 3;
	for (auto obj : objects) {
		obj->render(perspectiveMatrix, viewMatrix, light);
		obj->drawLocalAxis();
	}
}

void Renderer::registerRenderable(Object* obj) {
	objects.push_back(obj);
}

void Renderer::update(float deltaTime) {
	this->deltaTime = deltaTime;
}

void Renderer::changeZoom(float delta) {
	camera.setZoom(camera.getZoom() + delta);
}

void Renderer::drawWorldAxis(Shader* shader) {
	float x_axis[] = {
		0.0f, 0.0f, 0.0f,
		1.0f, 0.0f, 0.0f,
	};
	float y_axis[] = {
		0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f,
	};
	float z_axis[] = {
		0.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f
	};
	GLuint VAO;
	GLuint VBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	float* axis[3] = {x_axis, y_axis, z_axis};

	glUseProgram(shader->ID);

	for (int i = 0; i < 3; i += 1) {
		glBindVertexArray(VAO);
			glBindBuffer(GL_ARRAY_BUFFER, VBO); 
			glBufferData(GL_ARRAY_BUFFER, 6 * sizeof(float), axis[i], GL_STATIC_DRAW);

			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
			glEnableVertexAttribArray(0);
		glBindVertexArray(0);

		glBindVertexArray(VAO);

		glm::mat4 mat(1);
		glUniformMatrix4fv(glGetUniformLocation(shader->ID, "modelMat"), 1, GL_FALSE, &mat[0][0]);
		if (i == 0) glUniform3f(glGetUniformLocation(shader->ID, "u_color"), 1.0f, 0.0f, 0.0f);
		if (i == 1) glUniform3f(glGetUniformLocation(shader->ID, "u_color"), 0.0f, 1.0f, 0.0f);
		if (i == 2) glUniform3f(glGetUniformLocation(shader->ID, "u_color"), 0.0f, 0.0f, 1.0f);

		glDrawArrays(GL_LINES, 0, 2);
		glBindVertexArray(0);
	}

	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);
}

void Renderer::deleteBuffers() {
	for (auto obj : objects)
		obj->deleteBuffers();
}