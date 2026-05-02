#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;


uniform mat4 view;
uniform mat4 projection;


out vec3 ourColor;


void main()
{
	gl_Position = projection * view * vec4(aPos, 1.0);
	ourColor = aColor;
}

#SPLIT



#version 330 core
out vec4 color;
in vec3 ourColor;

void main()
{
	color = vec4(ourColor, 1.0);
}

