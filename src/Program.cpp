#include <GL/glew.h>
#include <glm/glm.hpp>
#include <iostream>
#include <cstddef>

import Engine.Backend;
import Shader;

struct Vertex
{
	glm::vec3 pos;
	glm::vec3 col;
};

struct Triangle
{
	unsigned int a, b, c;
};

static const Vertex vertices[8] = {
	{ glm::vec3(0,0,0), glm::vec3(1,1,1) }, // 0
	{ glm::vec3(1,0,0), glm::vec3(1,1,1) }, // 1
	{ glm::vec3(1,1,0), glm::vec3(1,1,1) }, // 2
	{ glm::vec3(0,1,0), glm::vec3(1,1,1) }, // 3
	{ glm::vec3(0,0,1), glm::vec3(1,1,1) }, // 4
	{ glm::vec3(1,0,1), glm::vec3(1,1,1) }, // 5
	{ glm::vec3(1,1,1), glm::vec3(1,1,1) }, // 6
	{ glm::vec3(0,1,1), glm::vec3(1,1,1) }, // 7
};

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
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, col));
	glEnableVertexAttribArray(1);

	Engine::API::Shader shader("Assets/Shaders/vertex.glsl", "Assets/Shaders/fragment.glsl");

	while (Engine::Backend::IsWindowOpen())
	{
		Engine::Backend::BeginFrame();

		glClear(GL_COLOR_BUFFER_BIT);

		// activate program object
		shader.Use();

		glBindVertexArray(vertexArrayObject);
		glDrawElements(GL_TRIANGLES, 12 * 3, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);

		Engine::Backend::EndFrame();
	}
	
	Engine::Backend::OnDestroy();
}
