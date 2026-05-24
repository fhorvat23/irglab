#pragma once

#include "Renderable.h"

Renderable::Renderable() {
	glGenVertexArrays(1, &VAO);
}