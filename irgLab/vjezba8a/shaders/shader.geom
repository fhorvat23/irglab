#version 330 core
layout (triangles) in;
layout (triangle_strip, max_vertices = 3) out;

in vec3 gcolor[];

out vec3 color;
out vec3 phong;

uniform vec3 eye;
uniform vec3 lightPos;
uniform mat4 viewMat;
uniform mat4 projMat;
uniform mat4 modelMat;
uniform vec3 intensity;
uniform vec3 ambientIntensity;
uniform vec3 ambientColor;
uniform vec3 diffuseColor;
uniform vec3 specularColor;
uniform float specularExponent;

vec3 getNormal(vec3 v0, vec3 v1, vec3 v2)
{
    vec3 a = v1 - v0;
    vec3 b = v2 - v0;
    return normalize(cross(a, b));
}

void main() {
//    vec4 v0ws = vec4(gl_in[0].gl_Position.xyzw/gl_in[0].gl_Position.w);
//    vec4 v1ws = vec4(gl_in[1].gl_Position.xyzw/gl_in[1].gl_Position.w);
//    vec4 v2ws = vec4(gl_in[2].gl_Position.xyzw/gl_in[2].gl_Position.w);
//
//    vec3 v0 = vec3(v0ws.xy, 0.0);
//    vec3 v1 = vec3(v1ws.xy, 0.0);
//    vec3 v2 = vec3(v2ws.xy, 0.0);

//    vec3 normal = getNormal(v0, v1, v2);
    vec4 worldPos0 = modelMat * gl_in[0].gl_Position;
    vec4 worldPos1 = modelMat * gl_in[1].gl_Position;
    vec4 worldPos2 = modelMat * gl_in[2].gl_Position;

    vec3 n = getNormal(worldPos0.xyz, worldPos1.xyz, worldPos2.xyz);

    vec3 c = vec3(worldPos0 + worldPos1 + worldPos2)/3;

    vec3 l = normalize(lightPos - c);
    vec3 v = normalize(eye - c);
//    vec3 h = normalize((l + v)/2);
    vec3 r = reflect(-l, n);

    float k = 1;
    float d = distance(lightPos, c);

    float ln = max(0.0, dot(l, n));
//    float hn = dot(h, n);
    float rv = max(dot(r, v), 0.0);

    float Ir = ambientIntensity.r * ambientColor.r + 
        (intensity.r * (diffuseColor.r * ln + specularColor.r * pow(rv, specularExponent)))/
        (d + k);

    float Ig = ambientIntensity.g * ambientColor.g + 
        (intensity.g * (diffuseColor.g * ln + specularColor.g * pow(rv, specularExponent)))/
        (d + k);

    float Ib = ambientIntensity.b * ambientColor.b + 
        (intensity.b * (diffuseColor.b * ln + specularColor.b * pow(rv, specularExponent)))/
        (d + k);

    vec3 phong_components = vec3(Ir, Ig, Ib);

    phong = phong_components;
    for (int i = 0; i < 3; i++) {
//        color = gcolor[i];
        color = vec3(1.0);
        gl_Position = projMat * viewMat * modelMat * gl_in[i].gl_Position;
        EmitVertex();
    }
    EndPrimitive();
}