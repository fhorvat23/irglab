#include "MyGLM.h"

glm::mat4 MyGLM::translate3D(glm::vec3 translateVector) {
	glm::mat4 mat(1.0f);
	for (int i = 0; i < 3; i++) {
		mat[3][i] = translateVector[i];
	}
	return mat;
}

glm::mat4 MyGLM::scale3D(glm::vec3 scaleVector) {
	glm::mat4 mat(1.0f);
	for (int i = 0; i < 3; i++) {
		mat[i][i] = scaleVector[i];
	}
	return mat;
}

glm::mat4 MyGLM::rotate3D(glm::vec3 axis, float angle) {
	glm::mat4 mat(1.0f);
	if (axis.x == 1) {
		mat = {
			1, 0, 0, 0,
			0, cos(glm::radians(angle)), sin(glm::radians(angle)), 0,
			0, -sin(glm::radians(angle)), cos(glm::radians(angle)), 0,
			0, 0, 0, 1
		};
	}
	else if (axis.y == 1) {
		mat = {
			cos(glm::radians(angle)), 0, -sin(glm::radians(angle)), 0,
			0, 1, 0, 0,
			sin(glm::radians(angle)), 0, cos(glm::radians(angle)), 0,
			0, 0, 0, 1
		};
	}
	else if (axis.z == 1) {
		mat = {
			cos(glm::radians(angle)), sin(glm::radians(angle)), 0, 0,
			-sin(glm::radians(angle)), cos(glm::radians(angle)), 0, 0,
			0, 0, 1, 0,
			0, 0, 0, 1
		};
	}
	return mat;
}

glm::mat4 MyGLM::lookAtMatrix(glm::vec3 eye, glm::vec3 center, glm::vec3 viewUp) {
	glm::mat4 mat(1.0f);
	glm::mat4 th1 = translate3D(-eye);

	glm::vec3 N = glm::normalize(eye - center);
	glm::vec3 U = glm::normalize(glm::cross(viewUp, N));
	glm::vec3 V = glm::normalize(glm::cross(N, U));

	glm::mat4 th2 = {
		U.x, V.x, N.x, 0,
		U.y, V.y, N.y, 0,
		U.z, V.z, N.z, 0,
		0, 0, 0, 1
	};

	mat = th2 * th1;

	return mat;
}

glm::mat4 MyGLM::frustum(float l, float r, float b, float t, float n, float f) {
	glm::mat4 mat(1.0f);
	
	mat = {
		(2 * n) / (r - l), 0, 0, 0,
		0, (2 * n) / (t - b), 0, 0,
		(r + l) / (r - l), (t + b) / (t - b), -(f + n) / (f - n), -1,
		0, 0, (-2 * f * n) / (f - n), 0
	};
	
	return mat;
}