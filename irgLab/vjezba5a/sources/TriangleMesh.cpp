#include "TriangleMesh.h"

#include <limits>

constexpr float INF = std::numeric_limits<float>::infinity();
constexpr float NEG_INF = -std::numeric_limits<float>::infinity();

void TriangleMesh::_load_buffers(glm::mat4 mat) {
	glBindVertexArray(VAO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

		glEnableVertexAttribArray(0);
		
		// glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
		// glBufferData(GL_ARRAY_BUFFER, data_model.boje_vrhova.size() * sizeof(float), data_model.boje_vrhova.data(), GL_STATIC_DRAW);
		// glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

		/*glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
		glBufferData(GL_ARRAY_BUFFER, sizeof(mat), &mat[0][0], GL_STATIC_DRAW);
		for (int i = 0; i < 4; i++) {
			glEnableVertexAttribArray(2 + i);
			glVertexAttribPointer(2 + i, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(glm::vec4), (void*)(i * sizeof(glm::vec4)));
			glVertexAttribDivisor(2 + i, 1);
		}*/

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
	glBindVertexArray(0);
}

TriangleMesh::TriangleMesh(std::vector<glm::vec3> verts, std::vector<glm::vec3> norms, std::vector<glm::vec3> uvCord, std::vector<unsigned int> indices)
	: vertices(verts), normals(norms), uvCoords(uvCord), indices(indices) {
	glGenBuffers(3, VBO);
	glGenBuffers(1, &EBO);

	_load_buffers(glm::mat4(1));
}

std::pair<glm::vec3, glm::vec3> TriangleMesh::getBoundingBox() {
	glm::vec3 min = { INF, INF, INF };
	glm::vec3 max = { NEG_INF, NEG_INF, NEG_INF };
	
	for (glm::vec3& const vertex : vertices) {

		if (vertex.x < min.x)
			min.x = vertex.x;
		if (vertex.x > max.x)
			max.x = vertex.x;
		
		if (vertex.y < min.y)
			min.y = vertex.y;
		if (vertex.y > max.y)
			max.y = vertex.y;
		
		if (vertex.z < min.z)
			min.z = vertex.z;
		if (vertex.z > max.z)
			max.z = vertex.z;
	}
	return std::make_pair(min, max);
}

void TriangleMesh::applyTransform(glm::mat4 mat) {
	for (int i = 0; i < vertices.size(); i++) {
		vertices[i] = glm::vec3(mat * glm::vec4(vertices[i], 1.0));
	}
	_load_buffers(mat); 
}

void TriangleMesh::normalize() {
	auto min_max = getBoundingBox();
	float temp = std::fmax(min_max.second.x - min_max.first.x, min_max.second.y - min_max.first.y);
	float M = std::fmax(temp, min_max.second.z - min_max.first.z);

	float x_ = (min_max.first.x + min_max.second.x) / 2;
	float y_ = (min_max.first.y + min_max.second.y) / 2;
	float z_ = (min_max.first.z + min_max.second.z) / 2;

	glm::vec3 shift{ -x_, -y_, -z_ };

	glm::mat4 mat = glm::scale(glm::mat4(1), glm::vec3(2 / M, 2 / M, 2 / M));
	mat = glm::translate(mat, shift);

	applyTransform(mat);
	//applyTransform(glm::mat4(1.0));
}

void TriangleMesh::draw(Object* obj) {
	glm::mat4 model = obj->getModelMatrix();
	glUniformMatrix4fv(glGetUniformLocation(obj->getShaderID(), "modelMat"), 1, GL_FALSE, &model[0][0]);
	glUniform3f(glGetUniformLocation(obj->getShaderID(), "u_color"), 0.0, 0.0, 0.0);

	glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

	glBindVertexArray(VAO);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
	glBindVertexArray(0);

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void TriangleMesh::deleteBuffers() {
	glDeleteVertexArrays(1, &VAO);
	glDeleteBuffers(3, VBO);
	glDeleteBuffers(1, &EBO);
}