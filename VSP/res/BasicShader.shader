#version 330 core
layout(location = 0) in vec4 aPos;
out vec2 pos;


void main()
{
	gl_Position = aPos;

	
	pos = 1.0f*aPos.xy;
}

#SPLIT

#version 330 core
in vec2 pos;
out vec4 FragColor;

uniform vec2 p1;
uniform vec2 p2;
uniform vec2 p3;



void main()
{

	float d12 = 0.0f;
	if (abs(p2.x - p1.x) <= 0.001) {
		d12 = abs(pos.x - p1.x);
	}
	else {
		float m12 = (p2.y - p1.y) / (p2.x - p1.x);
		float c12 = p2.y - m12*p2.x;

		d12 = (m12*pos.x - pos.y + c12) / sqrt(1 + m12*m12);
	}

	float d23 = 0.0f;
	if (abs(p3.x - p2.x) <= 0.001) {
		d23 = abs(pos.x - p2.x);
	}
	else {
		float m23 = (p3.y - p2.y) / (p3.x - p2.x);
		float c23 = p3.y - m23*p3.x;

		d23 = (m23*pos.x - pos.y + c23) / sqrt(1 + m23*m23);
	}

	float d13 = 0.0f;
	if (abs(p3.x - p1.x) <= 0.001) {
		d13 = abs(pos.x - p1.x);
	}
	else {
		float m13 = (p3.y - p1.y) / (p3.x - p1.x);
		float c13 = p3.y - m13*p3.x;

		d13 = (m13*pos.x - pos.y + c13) / sqrt(1 + m13*m13);
	}


	float dist = min(min(abs(d12), abs(d13)), abs(d23));

	

	FragColor = vec4(0.0, 1 - exp(-0.8f*dist), 0.0,1.0f );
}