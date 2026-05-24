#pragma once

#include <glad/glad.h>

class Renderable {
protected:
	GLuint VAO;
public:
	Renderable();
	virtual void draw() = 0;
};