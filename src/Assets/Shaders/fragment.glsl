#version 330 core

in vec3 vertexColor;
in vec2 texCoord;

out vec4 FragColor;

uniform sampler2D theTexture;
uniform sampler2D theTexture1;

void main()
{
    vec4 base = texture(theTexture, texCoord);

    vec4 overlay = texture(theTexture1, texCoord);

    FragColor = mix(base, overlay, overlay.a);
}