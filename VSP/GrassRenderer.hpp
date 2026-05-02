#pragma once
#include "Camera.h"
#include <vector>
#include "shaderParser.h"
#include<gtc/type_ptr.hpp>
#include<glm.hpp>

struct GrassBlade {

	float p0X, p0Y, p0Z, height;
	float width, dirx, dirz, hash;
};


class GrassBladeRenderer {

private:
	unsigned int ssbo;
	unsigned int dummyVao;
	unsigned int prog;
	unsigned int vfprog;
	int gridSizeUniform;
	int twUniform;
	int uTimeUniform;
	int vwp;
	int prp;

	int camPosUniform;


	int gridSize;
	int tw;

	int GROUP_SIZE;

public:
	GrassBladeRenderer(int gridSize_ , int tw_) {
		this->gridSize = gridSize_;
		this->tw = tw_;

		GROUP_SIZE = (int)ceil(this->gridSize / 8.0f);

		this->prog = ShaderParser::getProgram("LawnCompute.shader");
		glUseProgram(prog);
		gridSizeUniform = glGetUniformLocation(prog, "gridSize");
		twUniform = glGetUniformLocation(prog, "tw");
		glUseProgram(0);

		this->vfprog = ShaderParser::getProgram("GrassBlade.shader");
		glUseProgram(vfprog);
		vwp = glGetUniformLocation(vfprog, "view");
		prp = glGetUniformLocation(vfprog, "projection");
		camPosUniform = glGetUniformLocation(vfprog, "camPos");
		uTimeUniform = glGetUniformLocation(vfprog, "uTime");
		glUseProgram(0);

		
		glGenVertexArrays(1, &dummyVao);

		glGenBuffers(1, &ssbo);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);

		
		glBufferData(GL_SHADER_STORAGE_BUFFER, gridSize_*gridSize_ * sizeof(GrassBlade), NULL, GL_DYNAMIC_COPY);

		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
	}

	void draw(const Camera& cam) {
		glUseProgram(prog);
		glUniform1i(gridSizeUniform, gridSize);
		glUniform1i(twUniform, tw);
		
		glDispatchCompute(GROUP_SIZE, GROUP_SIZE, 1);
		glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT);
		

		glUseProgram(vfprog);
		glUniformMatrix4fv(vwp, 1, GL_FALSE, &cam.getViewMatrix()[0][0]);
		glUniformMatrix4fv(prp, 1, GL_FALSE, &cam.getProjectionMatrix()[0][0]);
		glUniform3fv(camPosUniform, 1, glm::value_ptr(cam.getPosition()));
		glUniform1f(uTimeUniform, (float)glfwGetTime());
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo); 
		glBindVertexArray(dummyVao);
		//glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		glDrawArraysInstanced(GL_TRIANGLE_STRIP, 0, 8, gridSize*gridSize);
		//glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glBindVertexArray(0);
		glUseProgram(0);

	}


};