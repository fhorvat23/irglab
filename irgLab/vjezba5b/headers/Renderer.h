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
	Renderer(std::vector<Object*> objects, int width, int height);
	//Renderer(std::vector<std::vector<Renderable*>> rends);
	void render();
	void registerRenderable(Object* obj);
	void update(float deltaTime);
	void changeZoom(float delta);
	void drawWorldAxis(Shader* shader);
	void deleteBuffers();
};