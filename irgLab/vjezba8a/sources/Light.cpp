#include "Light.h"

Light::Light(glm::vec3 intense, glm::vec3 aI, glm::vec3 pos) :
	Transform(pos, glm::vec3(0.0), glm::vec3(0.0), glm::vec3(0.0)),
	intensity(intense), ambientIntensity(aI) {}
