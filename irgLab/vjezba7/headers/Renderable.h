#pragma once

#include <glad/glad.h>

class Object;

class Renderable {
protected:
	GLuint VAO;
	friend class BezierBuilder;
public:
	Renderable();
	virtual void draw(Object* obj) = 0;
	virtual void deleteBuffers() = 0;
};