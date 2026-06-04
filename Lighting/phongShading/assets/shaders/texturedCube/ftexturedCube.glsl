#version 330 core
struct Material{
	sampler2D diffuse;
	sampler2D specular;
	sampler2D emission;
	float shininess;
};
struct Light{
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

uniform Light light;
uniform Material material;
uniform float emissionGlow;
uniform float time;

in vec2 TexCoords;
in vec3 Normal;
in vec3 LightPos;
in vec3 FragPos;

out vec4 FragColor;

void main(){
	//ambient
	vec3 ambient = light.ambient*texture(material.diffuse, TexCoords).rgb;
	//diffuse
	vec3 norm = normalize(Normal); 
	vec3 lightDir = normalize(LightPos - FragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = light.diffuse*(diff*texture(material.diffuse, TexCoords).rgb);
	//specular
	vec3 viewDir = normalize(-FragPos);
	vec3 reflectDir = reflect(-lightDir, norm);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
	vec3 specTex = texture(material.specular, TexCoords).rgb;
	vec3 specular = light.specular * spec * specTex;
	//emission
	vec3 emission = vec3(0.0);
	if(length(specTex) == 0){
		emission = max(0.0,emissionGlow) * texture(material.emission, TexCoords+vec2(0.0,time)).rgb;
	}
	//result vector
	vec3 result = ambient+diffuse+specular+emission; 
	FragColor = vec4(result, 1.0);
}
