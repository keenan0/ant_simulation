// Shader-ul de fragment / Fragment shader 
#version 330 core

in vec4 ex_Color;
out vec4 out_Color;

uniform int codCol;

void main(void) 
{
    if (codCol == 1) {
        out_Color = vec4(0.0, 0.0, 0.0, 1.0); // Pentru varfuri
    } else {
        out_Color = ex_Color;
    }
}