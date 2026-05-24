#include "Material.h"

Material::Material(glm::vec3 aC, glm::vec3 dC, glm::vec3 sC, float sE) : 
	ambientColor(aC), diffuseColor(dC), specularColor(sC), specularExponent(sE) {}