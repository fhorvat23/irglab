#pragma once

#include "Object.h"
#include "Light.h"
#include "Camera.h"

class Renderer {
private:
	Light light;
	int width;
	int height;
	std::vector<Object*> objects;
public:
	Camera camera;
	float deltaTime = 0;
	Renderer() = default;
	Renderer(std::vector<Object*> objects, int width, int height, Light light);
	//Renderer(std::vector<std::vector<Renderable*>> rends);
	void render(Shader* shader, Shader* shader_ax);
	void registerRenderable(Object* obj);
	void unregisterRenderable(Object* obj);
	void moveObject(Object* obj, glm::vec3 delta);
	void update(float deltaTime);
	void changeZoom(float delta);
	void drawWorldAxis(Shader* shader_ax, Shader* main_shader);
	void deleteBuffers();
};