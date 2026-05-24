#version 330 core
out vec4 FragColor;

in vec3 color;
in vec3 phong;

void main()
{
    vec3 clamped = clamp(phong, 0.0, 1.0);
//    vec3 final_color = clamped * color;
    vec3 final_color = phong * color;
    FragColor = vec4(final_color, 1.0);
//    FragColor = vec4(0.0, 1.0, 0.0, 1.0);
} 