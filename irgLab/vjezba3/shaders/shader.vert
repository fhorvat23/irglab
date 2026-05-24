#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aCol;

out vec3 color; // nece trebat

uniform mat4 tMatrica;
uniform vec3 u_color;
uniform bool use_uniform;
uniform float u_time;

void main()
{
	// color = aCol;
	if (use_uniform)
		color = u_color;
	else {
		color.x = (aCol.x+0.1f)*abs(sin(u_time/1.5)/2.0f)+0.3f;
		color.y = (aCol.y+0.2f)*abs(sin(u_time/1.3+2)/2.0f)+0.3f;
		color.z = (aCol.z+0.1f)*abs(cos(u_time)/2.0f)+0.3f;
	}
    gl_Position = tMatrica*vec4(aPos, 1.0);
	// gl_Position = vec4(aPos, 1.0);
}