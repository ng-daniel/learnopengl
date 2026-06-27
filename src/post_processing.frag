#version 330 core

out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D screenTexture;

mat2 rotate2d(float angle);
vec2 pixelateCoords(vec2 coords, float pixelSize);

void main() {

  // chromatic aberration
  
  float shiftFactor = 0.05f;
  vec2 distFromCenter = TexCoords - vec2(0.5f);
  vec2 shiftVector = clamp(shiftFactor * distFromCenter, vec2(-0.5f), vec2(0.5f)); 

  vec2 r_texCoord = clamp(TexCoords + shiftVector, vec2(0.0f), vec2(1.0f));
  vec2 g_texCoord = clamp(TexCoords + rotate2d(30.0f) * shiftVector, vec2(0.0f), vec2(1.0f));
  vec2 b_texCoord = clamp(TexCoords + rotate2d(-30.0f) * shiftVector, vec2(0.0f), vec2(1.0f));

  float pixelSize = 0.005f;
  vec2 baseTexCoord = pixelateCoords(TexCoords, pixelSize);
  r_texCoord = pixelateCoords(r_texCoord, pixelSize);
  g_texCoord = pixelateCoords(g_texCoord, pixelSize);
  b_texCoord = pixelateCoords(b_texCoord, pixelSize);

  FragColor = texture(screenTexture, baseTexCoord);
  FragColor.r = texture(screenTexture, r_texCoord).r;
  FragColor.g = texture(screenTexture, g_texCoord).g;
  FragColor.b = texture(screenTexture, b_texCoord).b;
}

mat2 rotate2d(float angle) {
    return mat2(cos(angle), -sin(angle),
                sin(angle),  cos(angle));
}

vec2 pixelateCoords(vec2 coords, float pixelSize) {
    return floor(coords / pixelSize) * pixelSize + pixelSize * 0.5f;
}