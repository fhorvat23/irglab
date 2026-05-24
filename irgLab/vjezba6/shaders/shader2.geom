#version 330 core
layout (triangles) in;
layout (line_strip, max_vertices = 3) out;

in VS_OUT {
    vec3 ucolor;
} gs_in[];

uniform mat4 projMat;
uniform mat4 viewMat;
uniform mat4 modelMat;
uniform vec3 eye;

out vec3 color;

vec3 getNormal(vec3 v0, vec3 v1, vec3 v2)
{
    vec3 a = v1 - v0;
    vec3 b = v2 - v0;
    return normalize(cross(a, b));
}

void main() {
    vec4 worldPos0 = modelMat * gl_in[0].gl_Position;
    vec4 worldPos1 = modelMat * gl_in[1].gl_Position;
    vec4 worldPos2 = modelMat * gl_in[2].gl_Position;

    vec3 n = getNormal(worldPos0.xyz, worldPos1.xyz, worldPos2.xyz);
    float a = n.x;
    float b = n.y;
    float c = n.z;
    float d = -a * worldPos0.x - b * worldPos0.y - c * worldPos0.z;

    vec3 center = vec3(((worldPos0 + worldPos1 + worldPos2)/3).xyz);
    vec3 e = eye - center;

    if (dot(n, e) > 0) {
        for (int i = 0; i < 3; i++) {
            color = gs_in[i].ucolor;
            gl_Position = projMat * viewMat * modelMat * gl_in[i].gl_Position;
            EmitVertex();
        }
        EndPrimitive();
    }
}