#version 450 core
out vec4 FragColor;
  
uniform vec3 objectColour;
uniform vec3 lightColour;

void main()
{
    float ambientStrength = 0.1f;
    vec3 ambient = ambientStrength * lightColour;

    vec3 result = ambient * objectColour;
    FragColor = vec4(result, 1.0);
}