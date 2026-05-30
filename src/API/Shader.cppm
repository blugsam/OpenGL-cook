module;

#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <fstream>
#include <sstream>

export module Shader;

namespace Engine::API
{
	export class Shader
	{
	public:
		GLuint ShaderProgramID;
		Shader(const char* vertexPath, const char* fragmentPath);
		void Use();
		void SetBool(const std::string& name, bool value) const;
		void SetInt(const std::string& name, int value) const;
		void SetFloat(const std::string& name, float value) const;
		void SetMatrix4(const std::string& name, glm::mat4 value) const;
	};

	export Shader::Shader(const char* vertexPath, const char* fragmentPath)
	{
		std::string vertexCode;
		std::string fragmentCode;
		std::ifstream vShaderFile;
		std::ifstream fShaderFile;

		vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
		fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

		try
		{
			std::cout << "LOADING_SHADER_FROM::'" << vertexPath << "'" << std::endl;
			vShaderFile.open(vertexPath);
			std::cout << "LOADING_SHADER_FROM::'" << fragmentPath << "'" << std::endl;
			fShaderFile.open(fragmentPath);

			std::stringstream vShaderStream, fShaderStream;

			vShaderStream << vShaderFile.rdbuf();
			fShaderStream << fShaderFile.rdbuf();

			vShaderFile.close();
			fShaderFile.close();

			vertexCode = vShaderStream.str();
			fragmentCode = fShaderStream.str();

		}
		catch (std::ifstream::failure e)
		{
			std::cerr << "ERROR::API::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
		}

		const char* vShaderCode = vertexCode.c_str();
		GLuint vertexShaderID = glCreateShader(GL_VERTEX_SHADER);
		glShaderSource(vertexShaderID, 1, &vShaderCode, NULL);
		glCompileShader(vertexShaderID);
		int vertexSuccess;
		char vertexInfoLogBuffer[512];
		glGetShaderiv(vertexShaderID, GL_COMPILE_STATUS, &vertexSuccess);
		if (!vertexSuccess)
		{
			glGetShaderInfoLog(vertexShaderID, 512, NULL, vertexInfoLogBuffer);
			std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << vertexInfoLogBuffer << std::endl;
		}

		const char* fShaderCode = fragmentCode.c_str();
		GLuint fragmentShaderID = glCreateShader(GL_FRAGMENT_SHADER);
		glShaderSource(fragmentShaderID, 1, &fShaderCode, NULL);
		glCompileShader(fragmentShaderID);
		int fragmentSuccess;
		char fragmentInfoLogBuffer[512];
		glGetShaderiv(fragmentShaderID, GL_COMPILE_STATUS, &fragmentSuccess);
		if (!fragmentSuccess)
		{
			glGetShaderInfoLog(fragmentShaderID, 512, NULL, fragmentInfoLogBuffer);
			std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << fragmentInfoLogBuffer << std::endl;
		}

		ShaderProgramID = glCreateProgram();
		glAttachShader(ShaderProgramID, vertexShaderID);
		glAttachShader(ShaderProgramID, fragmentShaderID);
		glLinkProgram(ShaderProgramID);
		int  shaderProgramSuccess;
		char shaderProgramInfoLogBuffer[512];
		glGetProgramiv(ShaderProgramID, GL_LINK_STATUS, &shaderProgramSuccess);
		if (!shaderProgramSuccess)
		{
			glGetProgramInfoLog(ShaderProgramID, 512, NULL, shaderProgramInfoLogBuffer);
			std::cout << "ERROR::SHADER::SHADER_PROGRAM::COMPILATION_FAILED\n" << shaderProgramInfoLogBuffer << std::endl;
		}

		glDeleteShader(vertexShaderID);
		glDeleteShader(fragmentShaderID);
	}

	void Shader::Use()
	{
		glUseProgram(ShaderProgramID);
	}

	void Shader::SetBool(const std::string &name, bool value) const
	{
		glUniform1i(glGetUniformLocation(ShaderProgramID, name.c_str()), (int)value);
	}

	void Shader::SetInt(const std::string &name, int value) const
	{
		glUniform1i(glGetUniformLocation(ShaderProgramID, name.c_str()), (int)value);
	}

	void Shader::SetFloat(const std::string &name, float value) const
	{
		glUniform1f(glGetUniformLocation(ShaderProgramID, name.c_str()), (int)value);
	}

	void Shader::SetMatrix4(const std::string &name, glm::mat4 value) const
	{
		glUniformMatrix4fv(
			glGetUniformLocation(ShaderProgramID, name.c_str()), 1, GL_FALSE, glm::value_ptr(value)
		);
	}
}