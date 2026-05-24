#version 330 core
layout (location = 0) in vec3 aPos;
// layout (location = 1) in vec3 aUV;
// layout (location = 2) in mat4 modelMat;

out VS_OUT {
	vec3 ucolor;
//	mat4 viewMat;
//	mat4 projMat;
//	mat4 modelMat;
//	vec3 eye;
} vs_out;

// uniform mat4 tMatrica;
uniform vec3 u_color;
//uniform mat4 viewMat;
//uniform mat4 projMat;
//uniform mat4 modelMat;
//uniform vec3 eye;

void main()
{
	vs_out.ucolor = u_color;
//	vs_out.viewMat = viewMat;
//	vs_out.projMat = projMat;
//	vs_out.modelMat = modelMat;
//	vs_out.eye = eye;
	
	gl_Position = vec4(aPos, 1.0);
//	gl_Position = projMat * viewMat * modelMat * vec4(aPos, 1.0);
}