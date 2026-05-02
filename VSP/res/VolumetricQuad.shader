#version 430 core

uniform mat4 invProj; 
uniform mat4 invView;
uniform vec3 camPos;

out vec3 worldRayDir;


void main() {
	// 1. Generate full-screen triangle vertices in NDC:
	// Vertex 0: (-1, -1), Vertex 1: (3, -1), Vertex 2: (-1, 3)
	float x = -1.0 + float((gl_VertexID & 1) << 2);
	float y = -1.0 + float((gl_VertexID & 2) << 1);
	vec4 clipPos = vec4(x, y, 0.0, 1.0);

	// 2. Transform from Clip Space to View Space
	vec4 viewPos = invProj * clipPos;
	viewPos /= viewPos.w; // Perspective division

						  // 3. Transform from View Space to World Space
						  // We treat the camera as origin (0,0,0) in View Space
						  // Direction = WorldPos of vertex - WorldPos of camera
	vec4 worldPos = invView * viewPos;
	

	worldRayDir = worldPos.xyz - camPos.xyz;

	gl_Position = clipPos;
}


#SPLIT



#version 430 core
/*
NOTE THAT Earth/Atmosphere specific values : center , planetRadius, Atm Radius must be in Atm UNits !!
i.e in Km.

*/
in vec3 worldRayDir;

uniform mat4 invProj;
uniform vec3 camPos;
uniform vec3 sphereCenter;
uniform vec3 sunDir;
uniform float planetRadius;
uniform float atmosphereRadius;
uniform sampler2D  sceneColor;
uniform sampler2D  sceneDepth;
uniform vec2 screenRes;

const vec3 betaRayleigh = vec3(3.8e-6, 13.5e-6, 33.1e-6)*0.9;
//const vec3 betaRayleigh = vec3(6.55e-6, 17.3e-6, 23.1e-6)*1.0;
const vec3 betaMie = vec3(2e-6)*1;
const float mieG = 0.76;
const float densityFalloff = 8000.0;
const float mieDensityFalloff = 1200.0;
const float hdrToneMapping = 1.0;
const float atmColorStrength = 100.0;

const float worldToAtmUnits = 1;

out vec4 FragColor;

vec2 raySphere(vec3 rayOrigin, vec3 rayDir, vec3 sphereCenter, float radius) {
	vec3 off = rayOrigin - sphereCenter;
	float a = 1;
	float b = 2 * dot(off, rayDir);
	float c = dot(off, off) - radius*radius;

	float d = b*b - 4 * a*c;
	if (d > 0) {
		float s = sqrt(d);
		float dnear = max(0, (-b - s) / (2.0*a));
		float dfar = (-b + s) / (2.0*a);
		if (dfar >= 0) {
			return vec2(dnear, dfar);
		}

	}

	return vec2(-1.0, 0.0);


}

float densityAtPoint(vec3 pp , vec3 planetCenter , float planetRadius , float atmosphereRadius , float densityFalloff ) {
	float hh = (length(pp - planetCenter) - planetRadius);// / (atmosphereRadius - planetRadius);
	return exp(-hh/densityFalloff);// *(1 - hh);
}

float phaseRgh(float mu) {
	return 0.05968 * (1.0 + mu * mu);
}

float phaseMie(float mu , float g) {
	float g2 = g * g;
	return  (3.0 / (8.0 * 3.14159)) * ((1.0 - g2) * (1.0 + mu * mu)) /
		((2.0 + g2) * pow(1.0 + g2 - 2.0 * g * mu, 1.5));

}
float opticalDepth(vec3 ro,vec3 rd,float rayLength , vec3 planetCenter, float planetRadius, float atmosphereRadius, float densityFalloff) {

	vec3 sp = ro;

	float ss = rayLength / 9.0;
	float od = 0;
	for (int i = 0; i < 10; i++) {
		float localDensity = densityAtPoint(sp , planetCenter, planetRadius, atmosphereRadius, densityFalloff);
		od += localDensity*ss;
		sp += ss*rd;
	}

	return od;
}

vec3 totalMie = vec3(0.0);

vec3 calculateLight(vec3 ro , vec3 rd , float rayLength, vec3 sunDir , vec3 planetCenter , float planetRadius , float atmosphereRadius, float densityFalloff, float mieDensityFalloff) {
	vec3 sp = ro;
	float ss = rayLength / (19.0); // 10 -1 ;
	vec3 AccVal = vec3(0.0);

	float viewRayOpticalDepthR = 0.0;
	float viewRayOpticalDepthM = 0.0;

	for (int i = 0; i < 20; i++) {
		vec2 dstSunAtm = raySphere(sp ,sunDir , planetCenter , atmosphereRadius);
		//vec2 dstEarth = raySphere(sp, sunDir, planetCenter, planetRadius);
		float sunRayLength = dstSunAtm.y - dstSunAtm.x;
		//if (dstEarth.x >= -0.3) {
			//sunRayLength = dstEarth.x;
			//continue;
		//}

		float cosTheta = dot(rd, sunDir);
		float phaseR = phaseRgh(cosTheta);

		float phaseM = phaseMie(cosTheta, mieG);

		float sunRayOpticalDepthR = opticalDepth(sp , sunDir , sunRayLength , planetCenter  , planetRadius , atmosphereRadius , densityFalloff);
		//float viewRayOpticalDepth = opticalDepth(sp, -rd , i*ss , planetCenter , planetRadius , atmosphereRadius , densityFalloff);

		float sunRayOpticalDepthM = opticalDepth(sp, sunDir, sunRayLength, planetCenter, planetRadius, atmosphereRadius, mieDensityFalloff);
		//float viewRayOpticalDepthM = opticalDepth(sp, -rd, i*ss, planetCenter, planetRadius, atmosphereRadius, mieDensityFalloff);
		
		float localDensityR = densityAtPoint(sp, planetCenter, planetRadius,  atmosphereRadius, densityFalloff);
		float localDensityM = densityAtPoint(sp, planetCenter, planetRadius, atmosphereRadius, mieDensityFalloff);

		viewRayOpticalDepthR += localDensityR*ss;
		viewRayOpticalDepthM += localDensityM*ss;

		float totODepthR = sunRayOpticalDepthR + viewRayOpticalDepthR;
		float totODepthM = sunRayOpticalDepthM + viewRayOpticalDepthM;

		vec3 transmittance = exp(-(totODepthR*betaRayleigh + totODepthM*(betaMie / 0.9)));

		vec3 scatter = (betaRayleigh*localDensityR*phaseR + betaMie*localDensityM*phaseM);
		AccVal += scatter*transmittance*ss;
		//totalMie += localDensityM * transmittance * ss;
		sp += ss*rd;
	}
	return AccVal;
}

void main() {
	totalMie = vec3(0.0);
	// Normalize interpolated ray for accurate world-space distance ,
	// works in both world / atm units
	vec3 rd = normalize(worldRayDir);
	
	//ADDED: divide by 1000 , to convert to atm , this currently in world units
	vec2 dst = raySphere(camPos*worldToAtmUnits, rd, sphereCenter, atmosphereRadius);
	// Ray Marching Loop
	vec2 uv = gl_FragCoord.xy / screenRes;
	vec2 ndcxy = 2.0 * uv - 1.0;
	float ndcz = 2.0*texture(sceneDepth, uv).r - 1.0;
	vec4 viewSpacePos = invProj*vec4(ndcxy, ndcz, 1.0);

	// viewSpacePos in world units
	viewSpacePos /= viewSpacePos.w;

	// ADDED: divide by 1000  to convert to atm , in world units
	float depthAlongRayDir = length(viewSpacePos.xyz)*worldToAtmUnits;

	// 2. Sample the opaque scene color
	vec4 backgroundColor = texture(sceneColor, uv);


	

	if (dst.x < -0.5) {
		FragColor = backgroundColor;
	}
	else {
		float dstThroughSphere = min(  dst.y - dst.x , max(depthAlongRayDir - dst.x, 0));
		
		//looking at a clipped frag , could be space or hitting ground
		if (texture(sceneDepth, uv).r >= 1.0)
		{
			vec2 dstE = raySphere(camPos*worldToAtmUnits, rd, sphereCenter, planetRadius);

			//hitting ground
			if (dstE.x > -0.5) {
				dstThroughSphere = dstE.x - dst.x;
				backgroundColor = vec4(0.439, 0.329, 0.243, 1.0);
				//backgroundColor = vec4(0.5, 0.5, 0.5, 1.0);
			}
			else 
			{	// through empty space
				dstThroughSphere = dst.y - dst.x;
			}
		}
		float tff = (dstThroughSphere / (2.0*atmosphereRadius));
		// ADDED: camPos in world units
		vec3 sp = camPos*worldToAtmUnits + rd*(dst.x );
		vec3 total = calculateLight(sp, rd, dstThroughSphere,  sunDir, sphereCenter, planetRadius,atmosphereRadius, densityFalloff, mieDensityFalloff);
		
		//float cosTheta = dot(rd, sunDir);

		//float phaseR = phaseRgh(cosTheta);

		//float phaseM = phaseMie(cosTheta, mieG);

		//vec3 atmosphereColor = (betaRayleigh * totalRgh * phaseR + betaMie*totalMie*phaseM) *atmColorStrength;
		vec3 atmosphereColor =  total*atmColorStrength;

		//switch viewTransmittance
		float viewRayOpticalDepth = opticalDepth(sp, rd, dstThroughSphere, sphereCenter, planetRadius, atmosphereRadius, densityFalloff);
		float mieViewRayOpticalDepth = opticalDepth(sp, rd, dstThroughSphere, sphereCenter, planetRadius, atmosphereRadius, mieDensityFalloff);
		vec3 viewTransmittance = exp(-viewRayOpticalDepth * betaRayleigh - mieViewRayOpticalDepth * betaMie);
		//viewTransmittance = max(viewTransmittance, 0.9);
		//atmosphereColor = 1.0 - exp(-atmosphereColor * hdrToneMapping);

		
		vec3 sceneFinal = backgroundColor.rgb*viewTransmittance + atmosphereColor;
		FragColor = vec4(1.0 - exp(-sceneFinal * hdrToneMapping), 1.0);

	}
	

}