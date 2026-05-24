#include "Object.h"
#include "Shader.h"

Object::Object(Shader* shader) : shader(shader) {}

int Object::getShaderID() {
	return shader->ID;
}