#version 430 core

struct GrassBlade {
	vec4 position; // xyz = World Position, w = Height
	vec4 params;   
};


layout(local_size_x = 8, local_size_y = 8, local_size_z = 1) in;

layout(std430, binding = 0) buffer GrassData {
	GrassBlade blades[];
};

uniform int gridSize;
uniform int tw;

uint hash(uint x) {
	uint state = x * 747796405u + 2891336453u;
	uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
	return (word >> 22u) ^ word;
}

float randomFloat(uint x) {
	return float(hash(x)) / 4294967295.0;
}


float boxMuller(uint seed) {
	// 1. Get two uniform random floats in (0, 1]
	// We add 1 to the seed for the second float to ensure they are independent
	float u1 = float(hash(seed)) / 4294967295.0;
	float u2 = float(hash(seed + 12345u)) / 4294967295.0;

	// Avoid log(0)
	u1 = max(u1, 1e-7);

	// 2. Standard Box-Muller transform (Standard Normal: Mean 0, Sigma 1)
	float z0 = sqrt(-2.0 * log(u1)) * cos(6.283185307 * u2);

	// 3. Scale and Shift
	// Mean = 10.0, Sigma = 0.666 (so 3 * sigma = 2.0)
	return 10.0 + z0 * 0.6666667;
}



void main() {
	uint x = gl_GlobalInvocationID.x;
	uint y = gl_GlobalInvocationID.y;

	// MANDATORY: Skip threads that are outside the 50x50 grid
	if (x >= uint(gridSize) || y >= uint(gridSize)) return;

	uint index = y * uint(gridSize) + x;
	float px = (x + 0.1f + min(randomFloat(index), 0.8f))*tw;
	float py = 0.0f;
	float pz = (y + 0.1f + min(randomFloat(index+12345u), 0.8f))*tw;

	float th = 360.0f*randomFloat(index);
	float dirx = cos(th);
	float dirz = sin(th);

	float height = boxMuller(index);


	blades[index].position = vec4(px,py,pz,height);
	blades[index].params = vec4(0.57f, dirx, dirz, float(hash(index)));



}