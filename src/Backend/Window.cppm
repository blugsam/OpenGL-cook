module;

#include <GLFW/glfw3.h>

export module Engine.Backend:Window;

namespace Engine::Backend
{
	export class Window
	{
	public:
		int width;
		int height;
		const char* name;
		~Window();
		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;
		GLFWwindow* GetWindowPtr();
		void swapBuffers();
		Window(int width, int height, const char* name);
	private:
		GLFWwindow* windowPtr = nullptr;
	};

	Window::Window(int width, int height, const char* name)
		: width(width), height(height), name(name)
	{
		windowPtr = glfwCreateWindow(width, height, name, nullptr, nullptr);
	}

	Window::~Window()
	{
		glfwDestroyWindow(windowPtr);
	}

	GLFWwindow* Window::GetWindowPtr()
	{
		return windowPtr;
	}

	void Window::swapBuffers()
	{
		glfwSwapBuffers(windowPtr);
	}
}