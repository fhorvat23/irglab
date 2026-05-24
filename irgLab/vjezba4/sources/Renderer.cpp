#include "Renderer.h"

Renderer::Renderer(std::vector<Object*> objs, int width, int height)
	: objects(objs), width(width), height(height) {}

//Renderer::Renderer(std::vector<std::vector<Renderable*>> rends) {
//	for (auto rend : rends) {
//
//	}
//}

void Renderer::render() {
	glm::mat4 perspectiveMatrix = camera.getPerspectiveMatrix(glm::vec2(width, height));
	glm::mat4 viewMatrix = camera.getViewMatrix();
	for (auto obj : objects)
		obj->render(perspectiveMatrix, viewMatrix, light);
}

void Renderer::registerRenderable(Object* obj) {
	objects.push_back(obj);
}

void Renderer::update(float deltaTime) {
	this->deltaTime = deltaTime;
}