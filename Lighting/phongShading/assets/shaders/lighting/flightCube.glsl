#version 330 core
struct Material{
	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};

uniform Material material;//

uniform vec3 lightColor;//

out vec4 FragColor;
in vec3 Normal;
in vec3 FragPos;
in vec3 LightPos;

void main()
{
	// ambient
	vec3 ambient = material.ambient*lightColor;
	
	// diffuse
	vec3 norm = normalize(Normal);
	vec3 lightDir = normalize(LightPos - FragPos);
	float diff = max(dot(norm, lightDir), 0.0);
	vec3 diffuse = lightColor*(diff*material.diffuse); 

	// specular
	float specularStrength=0.5;
	vec3 viewDir = normalize(-FragPos);
	vec3 reflectDir = reflect(-lightDir, norm);
	float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
	vec3 specular =lightColor*(spec*material.specular);

	// result vector
	vec3 result = ambient+diffuse+specular;
	FragColor = vec4(result, 1.0);
}
