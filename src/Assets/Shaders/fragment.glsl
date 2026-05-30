#version 330 core

in vec3 vertexColor;
in vec2 texCoord;

out vec4 FragColor;

uniform sampler2D theTexture;

void main()
{
    FragColor = texture(theTexture, texCoord);
}