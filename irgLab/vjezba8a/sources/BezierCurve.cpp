#include "BezierCurve.h"

BezierCurve::BezierCurve(Shader* shader, std::vector<Renderable*> rends, glm::vec3 pos, Material material) : 
	Object(shader, pos, glm::vec3(1.0), glm::vec3(1.0), material) {

	renderables = rends;
	setPosition(glm::vec3(0.0f, 0.f, 0.0f));
}

void BezierCurve::render(glm::mat4 perspectiveMatrix, glm::mat4 viewMatrix, Light light, Shader* shader, Shader* shader_curve) {
	glUseProgram(shader_curve->ID);
	setShader(shader_curve);

	glUniformMatrix4fv(glGetUniformLocation(shader_curve->ID, "projMat"), 1, GL_FALSE, &perspectiveMatrix[0][0]);
	glUniformMatrix4fv(glGetUniformLocation(shader_curve->ID, "viewMat"), 1, GL_FALSE, &viewMatrix[0][0]);

	for (auto renderable : renderables)
		renderable->draw(this);
}