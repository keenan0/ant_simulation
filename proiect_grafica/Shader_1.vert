// Shader-ul de varfuri / Vertex shader
#version 330 core

layout(location = 0) in vec4 in_Position;
layout(location = 1) in vec4 in_Color;
layout(location = 2) in vec3 in_Normal;

out vec4 ex_Color;
out vec3 FragPos;
out vec3 Normal;

uniform mat4 view;
uniform mat4 projection;
uniform mat4 modelMatrix; // Matricea de modelare (pentru mutarea obiectelor)

void main(void)
{
    // Calculul pozitiei finale folosind matricele separate
    gl_Position = projection * view * modelMatrix * in_Position;
    
    // Transmiterea culorii
    ex_Color = in_Color;
    
    // Pozitia fragmentului si normala pentru iluminare
    FragPos = vec3(modelMatrix * in_Position);
    Normal = mat3(transpose(inverse(modelMatrix))) * in_Normal;
}