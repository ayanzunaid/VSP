#version 430 core

struct GrassBlade {
	vec4 position; // xyz = World Position, w = Height
	vec4 params;   // x = width?, yz = direction, w = hash/seed
};

layout(std430, binding = 0) buffer GrassData {
	GrassBlade blades[];
};

uniform mat4 projection;
uniform mat4 view;
uniform vec3 lightPosition = vec3(10000.0 , 10000.0 , 1000.0);
uniform vec3 camPos;
uniform float rotateThresh = 50.0;
uniform float uTime;

out vec3 normal;
out vec3 toLight;
out vec3 toCamera; 
out float uCoord;





vec3 getCubicBezier(vec3 p0, vec3 p1, vec3 p2, vec3 p3, float t) {
	float it = 1.0 - t;
	
	float b0 = it * it * it;
	float b1 = 3.0 * it * it * t;
	float b2 = 3.0 * it * t * t;
	float b3 = t * t * t;

	return b0 * p0 + b1 * p1 + b2 * p2 + b3 * p3;
}


vec3 getBezierTangent(float t, vec3 p0, vec3 p1, vec3 p2, vec3 p3) {
	float invT = 1.0 - t;

	// Formula for the derivative: 
	// B'(t) = 3*(1-t)^2*(P1 - P0) + 6*(1-t)*t*(P2 - P1) + 3*t^2*(P3 - P2)
	vec3 tangent = 3.0 * invT * invT * (p1 - p0) +
		6.0 * invT * t    * (p2 - p1) +
		3.0 * t * t       * (p3 - p2);

	return normalize(tangent);
}


vec3 rotateVector(vec3 v, vec3 axis, float angle) {
	vec3 k = normalize(axis);
	float cosTheta = cos(radians(angle));
	float sinTheta = sin(radians(angle));

	return v * cosTheta +
		cross(k, v) * sinTheta +
		k * dot(k, v) * (1.0 - cosTheta);
}

float easeOutCubic(float t) {
	return 1.0 - pow(1.0 - t, 3.0);
}


void main() {
	GrassBlade currentBlade = blades[gl_InstanceID];
	vec3 P0 = currentBlade.position.xyz;
	float H = currentBlade.position.w;
	float W = currentBlade.params.x;
	float ROC = W *3.732;
	float hash = currentBlade.params.w;
	vec3 dir = vec3(currentBlade.params.y, 0.0f, currentBlade.params.z);
	vec3 P3 = P0 + vec3(0.0, H, 0.0)+ H*0.5*dir;

	vec3 P1 = P0 + vec3(0.0, H / 3.0, 0.0);
	vec3 animdir = vec3(cos(hash + 12345.0)*cos(hash) , sin(hash + 12345.0) , cos(hash + 12345.0)*sin(hash));
	vec3 P2 = P0 + vec3(0.0, (2.0*H) / 3.0, 0.0);

	
	P2 = P2 + 0.71f*sin(uTime)*animdir;
	P3 = P3 + 0.71f*sin(uTime)*animdir;

	float t = floor(float(gl_VertexID) / 2.0) / 3.0;

	vec3 tangent = getBezierTangent(t , P0  , P1 , P2 , P3);

	vec3 wdir  = cross(tangent, vec3(0.0, 1.0, 0.0));
	
	if (length(wdir) < 0.2) {
		wdir = cross(dir, vec3(0.0, 1.0, 0.0));
	}

	if (gl_VertexID % 2 == 0)  wdir = -1.0*wdir;
	

	wdir = normalize(wdir);

	vec3 spleenPointPos = getCubicBezier(P0, P1, P2, P3, t);
	
	vec3 spleenToCam = normalize(camPos - spleenPointPos);

	vec3 spleenNormal = normalize(cross(wdir, tangent));
	//float toCamth = degrees(acos(dot(wdir, spleenToCam)));
	float side = max(dot(spleenNormal.xz, spleenToCam.xz),0.0);
	float wdirSide = dot(wdir, spleenToCam);
	wdirSide = step(0.0, wdirSide) * 2.0 - 1.0;

	float thickeningFactor = easeOutCubic(1.0 - side)*2.0;
	thickeningFactor *= smoothstep(0.0, 0.2, side);

	/*if (toCamth <= rotateThresh && side <= 0.0 ) {
		
		wdir = rotateVector(wdir,-tangent, rotateThresh - toCamth);
	}

	if (toCamth <= rotateThresh && side > 0.0) {

		wdir = rotateVector(wdir, tangent, rotateThresh - toCamth);
	}

	

	if (180.0 - toCamth <= rotateThresh && side <= 0.0) {
		wdir = rotateVector(wdir, tangent, rotateThresh - 180.0 + toCamth);
	}

	if (180.0 - toCamth <= rotateThresh && side > 0.0) {
		wdir = rotateVector(wdir, -tangent, rotateThresh - 180.0 +  toCamth);
	}

	wdir = normalize(wdir);
	*/

	
	vec3 awPos = spleenPointPos + W*(1 - t)*wdir;


	toCamera = camPos - awPos;
	toLight = lightPosition - awPos;
	uCoord = awPos.y / H;






	//vec3 cn = (gl_VertexID % 2 == 0) ? cross(-1.0*wdir, tangent) : cross(wdir, tangent);
	//cn = normalize(cn);
	normal = normalize(ROC*(1 - 0.8*t*t)*vec3(0.0,1.0,0.0) + W*(1 - t)*wdir);

	vec4  viewSpacePos = view * vec4(awPos, 1.0);
	viewSpacePos.x += thickeningFactor*W*(1-t)*wdirSide;
	gl_Position = projection *viewSpacePos;
}


#SPLIT


#version 430 core
#define PI 3.14159265359

in vec3 normal;
in vec3 toLight;
in vec3 toCamera;
in float uCoord;

uniform float shineDamper = 32.0;
uniform float reflectivity = 0.5;
uniform float ambientStrength = 0.2;

uniform vec3 lightColor = vec3(1.0, 1.0, 1.0);

out vec4 FragColor;

void main() {

vec3 unitNormal = normalize(normal);
/*
float thy = acos(dot(unitNormal, vec3(0.0, 1.0, 0.0)));

float C =tan((1 + pow(((2 * thy) / PI) - 1, 3))*PI*0.1);

float B=  (sin(thy) - C*cos(thy)) / C;

unitNormal = normalize(unitNormal + B*vec3(0.0, 1.0, 0.0));
*/
vec3 toLightNormal = normalize(toLight);

//float ndot = max(max(dot(unitNormal, toLightNormal) ,dot(-unitNormal, toLightNormal)), 0.4);


float ndot = max(dot(unitNormal, toLightNormal), 0.0);
vec3 diffuse = ndot*lightColor;

vec3 ambient = ambientStrength*lightColor;


vec3 reflectedLight = reflect(-toLightNormal, unitNormal);
float specular = max(0.0,dot(reflectedLight, normalize(toCamera)));
vec3 specularLight = pow(specular, shineDamper)*reflectivity*lightColor;


vec4 leafColor = mix(vec4(0.0, 0.6484, 0.0976, 1.0), vec4(0.8, 0.8, 0.2, 1.0), 1.0*uCoord);

FragColor = vec4(diffuse + ambient + specularLight, 1.0)*leafColor;
//+vec4(specularLight, 1.0);

}
