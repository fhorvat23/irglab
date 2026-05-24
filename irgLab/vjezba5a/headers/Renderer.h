#pragma once

#include "Object.h"
#include "Light.h"
#include "Camera.h"

class Renderer {
private:
	Light light;
	Camera camera;
	int width;
	int height;
	std::vector<Object*> objects;
	float deltaTime = 0;
public:
	Renderer() = default;
	Renderer(std::vector<Object*> objects, int width, int height);
	//Renderer(std::vector<std::vector<Renderable*>> rends);
	void render();
	void registerRenderable(Object* obj);
	void update(float deltaTime);
	void drawWorldAxis(Shader* shader);
	void deleteBuffers();
};