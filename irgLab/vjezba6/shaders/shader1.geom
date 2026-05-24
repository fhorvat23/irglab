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

uniform float time; 



vec4 explode(vec4 position, vec3 normal)
{
    float magnitude = 0.5;
    vec3 direction = normal * ((sin(time) + 1.0) / 2.0) * magnitude; 
    return position + vec4(direction, 0.0);
}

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

    vec3 normal = getNormal(worldPos0.xyz, worldPos1.xyz, worldPos2.xyz);
    float a = normal.x;
    float b = normal.y;
    float c = normal.z;
    float d = -a * worldPos0.x - b * worldPos0.y - c * worldPos0.z;
    float res = a * eye.x + b * eye.y + c * eye.z + d;
    if (res > 0) {
        for (int i = 0; i < 3; i++) {
            color = gs_in[i].ucolor;
            gl_Position = projMat * viewMat * modelMat * gl_in[i].gl_Position;
            EmitVertex();
        }
        EndPrimitive();
    }
//    vec3 normal = GetNormal();
//
//    gl_Position = explode(gl_in[0].gl_Position, normal);
//    color = gs_in[0].ucolor;
//    EmitVertex();
//    gl_Position = explode(gl_in[1].gl_Position, normal);
//    color = gs_in[1].ucolor;
//    EmitVertex();
//    gl_Position = explode(gl_in[2].gl_Position, normal);
//    color = gs_in[2].ucolor;
//    EmitVertex();
//    EndPrimitive();
}