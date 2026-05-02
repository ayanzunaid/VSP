#pragma once
#include<string>
#include<fstream>
#include <regex>
#include <experimental/filesystem>
#include "glew.h"
#include "glfw3.h"
#include<iostream>
#include <unordered_map>

struct ShaderSource {
	std::string vertexSource;
	std::string fragmentSource;
};







ShaderSource parseShaderSource(std::string & filePath)
{
	std::ifstream shaderSource(filePath);
	std::string line;
	std::string vertexSource = "";
	std::string fragmentSource = "";
	int st = 0;
	while (getline(shaderSource, line)) {
		if (line == "#SPLIT") {
			st = 1;
		}
		else {
			if (st == 1)
				fragmentSource.append(line + "\n");
			else
				vertexSource.append(line + "\n");
		}

	};

	return{ vertexSource,fragmentSource };
}



static unsigned int createShader(unsigned int shaderType, const std::string& source , std::string& fnam) {
	unsigned int id = glCreateShader(shaderType);
	const char* src = source.c_str();
	glShaderSource(id, 1, &src, nullptr);
	glCompileShader(id);

	int result;

	glGetShaderiv(id, GL_COMPILE_STATUS, &result);
	if (result == GL_FALSE) {
		int length;
		glGetShaderiv(id, GL_INFO_LOG_LENGTH, &length);
		char* message = (char*)alloca(length * sizeof(char));
		glGetShaderInfoLog(id, length, &length, message);
		if (shaderType == GL_COMPUTE_SHADER) 
			std::cout << "Failed to compile Compute Shader: "<<fnam<<"\n";
		else
			std::cout << "Failed to compile: " << (shaderType == GL_VERTEX_SHADER ? "vertex shader" : "fragment shader") <<fnam<<"\n";
		std::cout << message << "\n";
		return 0;
	}
	return id;
}

static unsigned int createProgram(ShaderSource& shaderSource , std::string& fnam) {
	unsigned int prog = glCreateProgram();
	if (shaderSource.fragmentSource.length() == 0) {

		unsigned int vs = createShader(GL_COMPUTE_SHADER, shaderSource.vertexSource ,fnam);
		glAttachShader(prog, vs);
		glLinkProgram(prog);
		return prog;
	
	}
	unsigned int vs = createShader(GL_VERTEX_SHADER, shaderSource.vertexSource,fnam);
	unsigned int fs = createShader(GL_FRAGMENT_SHADER, shaderSource.fragmentSource,fnam);
	glAttachShader(prog, vs);
	glAttachShader(prog, fs);
	glLinkProgram(prog);
	return prog;
}



class ShaderParser {

private:
	
	static std::unordered_map<std::string, unsigned int> shaderMap;

public:
	

	static void parse() {
		for (const auto& entry : std::experimental::filesystem::directory_iterator("res")) {
			std::string path = entry.path().string();
			std::string fnam = entry.path().filename().string();
			ShaderSource source = parseShaderSource(path);

				// Example: Compile the shader program
			unsigned int program = createProgram(source , fnam);
			shaderMap[entry.path().filename().string()] = program;
			//std::cout << " Added " << fnam << "\n";
			
		}
	}

	static unsigned int getProgram(std::string shaderFile) {
		return shaderMap[shaderFile];
	}


};

std::unordered_map<std::string, unsigned int> ShaderParser::shaderMap;

