#version 330 core

out vec4 FragColor;

struct Material {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shininess;
  int texture_diffuse1;
};
uniform Material material;

struct DirLight {
    vec3 direction;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};  
uniform DirLight dirLight;

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir);  

uniform vec3 viewPos;
uniform sampler2D texture_diffuse1;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

void main() {
  vec3 norm = normalize(Normal);
  vec3 viewDir = normalize(viewPos - FragPos);

  vec3 result = CalcDirLight(dirLight, norm, viewDir);
  FragColor = vec4(texture(texture_diffuse1, TexCoords).rgb * result, 1.0);
}

vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir) {
  vec3 lightDir = normalize(-light.direction);
  float diff = max(dot(normal, lightDir), 0.0f);
  
  vec3 lightReflect = reflect(-lightDir, normal); 
  float spec = pow(max(dot(lightReflect, viewDir), 0.0f), material.shininess);

  vec3 ambient = material.ambient * light.ambient;
  vec3 diffuse = material.diffuse * diff * light.diffuse;
  vec3 specular = material.specular * spec * light.specular;
  return ambient + diffuse + specular;
}