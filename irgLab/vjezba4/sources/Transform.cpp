#include "Transform.h"

Transform::Transform() {}

glm::mat4 Transform::getModelMatrix() {
	glm::mat4 model = glm::translate(glm::mat4(1), -position);
	//return model;
	return glm::mat4(1);
}

glm::mat4 Transform::getViewMatrix() {
	glm::mat4 view = glm::lookAt(position, position + front, up);
	//return view;
	return glm::mat4(1);
}

void Transform::setPosition(glm::vec3 position) {
	this->position = position;
}

void Transform::setScale(glm::vec3 s) {
	scale = s;
}
