#pragma once
#include "Camera.h"
#include <vector>
#include "shaderParser.h"
#include<gtc/type_ptr.hpp>
#include<glm.hpp>

class Grid2D {
private :
	float scale;
	float positions[20] = { -0.5f, 0.0f, 0.5f,0.0f, 0.0f,
						  0.5f, 0.0f, 0.5f,1.0f, 0.0f,
						  0.5f, 0.0f, -0.5f,1.0f, 1.0f,
						  -0.5f, 0.0f, -0.5f,0.0f, 1.0f
						};
	unsigned int indices[6] = {
		0,1,2,
		2,3,0
	};

	unsigned int vao;
	unsigned int vbo;
	unsigned int ebo;

	unsigned int prog;

	int vwp;
	int prp;
	int ss;
	int cposUniform;
	int tileCountUniform;
	



public:
	Grid2D(float scale_ ,const std::string& shaderName) {
		this->scale = scale_;
		this->prog = ShaderParser::getProgram("Grid2D.shader");
		glUseProgram(prog);

		vwp = glGetUniformLocation(prog, "view");
		prp = glGetUniformLocation(prog, "projection");
		ss = glGetUniformLocation(prog, "scale");
		cposUniform = glGetUniformLocation(prog, "camPos");
		tileCountUniform = glGetUniformLocation(prog, "tileCount");
		glUseProgram(0);



		glGenVertexArrays(1, &vao);
		glBindVertexArray(vao);
		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, sizeof(positions), positions, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(1);

		glGenBuffers(1, &ebo);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);


	}

	void draw(const Camera& cam  ) {
		auto pos = cam.getPosition();
		/*int i =(int)floor(pos.x / (this->scale));
		int j = (int)floor(pos.z / (this->scale));
		std::vector<float> centres;

		for (int x = i - 100; x <= i + 100; x++) {
			for (int y = j - 100; y <= j + 100; y++) {
				centres.push_back((x*1.0f + 0.5f)*this->scale);
				centres.push_back(0.0f);
				centres.push_back((y*1.0f + 0.5f)*this->scale);

			}
		}*/
		glUseProgram(prog);

		glUniformMatrix4fv(vwp, 1, GL_FALSE, &cam.getViewMatrix()[0][0]);
		glUniformMatrix4fv(prp, 1, GL_FALSE, &cam.getProjectionMatrix()[0][0]);
		glUniform1f(ss, this->scale);
		glUniform1i(tileCountUniform , 101);
		glUniform3fv(cposUniform, 1,glm::value_ptr(pos));

		glBindVertexArray(vao);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);


		glDrawElementsInstanced(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0, 101*101);

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
		glUseProgram(0);





	}


};



class Cube {
private:
	float positions[48] = {
		// Front Face (Z = 10.0f)
		100.0f,  200.0f,  -1.0f,  1.0f, 0.0f, 0.0f, // 0: Front Top Right
		100.0f,  0.0f,  -1.0f,  0.0f, 1.0f, 0.0f, // 1: Front Bottom Right
		-100.0f, 0.0f,  -1.0f,  0.0f, 0.0f, 1.0f, // 2: Front Bottom Left
		-100.0f,  200.0f,  -1.0f,  1.0f, 1.0f, 0.0f, // 3: Front Top Left

													 // Back Face (Z = -10.0f)
													 100.0f,  200.0f, -201.0f,  1.0f, 0.0f, 1.0f, // 4: Back Top Right
													 100.0f, 0.0f, -201.0f,  0.0f, 1.0f, 1.0f, // 5: Back Bottom Right
													 -100.0f, 0.0f, -201.0f,  1.0f, 0.5f, 0.0f, // 6: Back Bottom Left
													 -100.0f,  200.0f, -201.0f,  0.5f, 1.0f, 0.5f  // 7: Back Top Left
	};

	// 2 triangles forming 1 quad
	unsigned int indices[36] = {
		// Front Face
		0, 3, 2,  2, 1, 0,
		// Back Face
		4, 5, 6,  6, 7, 4,
		// Left Face
		3, 7, 6,  6, 2, 3,
		// Right Face
		0, 1, 5,  5, 4, 0,
		// Top Face
		0, 4, 7,  7, 3, 0,
		// Bottom Face
		1, 2, 6,  6, 5, 1
	};


	unsigned int vbo;
	unsigned int ebo;
	unsigned int vao;
	unsigned int prog;
	int vwp;
	int prp;

public:
	Cube() {

		this->prog = ShaderParser::getProgram("shader1.shader");
		glUseProgram(prog);
		vwp = glGetUniformLocation(prog, "view");
		prp = glGetUniformLocation(prog, "projection");
		glUseProgram(0);


		glGenVertexArrays(1, &vao);

		glGenBuffers(1, &vbo);
		glGenBuffers(1, &ebo);

		glBindVertexArray(vao);

		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, 48 * sizeof(float), positions, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);




		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(1);
		glBindVertexArray(0);


		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

	
	}


	void draw(const Camera& cam) {
		glUseProgram(prog);

		glUniformMatrix4fv(vwp, 1, GL_FALSE, &cam.getViewMatrix()[0][0]);
		glUniformMatrix4fv(prp, 1, GL_FALSE, &cam.getProjectionMatrix()[0][0]);

		glBindVertexArray(vao);
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);
		glUseProgram(0);


	}
};