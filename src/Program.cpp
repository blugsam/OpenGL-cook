#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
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
	{ glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3( 0.5f,  0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 1.0f) },

	{ glm::vec3(-0.5f, -0.5f, 0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3( 0.5f, -0.5f, 0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3( 0.5f,  0.5f, 0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 1.0f) },
	{ glm::vec3(-0.5f,  0.5f, 0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 1.0f) },

	{ glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 1.0f) },

	{ glm::vec3(0.5f, -0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3(0.5f, -0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3(0.5f,  0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(0.5f,  0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 1.0f) },

	{ glm::vec3(-0.5f,  0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3( 0.5f,  0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3( 0.5f,  0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 1.0f) },
	{ glm::vec3(-0.5f,  0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 1.0f) },

	{ glm::vec3(-0.5f, -0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 0.0f) },
	{ glm::vec3( 0.5f, -0.5f, -0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 0.0f) },
	{ glm::vec3( 0.5f, -0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(0.0f, 1.0f) },
	{ glm::vec3(-0.5f, -0.5f,  0.5f), glm::vec3(1, 1, 1), glm::vec2(1.0f, 1.0f) },
};

// sizeof(trinagles) = 36 * 4 = 144 bytes
static const Triangle triangles[12] = {
	{0, 1, 2},		{2, 3, 0},			// front
	{4, 5, 6},		{6, 7, 4},			// back
	{8, 9, 10},		{10, 11, 8},		// left
	{12, 13, 14},	{14, 15, 12},		// right
	{16, 17, 18},	{18, 19, 16},		// top
	{20, 21, 22},	{22, 23, 20},		// bottom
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
	//		GLint size,
	//		GLenum type,
	//		GLboolean normalized,
	//		GLsizei stride,
	//		const GLvoid * pointer);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, col));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
	glEnableVertexAttribArray(2);

	Engine::API::Shader shader("Assets/Shaders/vertex.glsl", "Assets/Shaders/fragment.glsl");

	GLuint theTexture;
	glGenTextures(1, &theTexture);
	glBindTexture(GL_TEXTURE_2D, theTexture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	int width, height, nrChannels;
	stbi_set_flip_vertically_on_load(true);
	unsigned char *data = stbi_load("Assets/Textures/-0silo2_p2.png", &width, &height, &nrChannels, 0);
	if (!data)
	{
		std::cout << "ERROR::RESOURCE_MANAGER::TEXTURE::TEXTURE_LOAD_FAIL" << std::endl;
		return -1;
	}
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);

	GLuint theTexture1;
	glGenTextures(1, &theTexture1);
	glBindTexture(GL_TEXTURE_2D, theTexture1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	stbi_set_flip_vertically_on_load(true);
	data = stbi_load("Assets/Textures/dg-classic-black-rectangular.png", &width, &height, &nrChannels, 0);
	if (!data)
	{
		std::cout << "ERROR::RESOURCE_MANAGER::TEXTURE::TEXTURE_LOAD_FAIL" << std::endl;
		return -1;
	}
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);

	shader.Use();
	shader.SetInt("theTexture", 0);
	shader.SetInt("theTexture1", 1);

	glEnable(GL_DEPTH_TEST);

	while (Engine::Backend::IsWindowOpen())
	{
		Engine::Backend::BeginFrame();

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, theTexture);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, theTexture1);

		// activate shader program object
		shader.Use();
		glBindVertexArray(vertexArrayObject);
		glDrawElements(GL_TRIANGLES, 12 * 3, GL_UNSIGNED_INT, 0);

		glm::mat4 transform = glm::mat4(1.0f);
		transform = glm::scale(transform, glm::vec3(0.75, 0.75, 0.75));
		transform = glm::rotate(transform, float(Engine::Backend::GetTime()), glm::vec3(0.5, 1.0, 0.0));
		shader.SetMatrix4("transform", transform);

		Engine::Backend::EndFrame();
	}
	
	Engine::Backend::OnDestroy();
}
