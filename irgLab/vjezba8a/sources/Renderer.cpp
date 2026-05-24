#include "Renderer.h"
#include "MyGLM.h"

Renderer::Renderer(std::vector<Object*> objs, int width, int height, Light light) : objects(objs), width(width), height(height), light(light) {
	//glm::vec3 pos = glm::vec3(0.0f, 0.0f, -4.0f);
	glm::vec3 pos = glm::vec3(3.0f, 4.0f, 2.0f);
	glm::vec3 front = glm::normalize(pos - glm::vec3(0.0f, 0.0f, 0.0f));
	glm::vec3 up = glm::vec3(0.0, 1.0, 0.0);

	camera = Camera(pos, front, up);
}

//Renderer::Renderer(std::vector<std::vector<Renderable*>> rends) {
//	for (auto rend : rends) {
//
//	}
//}

void Renderer::render(Shader* shader, Shader* shader_curve) {
	glm::mat4 perspectiveMatrix = camera.getPerspectiveMatrix(glm::vec2(width, height));
	glm::mat4 viewMatrix = camera.getViewMatrix();
	//glm::mat4 view_my = MyGLM::lookAtMatrix(glm::vec3(3.0f, 4.0f, 1.0f),
	//	glm::normalize(glm::vec3(3.0f, 4.0f, 1.0f) - glm::vec3(0.0f, 0.0f, 0.0f)),
	//	glm::vec3(0.0, 1.0, 0.0));
	//int a = 3;
	glUseProgram(shader->ID);
	glUniform3f(glGetUniformLocation(shader->ID, "eye"), camera.position[0], camera.position[1], camera.position[2]);
	for (auto obj : objects) {
		//obj->setShader(shader);
		obj->render(perspectiveMatrix, viewMatrix, light, shader, shader_curve);
		obj->drawLocalAxis(shader_curve, perspectiveMatrix, viewMatrix);
	}
}

void Renderer::registerRenderable(Object* obj) {
	objects.push_back(obj);
}

void Renderer::unregisterRenderable(Object* obj) {
	objects.erase(std::remove(objects.begin(), objects.end(), obj), objects.end());
}

void Renderer::moveObject(Object* obj, glm::vec3 delta) {
	auto it = std::find(objects.begin(), objects.end(), obj);
	(*it)->localMove(delta);
}

void Renderer::update(float deltaTime) {
	this->deltaTime = deltaTime;
}

void Renderer::changeZoom(float delta) {
	camera.setZoom(camera.getZoom() + delta);
}

// TODO: OPTIMIZIRAJ OVAJ DRAW CALL, NA INIT OBJEKTA INIT VAO I VBO DA SE NE INITA SVAKI FRAME
void Renderer::drawWorldAxis(Shader* shader_ax, Shader* main_shader) {
	float x_axis[] = {
		-1.0f, 0.0f, 0.0f,
		1.0f, 0.0f, 0.0f,
	};
	float y_axis[] = {
		0.0f, -1.0f, 0.0f,
		0.0f, 1.0f, 0.0f,
	};
	float z_axis[] = {
		0.0f, 0.0f, -1.0f,
		0.0f, 0.0f, 1.0f
	};
	GLuint VAO;
	GLuint VBO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	float* axis[3] = {x_axis, y_axis, z_axis};

	glUseProgram(shader_ax->ID);

	for (int i = 0; i < 3; i += 1) {
		glBindVertexArray(VAO);
			glBindBuffer(GL_ARRAY_BUFFER, VBO); 
			glBufferData(GL_ARRAY_BUFFER, 6 * sizeof(float), axis[i], GL_STATIC_DRAW);

			glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
			glEnableVertexAttribArray(0);
		glBindVertexArray(0);

		glBindVertexArray(VAO);

		glm::mat4 mat(1);
		glm::mat4 perspectiveMatrix = camera.getPerspectiveMatrix(glm::vec2(width, height));
		glm::mat4 viewMatrix = camera.getViewMatrix();
		glUniformMatrix4fv(glGetUniformLocation(shader_ax->ID, "modelMat"), 1, GL_FALSE, &mat[0][0]);
		glUniformMatrix4fv(glGetUniformLocation(shader_ax->ID, "projMat"), 1, GL_FALSE, &perspectiveMatrix[0][0]);
		glUniformMatrix4fv(glGetUniformLocation(shader_ax->ID, "viewMat"), 1, GL_FALSE, &viewMatrix[0][0]);

		if (i == 0) glUniform3f(glGetUniformLocation(shader_ax->ID, "u_color"), 1.0f, 0.0f, 0.0f);
		if (i == 1) glUniform3f(glGetUniformLocation(shader_ax->ID, "u_color"), 0.0f, 1.0f, 0.0f);
		if (i == 2) glUniform3f(glGetUniformLocation(shader_ax->ID, "u_color"), 0.0f, 0.0f, 1.0f);

		glDrawArrays(GL_LINES, 0, 2);
		glBindVertexArray(0);
	}

	glDeleteBuffers(1, &VBO);
	glDeleteVertexArrays(1, &VAO);

	glUseProgram(main_shader->ID);
}

void Renderer::deleteBuffers() {
	for (auto obj : objects)
		obj->deleteBuffers();
}