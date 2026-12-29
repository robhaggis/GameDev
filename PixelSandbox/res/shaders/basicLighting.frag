#version 450 core

in vec3 normal;
in vec3 fragPos;
in vec2 texCoords;

out vec4 FragColor;
  
//uniform vec3 objectColour;
uniform vec3 viewPos;


struct Material
{
    sampler2D diffuseTexture;
    sampler2D specularTexture;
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
    vec3 ambient = light.ambient * vec3(texture(mat.diffuseTexture, texCoords));

    //Diffuse Lighting
    vec3 norm = normalize(normal);
    vec3 lightDir = normalize (light.pos - fragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * vec3(texture(mat.diffuseTexture, texCoords))* light.diffuse;

    //Specular Lighting
    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = light.specular * spec * vec3(texture(mat.specularTexture, texCoords));

    FragColor = vec4(ambient + diffuse + specular, 1.0);
}