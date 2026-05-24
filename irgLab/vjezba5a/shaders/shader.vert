#version 330 core
layout (location = 0) in vec3 aPos;
// layout (location = 1) in vec3 aUV;
// layout (location = 2) in mat4 modelMat;

out vec3 color;

// uniform mat4 tMatrica;
uniform vec3 u_color;
uniform mat4 viewMat;
uniform mat4 projMat;
uniform mat4 modelMat;

void main()
{
	color = u_color;
	vec4 vec = projMat * viewMat * vec4(aPos, 1.0);
	vec.z = 0.0;
	//gl_Position = vec;
	gl_Position = projMat * viewMat * modelMat * vec4(aPos, 1.0);
}