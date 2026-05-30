#version 330 core

out vec4 FragColor;

in vec3 ourColor;
in vec2 TexCoord;

uniform sampler2D texture1;
uniform sampler2D texture2;

uniform float mixAmount;

void main()
{
    vec4 tex1 = texture(texture1, vec2(TexCoord.x, TexCoord.y));
    vec4 tex2 = texture(texture2, TexCoord);
    FragColor = mix(tex1, tex2, mixAmount) * vec4(ourColor, 1);
}
