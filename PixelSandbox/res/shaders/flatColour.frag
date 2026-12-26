#version 450 core
out vec4 FragColour;

//RGb Colour Data
uniform vec3 colourIn;

void main()
{
	FragColour = vec4(colourIn, 1.0);
}




