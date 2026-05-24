#include "Transform.h"
#include "MyGLM.h"
#include <iostream>

Transform::Transform(glm::vec3 position, glm::vec3 front, glm::vec3 view_up, glm::vec3 right) {
	this->position = position;
	this->front = glm::normalize(front);
	if (right == glm::vec3(0.0f))
		//this->right = glm::normalize(glm::cross(this->front, view_up));
		this->right = glm::normalize(glm::cross(view_up, this->front));
	else 
		this->right = glm::normalize(right);
	//this->up = glm::normalize(glm::cross(this->right, this->front));
	this->up = glm::normalize(glm::cross(this->front, this->right));
	scale = glm::vec3(1.0f, 1.0f, 1.0f);
	rotation = glm::mat4(1.0f);
	pitch = glm::degrees(asin(-this->front.y));
	yaw = glm::degrees(atan2(-this->front.z, -this->front.x));
}


glm::mat4 Transform::getModelMatrix() {
	//glm::mat4 model = glm::translate(glm::mat4(1), position) * rotation * glm::scale(glm::mat4(1), scale);
	glm::mat4 t = glm::translate(glm::mat4(1), position);
	glm::mat4 r(1.0f);
	r[0] = glm::vec4(right, 0.0f);
	r[1] = glm::vec4(up, 0.0f);
	r[2] = glm::vec4(front, 0.0f);
	glm::mat4 model = t * r;
	return model;
}

glm::mat4 Transform::getViewMatrix() {
	//glm::mat4 view = glm::lookAt(position, position - front, up);
	glm::mat4 view = MyGLM::lookAtMatrix(position, position - front, up);
	//glm::mat4 view = MyGLM::lookAtMatrix(position, glm::vec3(0.0f, 0.0f, 0.0f), up);
	//glm::mat4 view = glm::lookAt(position, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
	return view;
}

void Transform::rotateFPS(float offset, float yOffset, bool constrainPitch) {
	//std::cout << yOffset << std::endl;
	//if (yOffset < 0) yOffset = fmax(-0.03, yOffset);
	//if (yOffset >= 0) yOffset = fmin(0.03, yOffset);

	/*glm::mat4 pitch_rot = glm::rotate(glm::mat4(1), yOffset, right);
	glm::vec3 new_front = glm::vec3(pitch_rot * glm::vec4(front, 1.0f));
	float curr_angle = glm::degrees(glm::acos(glm::dot(glm::normalize(front), glm::vec3(0, 1, 0))));
	float pitch_angle = glm::degrees(glm::acos(glm::dot(glm::normalize(new_front), glm::vec3(0, 1, 0))));
	//std::cout << curr_angle << std::endl;
	//std::cout << pitch_angle << std::endl << std::endl;

	if (pitch_angle > curr_angle && yOffset < 0)
		yOffset = 0;
	if (pitch_angle < curr_angle && yOffset >= 0)
		yOffset = 0;

	if (pitch_angle > 179.0f || pitch_angle < 1.0f)
		yOffset = 0;

	pitch_rot = glm::rotate(glm::mat4(1), yOffset, right);

	glm::mat4 yaw_rot = glm::rotate(glm::mat4(1), -offset, glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 rot = pitch_rot * yaw_rot;
	//glm::mat4 rot = yaw_rot * pitch_rot;
	
	rotation *= rot;
	right = glm::vec3(rot * glm::vec4(right, 1.0f));
	up = glm::vec3(rot * glm::vec4(up, 1.0f));
	front = glm::vec3(rot * glm::vec4(front, 1.0f));*/

	yaw += offset;
	pitch += yOffset;

	if (constrainPitch) pitch = glm::clamp(pitch, -89.0f, 89.0f);

	/*glm::vec3 f;
	f.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	f.y = sin(glm::radians(pitch));
	f.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));

	front = -glm::normalize(f);
	right = glm::normalize(glm::cross(glm::vec3(0, 1, 0), front));
	up = glm::normalize(glm::cross(front, right));*/

	/*glm::vec3 r = glm::normalize(right);
	glm::vec3 u = glm::normalize(up);
	glm::vec3 f = glm::normalize(front);*/

	glm::mat4 pitchM(1.0);
	if (pitch < 89.0f && pitch > -89.0f || !constrainPitch)
		pitchM = glm::rotate(glm::mat4(1.0f), glm::radians(yOffset), right);
	glm::mat4 yawM = glm::rotate(glm::mat4(1.0f), glm::radians(-offset), glm::vec3(0.0f, 1.0f, 0.0f));
	glm::mat4 R = yawM * pitchM;
	rotate(R);
	/*r = glm::normalize(glm::vec3(R * glm::vec4(r, 0.0f)));
	u = glm::normalize(glm::vec3(R * glm::vec4(u, 0.0f)));
	f = glm::normalize(glm::vec3(R * glm::vec4(f, 0.0f)));*/
	// optional: tiny Gram-Schmidt step if you ever see drift
	//f = glm::normalize(f);
	//r = glm::normalize(glm::cross(u, f));
	//u = glm::normalize(glm::cross(f, r));
	/*right = r;
	up = u;
	front = f;*/

	//glm::mat4 pitch_rot(1.0f);
	//if (pitch != 89.0f && pitch != -89.0f)
	//	pitch_rot = glm::rotate(glm::mat4(1), glm::radians(yOffset), right);
	//glm::mat4 yaw_rot = glm::rotate(glm::mat4(1), glm::radians(-offset), glm::vec3(0.0f, 1.0f, 0.0f));
	////glm::mat4 rot = pitch_rot * yaw_rot;
	//glm::mat4 rot = yaw_rot * pitch_rot;
	//glm::mat4 rot = pitch_rot * yaw_rot;
	//rotate(rot);
	//rotate(glm::rotate(glm::mat4(1), glm::radians(yOffset), right));
	//glm::mat4 r = glm::rotate(glm::mat4(1), glm::radians(yaw), glm::vec3(0, 1, 0));
	//rotation = r;
	//rotation *= glm::rotate(r, glm::radians(pitch), glm::vec3(1, 0, 0));
	////rotate(glm::rotate(r, glm::radians(yOffset), glm::vec3(1, 0, 0)));

}

void Transform::rotate(glm::mat4& rot) {
	//rotation *= rot;
	right = glm::normalize(glm::vec3(rot * glm::vec4(right, 1.0f)));
	up = glm::normalize(glm::vec3(rot * glm::vec4(up, 1.0f)));
	front = glm::normalize(glm::vec3(rot * glm::vec4(front, 1.0f)));
}

void Transform::globalMove(glm::vec3 delta) {
	position += delta;
}

void Transform::localMove(glm::vec3 delta) {
	glm::vec3 move = delta.x * right + delta.y * up + delta.z * front;
	globalMove(move);
}

void Transform::setOrientation(glm::vec3 orient, glm::vec3 view_up) {
	if (view_up == glm::vec3(0.0f))
		view_up = up;
	if (orient != front)
		front = glm::normalize(position - orient);
	right = glm::normalize(glm::cross(view_up, front));
	up = glm::normalize(glm::cross(front, right));
	pitch = glm::degrees(asin(-front.y));
	yaw = glm::degrees(atan2(-front.z, -front.x));
}

void Transform::setPosition(glm::vec3 position) {
	this->position = position;
}

void Transform::setScale(glm::vec3 s) {
	scale = s;
}

//void Transform::registerAnimation(Curve krivlja) {
//
//}
