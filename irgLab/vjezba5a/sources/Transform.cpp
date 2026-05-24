#include "Transform.h"

Transform::Transform(glm::vec3 position, glm::vec3 front, glm::vec3 view_up, glm::vec3 right) {
	this->position = position;
	this->front = glm::normalize(front);
	if (right == glm::vec3(0.0f)) 
		this->right = glm::normalize(glm::cross(this->front, view_up));
	else 
		this->right = glm::normalize(right);
	this->up = glm::normalize(glm::cross(this->right, this->front));
	scale = glm::vec3(1.0f, 1.0f, 1.0f);
	rotation = glm::mat4(1.0f);
}


glm::mat4 Transform::getModelMatrix() {
	//glm::mat4 model = glm::translate(glm::mat4(1), position);
	//glm::mat4 model = glm::translate(rotation * glm::scale(glm::mat4(1), scale),  position);
	glm::mat4 model = glm::translate(glm::mat4(1), position) * rotation;
	return model;
	//return glm::mat4(1);
}

glm::mat4 Transform::getViewMatrix() {
	glm::mat4 view = glm::lookAt(position, position - front, up);
	//glm::mat4 view = glm::lookAt(position, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	return view;
	//return glm::mat4(1);
}

void Transform::rotate(glm::mat4& rot) {
	//position = glm::vec3(getModelMatrix() * rot * glm::vec4(position, 1.0f));
	rotation = rot;
}

void Transform::setPosition(glm::vec3 position) {
	this->position = position;
}

void Transform::setScale(glm::vec3 s) {
	scale = s;
}
