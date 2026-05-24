#pragma once

#include "Renderable.h"
#include "Object.h"

Renderable::Renderable() {
	glGenVertexArrays(1, &VAO);
}