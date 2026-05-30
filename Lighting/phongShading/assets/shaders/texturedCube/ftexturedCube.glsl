#version 330 core
struct Material{
	vec3 ambient;
	sampler2D diffuse;
	vec3 specular;
	float shininess;
};
struct Light{
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

uniform Light light;
uniform Material material;

in vec2 TexCoords;
in vec3 Normal;
in vec3 LightPos;
in vec3 FragPos;

out vec4 FragColor;

void main(){
	//ambient
	vec3 ambient = light.ambient*material.ambient;
	//diffuse
	vec3 norm = normalize(Normal); 
	vec3 lightDir = normalize(LightPos - FragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = light.diffuse*(diff*texture(material.diffuse, TexCoords).rgb);
	//result vector
	vec3 result = ambient+diffuse;
	FragColor = vec4(result, 1.0);
}
