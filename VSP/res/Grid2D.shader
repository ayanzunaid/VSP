#version 330 core
layout(location = 0) in vec3 aPos;         
layout(location = 1) in vec2 aTexCoord;  


uniform mat4 view;
uniform mat4 projection;
uniform float scale;
uniform vec3 camPos;
uniform int tileCount;



out vec2 TexCoord;


void main()
{
	int z = gl_InstanceID / tileCount - (tileCount - 1) / 2;
	int x = gl_InstanceID % tileCount - (tileCount - 1) / 2;
	  
	vec3 aInstancePos = vec3((floor(camPos.x / scale) + 0.5f)*scale, 0.0f  , (floor(camPos.z / scale) + 0.5f)*scale)  + vec3(float(x)*scale,0.0f,float(z)*scale);
	TexCoord = aTexCoord;
	gl_Position = projection * view * vec4(scale*aPos + aInstancePos, 1.0);
}

#SPLIT



#version 330 core
in vec2 TexCoord; 
out vec4 FragColor;

uniform vec3 lineWeight = vec3(0.0, 1.0, 0.0);

void main() {

	/*vec2 fw = fwidth(TexCoord);

	// 2. Base line thickness (Adjust this if lines are too thin)
	float baseThickness = 0.01;

	// 3. Distance from the closest edge (0 or 1)
	// If TexCoord is 0.5 (middle), edgeDist is 0.5
	// If TexCoord is 0.01 (edge), edgeDist is 0.01
	vec2 edgeDist = min(TexCoord, 1.0 - TexCoord);

	// 4. THE LOGIC FIX:
	// If edgeDist is SMALLER than thickness, we are on a line.
	// We use smoothstep to make the transition 1-pixel wide.
	vec2 line = 1.0 - smoothstep(vec2(baseThickness), vec2(baseThickness) + fw, edgeDist);
	float alpha = max(line.x, line.y);

	// 5. DISCARD THE MIDDLE
	// If alpha is 0, we are in the "hole" (the middle of the square)
	if (alpha < 0.01) {
		discard;
	}
	*/
	// 6. DRAW THE LINE
	FragColor = vec4(0.439, 0.329, 0.243, 1.0);
}