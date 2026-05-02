#pragma once
#include "Camera.h"
#include <vector>
#include "shaderParser.h"
#include<gtc/type_ptr.hpp>
#include<glm.hpp>

class VolumetricQuad {
private:
	unsigned int prog;
	unsigned int dummyVao;

	int invViewUniform;
	int invProjUniform;
	int camPosUniform;
	int sphereCenterUniform;
	int atmosphereRadiusUniform;
	int sunDirUniform;
	int planetRadiusUniform;
	int sceneColorUniform;
	int sceneDepthUniform;
	int screenResUniform;
	glm::vec2 screenRes;

public:

	VolumetricQuad(int WIDTH , int HEIGHT) {
		this->prog = ShaderParser::getProgram("VolumetricQuad.shader");
		glUseProgram(prog);
		invViewUniform = glGetUniformLocation(prog, "invView");
		invProjUniform = glGetUniformLocation(prog, "invProj");
		camPosUniform =	 glGetUniformLocation(prog, "camPos");
		sphereCenterUniform = glGetUniformLocation(prog, "sphereCenter");
		atmosphereRadiusUniform = glGetUniformLocation(prog, "atmosphereRadius");
		planetRadiusUniform = glGetUniformLocation(prog, "planetRadius");
		sunDirUniform = glGetUniformLocation(prog, "sunDir");
		sceneColorUniform = glGetUniformLocation(prog, "sceneColor");
		sceneDepthUniform = glGetUniformLocation(prog, "sceneDepth");
		screenResUniform = glGetUniformLocation(prog, "screenRes");
		glUseProgram(0);

		glGenVertexArrays(1, &dummyVao);

		screenRes = glm::vec2(WIDTH , HEIGHT);

	}


	void draw(const Camera& cam, unsigned int colorTex, unsigned int depthTex) {

		glUseProgram(prog);
		glUniformMatrix4fv(invViewUniform, 1, GL_FALSE, &cam.getInvViewMatrix()[0][0]);
		glUniformMatrix4fv(invProjUniform, 1, GL_FALSE, &cam.getInvProjectionMatrix()[0][0]);
		glUniform3fv(camPosUniform, 1, glm::value_ptr(cam.getPosition()));
		glUniform2fv(screenResUniform, 1,glm::value_ptr(screenRes));

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, colorTex);
		glUniform1i(sceneColorUniform, 0);

		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, depthTex);
		glUniform1i(sceneDepthUniform, 1);

		glm::vec3 constantCenter(0.0f, -6400000.0f, 0.0f);
		glUniform3fv(sphereCenterUniform, 1, glm::value_ptr(constantCenter));

		glm::vec3 constantSunDir(0.707f, 0.707f , 0.0f);
		glUniform3fv(sunDirUniform, 1, glm::value_ptr(constantSunDir));
		glUniform1f(atmosphereRadiusUniform, 6480000.0f);
		glUniform1f(planetRadiusUniform, 6400000.0f);

		glBindVertexArray(dummyVao);
		glDisable(GL_DEPTH_TEST);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glDrawArrays(GL_TRIANGLES, 0, 3);
		glDisable(GL_BLEND);
		glEnable(GL_DEPTH_TEST);
		glBindVertexArray(0);
		glUseProgram(0);
	}



};