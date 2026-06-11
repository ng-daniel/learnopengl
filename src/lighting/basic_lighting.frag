#version 330 core
out vec4 FragColor;

struct Material {
  vec3 ambient;
  vec3 diffuse;
  vec3 specular;
  float shininess;
};
uniform Material material;

struct Light {
  vec3 position;
  vec3 direction;

  vec3 ambient;
  vec3 diffuse;
  vec3 specular;

  float constant;
  float linear;
  float quadratic;
};
uniform Light light;

uniform vec3 viewPos;

in vec3 FragPos;
in vec3 Normal;

void main() {
  
  vec3 ambient = material.ambient * light.ambient;

  vec3 lightDir =  normalize(light.position - FragPos); // normalize(-light.direction); // technically points towards light
  float diff = max(dot(Normal, lightDir), 0.0f); // light directness coefficient
  vec3 diffuse = material.diffuse * diff * light.diffuse;

  vec3 lightReflect = reflect(-lightDir, Normal);
  vec3 viewDir = normalize(viewPos - FragPos);
  float spec = pow(max(dot(lightReflect, viewDir), 0.0f), material.shininess);
  vec3 specular = material.specular * spec * light.specular;

  float distance = length(light.position - FragPos);
  float attenuation = 1.0 / (light.constant + light.linear * distance + 
    		    light.quadratic * (distance * distance));
  ambient *= attenuation;
  diffuse *= attenuation;
  specular *= attenuation;

  FragColor = vec4(
    diffuse + ambient + specular, 1.0
  );
}