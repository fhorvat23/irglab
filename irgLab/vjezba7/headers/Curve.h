#pragma once

#include "Renderable.h"
#include "Object.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Curve : public Renderable {
private:
	std::vector<glm::vec3> vertices;
	glm::vec3 color;
	GLuint VBO;
	void _load_buffers();
public:
	Curve(std::vector<glm::vec3>& vertices, glm::vec3 color);
	void draw(Object* obj);
	glm::vec3 getPos();
	std::vector<glm::vec3> getVertices();
	void deleteBuffers();
};