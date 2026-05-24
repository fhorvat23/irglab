#pragma once

#include "Renderable.h"
#include "Object.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>

class TriangleMesh : public Renderable {
private:
	std::vector<glm::vec3> vertices;
	std::vector<glm::vec3> normals;
	std::vector<glm::vec3> uvCoords;
	std::vector<unsigned int> indices;
	GLuint VBO[3];
	GLuint EBO;
	void _load_buffers(glm::mat4 mat);
public:
	TriangleMesh(std::vector<glm::vec3> verts, std::vector<glm::vec3> norms, std::vector<glm::vec3> uvCord, std::vector<unsigned int> indices);
	void applyTransform(glm::mat4 mat);
	std::pair<glm::vec3, glm::vec3> getBoundingBox();
	void normalize();
	void draw(Object* obj);
	void deleteBuffers();
};
