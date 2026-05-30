#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>
#include <cstddef>
#include <stb_image.h>

import Engine.Backend;
import Shader;

struct Vertex
{
	glm::vec3 pos;
	glm::vec3 col;
	glm::vec2 uv;
};

struct Triangle
{
	unsigned int a, b, c;
};

// sizeof(Vertex) * sizeof(vertices) = 24 * 32 = 768 bytes
static const Vertex vertices[24] = {
	{ glm::vec3(0,0,0), glm::vec3(1,1,1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3(1,0,0), glm::vec3(1,1,1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3(1,1,0), glm::vec3(1,1,1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(0,1,0), glm::vec3(1,1,1), glm::vec2(0.0f, 1.0f) },

	{ glm::vec3(0,0,1), glm::vec3(1,1,1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3(1,0,1), glm::vec3(1,1,1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3(1,1,1), glm::vec3(1,1,1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(0,1,1), glm::vec3(1,1,1), glm::vec2(0.0f, 1.0f) },

	{ glm::vec3(0,0,1), glm::vec3(1,1,1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3(0,0,0), glm::vec3(1,1,1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3(0,1,0), glm::vec3(1,1,1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(1,0,1), glm::vec3(1,1,1), glm::vec2(0.0f, 1.0f) },

	{ glm::vec3(1,0,0), glm::vec3(1,1,1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3(1,0,1), glm::vec3(1,1,1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3(1,1,1), glm::vec3(1,1,1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(1,1,0), glm::vec3(1,1,1), glm::vec2(0.0f, 1.0f) },
};

// sizeof(trinagles) = 36 * 4 = 144 bytes
static const Triangle triangles[12] = {

	{0, 1, 2}, {2, 3, 0},
	{5, 4, 7}, {7, 6, 5},
	{0, 4, 5}, {5, 1, 0},
	{3, 2, 6}, {6, 7, 3},
	{4, 0, 3}, {3, 7, 4},
	{1, 5, 6}, {6, 2, 1}
};

int main()
{
	auto backendStatus = Engine::Backend::Init();
	if (!backendStatus)
	{
		std::cerr << "ERROR::BACKEND::INIT_FAIL" << std::endl;
		return -1;
	}

	// create object id's
	GLuint vertexBufferObject, entityBufferObject, vertexArrayObject;
	glGenVertexArrays(1, &vertexArrayObject); // vertex array object (VAO) aka vertex attribute array
	glGenBuffers(1, &vertexBufferObject); // vertex buffer object (VBO)
	glGenBuffers(1, &entityBufferObject); // entity buffer object (EBO)

	// bind id's to actual buffer
	glBindVertexArray(vertexArrayObject);
	glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, entityBufferObject);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(triangles), triangles, GL_STATIC_DRAW);

	// link the buffer object with the attribute array

	//void glVertexAttribPointer(GLuint index,
	//	GLint size,
	//	GLenum type,
	//	GLboolean normalized,
	//	GLsizei stride,
	//	const GLvoid * pointer);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, col));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
	glEnableVertexAttribArray(2);

	Engine::API::Shader shader("Assets/Shaders/vertex.glsl", "Assets/Shaders/fragment.glsl");

	int width, height, nrChannels;
	GLuint texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	unsigned char *data = stbi_load("Assets/Textures/-0silo2_p2.png", &width, &height, &nrChannels, 0);
	if (!data)
	{
		std::cout << "ERROR::RESOURCE_MANAGER::TEXTURE::TEXTURE_LOAD_FAIL" << std::endl;
	}
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);

	while (Engine::Backend::IsWindowOpen())
	{
		Engine::Backend::BeginFrame();

		glClear(GL_COLOR_BUFFER_BIT);

		// activate shader program object
		shader.Use();

		glBindTexture(GL_TEXTURE_2D, texture);
		glBindVertexArray(vertexArrayObject);
		glDrawElements(GL_TRIANGLES, 12 * 3, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);

		Engine::Backend::EndFrame();
	}
	
	Engine::Backend::OnDestroy();
}
