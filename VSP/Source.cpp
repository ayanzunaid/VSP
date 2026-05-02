#include "glew.h"
#include "glfw3.h"
#include "shaderParser.h"
#include "Camera.h"
#include "Terrain.hpp"
#include "GrassRenderer.hpp"
#include "Atmosphere.hpp"
#include "RenderUtility.hpp"
#include<iostream>
#include <windows.h>




extern "C" {
	// Force NVIDIA high-performance GPU
	_declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;

}

int main(void)
{
	GLFWwindow* window;

	/* Initialize the library */
	if (!glfwInit())
		return -1;


	/* Create a windowed mode window and its OpenGL context */
	window = glfwCreateWindow(1280, 720, "Hello World", NULL, NULL);
	if (!window)
	{
		glfwTerminate();
		return -1;
	}

	/* Make the window's context current */
	glfwMakeContextCurrent(window);
	glfwSwapInterval(1);

	int WIDTH, HEIGHT;
	glfwGetFramebufferSize(window, &WIDTH, &HEIGHT);
	glViewport(0, 0, WIDTH, HEIGHT);

	if (glewInit() != GLEW_OK)
		std::cout << " Error initializing glew..\n";

	std::cout << glGetString(GL_RENDERER) << "\n";


	ShaderParser::parse();

	RenderingFBO fboBuffer(WIDTH , HEIGHT);

	

	Grid2D grid(50.0f , "Grid2D.shader");
	Cube cc;


	Camera cam(glm::vec3(0,2000,0));

	GrassBladeRenderer bladeRenderer(250 ,3);
	
	VolumetricQuad quad(WIDTH , HEIGHT);

	
	


	while (!glfwWindowShouldClose(window))
	{

		cam.handleInput(window);
		glBindFramebuffer(GL_FRAMEBUFFER, fboBuffer.getFBO());
	
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glEnable(GL_DEPTH_TEST);

		//cc.draw(cam);
		grid.draw(cam);
		bladeRenderer.draw(cam);
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		quad.draw(cam,fboBuffer.getColorTexture(),fboBuffer.getDepthTexture());

		

		//glBlitFramebuffer(0, 0, WIDTH, HEIGHT, 0, 0, WIDTH, HEIGHT,
			//GL_COLOR_BUFFER_BIT, GL_NEAREST);
			

		glfwSwapBuffers(window);

		glfwPollEvents();
		
	}

	glfwTerminate();
	return 0;
}