#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Material {
private:
public:
	glm::vec3 ambientColor;
	glm::vec3 diffuseColor;
	glm::vec3 specularColor;
	float specularExponent;
	Material(glm::vec3 aC, glm::vec3 dC, glm::vec3 sC, float sE);
};