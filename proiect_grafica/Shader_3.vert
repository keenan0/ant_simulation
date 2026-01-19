// Shader-ul de varfuri / Vertex shader
#version 330 core

layout(location = 0) in vec4 in_Position;
layout(location = 1) in vec4 in_Color;
layout(location = 2) in vec3 in_Normal;

out vec3 ex_Color;
out vec3 frag_Position;
out vec3 frag_Normal;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 modelMatrix; // Matricea de modelare (pentru mutarea obiectelor)

void main(void)
{
    // Calculam pozitia in lumea reala (World Space)
    gl_Position = projection * view * modelMatrix * in_Position;

    // FragPos si Normal trebuie transformate cu matricea de modelare
    frag_Position = vec3(modelMatrix * in_Position);
    frag_Normal = normalize(mat3(transpose(inverse(modelMatrix))) * in_Normal);

    ex_Color = in_Color.rgb;
}