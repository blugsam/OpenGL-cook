module;

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <memory>

export module Engine.Backend;

import :Window;

namespace Engine::Backend
{
	static std::unique_ptr<Window> mainWindow;

	export bool Init()
	{
		glfwSetErrorCallback([](int error, const char* description)
		{
			std::cerr << "ERROR::BACKEND_FAIL::GLFW::'" << error << "'" << std::endl;
		});

		auto glfwStatus = glfwInit();
		if (glfwStatus == GLFW_FALSE)
		{
			std::cerr << "ERROR::BACKEND_FAIL::GLFW::GLFWSTATUS_FALSE" << std::endl;
			return 0;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		mainWindow = std::make_unique<Engine::Backend::Window>(800, 600, "some bs");

		glfwMakeContextCurrent(mainWindow->GetWindowPtr());

		auto glewStatus = glewInit();
		if (glewStatus != GLEW_OK)
		{
			std::cerr << "ERROR::BACKEND_FAIL::GLEW::GLEWSTATUS_FALSE" << glewGetErrorString(glewStatus) << std::endl;
			glfwTerminate();
			return 0;
		}

		return 1;
	}

	export void BeginFrame()
	{
		glfwPollEvents();
	}

	export void EndFrame()
	{
		mainWindow->swapBuffers();
	}

	export void OnDestroy()
	{
		mainWindow.reset();
		glfwTerminate();
	}

	export bool IsWindowOpen()
	{
		return !glfwWindowShouldClose(mainWindow->GetWindowPtr());
	}

	export double GetTime()
	{
		return glfwGetTime();
	}
}