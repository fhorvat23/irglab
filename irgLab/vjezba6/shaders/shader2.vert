#version 330 core
layout (location = 0) in vec3 aPos;

out VS_OUT {
	vec3 ucolor;
} vs_out;

uniform vec3 u_color;

void main()
{
	vs_out.ucolor = u_color;
	
	gl_Position = vec4(aPos, 1.0);
//	gl_Position = projMat * viewMat * modelMat * vec4(aPos, 1.0);
}