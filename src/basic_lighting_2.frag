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

struct PointLight {
    vec3 position;
  
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

    float constant;
    float linear;
    float quadratic;
};
#define N_POINT_LIGHTS 1
uniform PointLight pointLights[N_POINT_LIGHTS];
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);

uniform vec3 viewPos;
uniform sampler2D texture_diffuse1;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

void main() {
  // FragColor = texture(texture_diffuse1, TexCoords);
  vec3 norm = normalize(Normal);
  vec3 viewDir = normalize(viewPos - FragPos);

  vec3 result = CalcDirLight(dirLight, norm, viewDir);
  for(int i = 0; i < N_POINT_LIGHTS; i++)
    result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);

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

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir) {
  vec3 lightDir = normalize(light.position - fragPos); // normalize(-light.direction); // technically points towards light
  float diff = max(dot(normal, lightDir), 0.0f); // light directness coefficient
  
  vec3 lightReflect = reflect(-lightDir, normal);
  float spec = pow(max(dot(lightReflect, viewDir), 0.0f), material.shininess);

  float distance = length(light.position - fragPos);
  float attenuation = 1.0 / (light.constant + light.linear * distance + 
    		    light.quadratic * (distance * distance));

  vec3 ambient = material.ambient * light.ambient;
  vec3 diffuse = material.diffuse * diff * light.diffuse;
  vec3 specular = material.specular * spec * light.specular;

  ambient *= attenuation;
  diffuse *= attenuation;
  specular *= attenuation;

  return ambient + diffuse + specular;
}