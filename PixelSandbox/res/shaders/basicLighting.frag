#version 450 core

in vec3 normal;
in vec3 fragPos;

out vec4 FragColor;
  
uniform vec3 objectColour;
uniform vec3 lightColour;
uniform vec3 lightPos;
uniform vec3 viewPos;

void main()
{

    //Ambient Lighting
    float ambientStrength = 0.1f;
    vec3 ambient = ambientStrength * lightColour;

    //Diffuse Lighting
    vec3 norm = normalize(normal);
    vec3 lightDir = normalize (lightPos - fragPos);

    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * lightColour;

    //Specular Lighting
    float specularStrength = 0.5;
    vec3 viewDir = normalize(viewPos - fragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specularStrength * spec * lightColour;

    vec3 result = (ambient + diffuse + specular) * objectColour;
    FragColor = vec4(result, 1.0);
}