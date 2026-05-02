#pragma once
#include<iostream>
#include<glm.hpp>
#include<vec3.hpp>
#include<gtc/matrix_transform.hpp>
#include<gtx/rotate_vector.hpp>


class Camera {
private:
	glm::vec3 position;
	glm::vec3 xaxis;
	glm::vec3 yaxis;
	glm::vec3 zaxis;

	float NEAR_PLANE = 0.1f;
	float FAR_PLANE = 2000.0f;
	float WIDTH = 0.105f;
	float HEIGHT = 0.0591f;
	float MOVE_DISTANCE = 5.0f;

	mutable glm::mat4 viewMatrix;
	mutable glm::mat4 invViewMatrix;

	glm::mat4 projectionMatrix{
		glm::vec4(2.0*NEAR_PLANE / WIDTH , 0.0f, 0.0f, 0.0f),
		glm::vec4(0.0f , 2.0*NEAR_PLANE / HEIGHT, 0.0f, 0.0f),
		glm::vec4(0.0f, 0.0f, -(FAR_PLANE + NEAR_PLANE) / (FAR_PLANE - NEAR_PLANE) , -1.0f),
		glm::vec4(0.0f, 0.0f,  -(2.0*NEAR_PLANE*FAR_PLANE) / (FAR_PLANE - NEAR_PLANE ) , 0.0f)
	};

	glm::mat4 invProjectionMatrix = glm::inverse(projectionMatrix);

public:
	Camera(const glm::vec3& pos) {
		this->position = pos;
		this->xaxis = glm::vec3(1, 0, 0);
		this->yaxis = glm::vec3(0, 1, 0);
		this->zaxis = glm::vec3(0, 0, 1);
	}

	void rotateAboutCamX(float degrees) {
		auto th = glm::radians(degrees);
		glm::vec3 yn = this->yaxis * glm::cos(th)
			+ this->zaxis * glm::sin(th);

		glm::vec3 zn = glm::cross(this->xaxis, yn);

		this->yaxis = glm::normalize(yn);
		this->zaxis = glm::normalize(zn);
	}

	void rotateAboutGlY(float degrees) {
		auto th = glm::radians(degrees);
		glm::vec3 xn = glm::vec3(this->xaxis[0] * glm::cos(th) + this->xaxis[2] * glm::sin(th),
			this->xaxis[1],
			this->xaxis[2] * glm::cos(th) - this->xaxis[0] * glm::sin(th));

		glm::vec3 yn = glm::vec3(this->yaxis[0] * glm::cos(th) + this->yaxis[2] * glm::sin(th),
			this->yaxis[1],
			this->yaxis[2] * glm::cos(th) - this->yaxis[0] * glm::sin(th));
		glm::vec3 zn = glm::cross(xn, yn);

		this->xaxis = glm::normalize(xn);
		this->yaxis = glm::normalize(yn);
		this->zaxis = glm::normalize(zn);



	}

	void handleInput(GLFWwindow* window) {
		int rx = 0;
		int ry = 0;
		if (glfwGetKey(window, GLFW_KEY_KP_8) == GLFW_PRESS) rx--;
		if (glfwGetKey(window, GLFW_KEY_KP_2) == GLFW_PRESS) rx++;
		if (glfwGetKey(window, GLFW_KEY_KP_4) == GLFW_PRESS) ry++;
		if (glfwGetKey(window, GLFW_KEY_KP_6) == GLFW_PRESS) ry--;
		

		if (rx != 0) this->rotateAboutCamX(rx*1.0f);
		else if (ry != 0) this->rotateAboutGlY(ry*1.0f);
	

		int zz = 0;
		int xx = 0;
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) zz--;
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) zz++;
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) xx--;
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) xx++;
		this->move(MOVE_DISTANCE, zz, xx);
	
	}
	void move(float d, float zdir , float xdir) {
			this->position += zdir*d*this->zaxis;
			this->position += xdir*d*this->xaxis;
	}

	const glm::mat4 getViewMatrix() const {
		viewMatrix = glm::mat4(
			glm::vec4(this->xaxis[0], this->yaxis[0], this->zaxis[0], 0.0f),  // Column 0
			glm::vec4(this->xaxis[1], this->yaxis[1], this->zaxis[1], 0.0f),  // Column 1
			glm::vec4(this->xaxis[2], this->yaxis[2], this->zaxis[2], 0.0f),  // Column 2
			glm::vec4(-1.0f*glm::dot(this->xaxis , this->position), -1.0f*glm::dot(this->yaxis, this->position), -1.0f*glm::dot(this->zaxis, this->position), 1.0f)  // Column 3 
		);

		return viewMatrix;
	}

	const glm::mat4 getInvViewMatrix() const {
		invViewMatrix = glm::inverse(viewMatrix);
		return invViewMatrix;
	}

	const glm::mat4& getProjectionMatrix() const {
		return this->projectionMatrix;
	}

	const glm::mat4& getInvProjectionMatrix() const {
		return this->invProjectionMatrix;
	}



	void printStats() {
		std::cout<<glm::dot(this->xaxis, this->yaxis)<<"\n";
		std::cout << glm::dot(this->yaxis, this->zaxis) << "\n";
		std::cout << glm::dot(this->xaxis, this->zaxis) << "\n";
	}

	const glm::vec3& getPosition() const {
		return this->position;
	}





};