#version 450 core

in vec3 normal;
in vec3 fragPos;

out vec4 FragColor;
  
//uniform vec3 objectColour;
uniform vec3 viewPos;

struct Material
{
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
    float shininess;
};

struct Light
{
    vec3 pos;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};


uniform Material mat;
uniform Light light;

void main()
{

    //Ambient Lighting
    vec3 ambient = mat.ambient * light.ambient;

    //Diffuse Lighting
    vec3 norm = normalize(normal);
    vec3 lightDir = normalize (light.pos - fragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = (diff * mat.diffuse) * light.diffuse;

    //Specular Lighting
    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = (mat.specular * spec) * light.specular;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, 1.0);
}