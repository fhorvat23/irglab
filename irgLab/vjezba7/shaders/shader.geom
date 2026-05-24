#version 330 core
layout (triangles) in;
layout (line_strip, max_vertices = 3) out;

in vec3 gcolor[];

out vec3 fcolor;

vec3 getNormal(vec3 v0, vec3 v1, vec3 v2)
{
    vec3 a = v1 - v0;
    vec3 b = v2 - v0;
    return normalize(cross(a, b));
}

void main() {
    vec4 v0ws = vec4(gl_in[0].gl_Position.xyzw/gl_in[0].gl_Position.w);
    vec4 v1ws = vec4(gl_in[1].gl_Position.xyzw/gl_in[1].gl_Position.w);
    vec4 v2ws = vec4(gl_in[2].gl_Position.xyzw/gl_in[2].gl_Position.w);

    vec3 v0 = vec3(v0ws.xy, 0.0);
    vec3 v1 = vec3(v1ws.xy, 0.0);
    vec3 v2 = vec3(v2ws.xy, 0.0);

    vec3 normal = getNormal(v0, v1, v2);
    if (normal.z > 0) {
        for (int i = 0; i < 3; i++) {
            fcolor = gcolor[i];
//                        color = vec3(0.15, 0.4, 0.9);
            gl_Position = gl_in[i].gl_Position;
            EmitVertex();
        }
        EndPrimitive();
    }
}