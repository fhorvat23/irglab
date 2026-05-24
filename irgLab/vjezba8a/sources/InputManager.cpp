#include "InputManager.h"
#include "Transform.h"
#include "Renderer.h"
#include <iostream>

namespace InputManager{
	Transform* movable = nullptr;
	Renderer* renderer = nullptr;
	bool constrainPitch = true;
	float lastX = 0.0f;
	float lastY = 0.0f;
	bool firstMouse = true;
	bool keys[6] = { 0, 0, 0, 0, 0, 0 };
}

void InputManager::init(Renderer* rend, Transform* mov, bool conPitch, int width, int height) {
	renderer = rend;
	movable = mov;
	constrainPitch = conPitch;
	lastX = 0.0f;
	lastY = 0.0f;
}

void InputManager::framebuffer_size_callback(GLFWwindow* window, int Width, int Height) {
	glViewport(0, 0, Width, Height);
}

void InputManager::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {	
	if (key == GLFW_KEY_W && (action == GLFW_PRESS)) keys[0] = 1;
	if (key == GLFW_KEY_A && (action == GLFW_PRESS)) keys[1] = 1;
	if (key == GLFW_KEY_S && (action == GLFW_PRESS)) keys[2] = 1;
	if (key == GLFW_KEY_D && (action == GLFW_PRESS)) keys[3] = 1;
	if (key == GLFW_KEY_E && (action == GLFW_PRESS)) keys[4] = 1;
	if (key == GLFW_KEY_Q && (action == GLFW_PRESS)) keys[5] = 1;

	if (key == GLFW_KEY_W && (action == GLFW_RELEASE)) keys[0] = 0;
	if (key == GLFW_KEY_A && (action == GLFW_RELEASE)) keys[1] = 0;
	if (key == GLFW_KEY_S && (action == GLFW_RELEASE)) keys[2] = 0;
	if (key == GLFW_KEY_D && (action == GLFW_RELEASE)) keys[3] = 0;
	if (key == GLFW_KEY_E && (action == GLFW_RELEASE)) keys[4] = 0;
	if (key == GLFW_KEY_Q && (action == GLFW_RELEASE)) keys[5] = 0;

	if (key == GLFW_KEY_F && (action == GLFW_PRESS))
		new_control_point = true;

	if (key == GLFW_KEY_SPACE && (action == GLFW_PRESS))
		animate = true;

	if (key == GLFW_KEY_R && (action == GLFW_PRESS))
		renderer->camera.setOrientation(renderer->camera.front, glm::vec3(0.0, 1.0f, 0.0));
}

void InputManager::key_input() {
	float cameraSpeed = 8.0f;
	glm::vec3 move(0.0f);

	if (keys[0]) move.z = -1;
	if (keys[1]) move.x = -1;
	if (keys[2]) move.z = 1;
	if (keys[3]) move.x = 1;
	if (keys[4]) move.y = 1;
	if (keys[5]) move.y = -1;

	bool moved = keys[0] || keys[1] || keys[2] || keys[3] || keys[4] || keys[5];
	if (moved) InputManager::movable->localMove(move * renderer->deltaTime * cameraSpeed);
}

void InputManager::scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
	renderer->changeZoom(-yoffset*3.0);
}

void InputManager::mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
}

void InputManager::cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}
	float xOffset = xpos - lastX;
	float yOffset = -ypos + lastY;
	lastX = xpos;
	lastY = ypos;

	const float sensitivity = 0.1f;
	xOffset *= sensitivity;
	yOffset *= sensitivity;

	//renderer->camera.rotateFPS(xOffset, yOffset);
	movable->rotateFPS(xOffset, yOffset, constrainPitch);
}

void InputManager::poll_events() {
	glfwPollEvents();
	key_input();
}

void InputManager::register_movable(Transform* obj) {
	InputManager::movable = obj;
}