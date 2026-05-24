#version 330 core
layout (location = 0) in vec3 aPos;

out vec3 gcolor;

uniform vec3 u_color;

void main()
{
	gcolor = u_color;

	gl_Position = vec4(aPos, 1.0);
//	gl_Position = projMat * viewMat * modelMat * vec4(aPos, 1.0);
}