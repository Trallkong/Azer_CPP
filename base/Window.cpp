#include "Window.h"


#include <GLFW/glfw3.h>

#include <utility>

#include "Application.h"
#include "Logger.h"

namespace Azer {

    Window* Window::s_Instance = nullptr;

    Window::Window(WindowAttributes attr)
        : m_WindowHandle(nullptr), m_WindowAttributes(std::move(attr))
    {
        s_Instance = this;

        if (!glfwInit())
        {
            Logger::Debug("Failed to initialize GLFW!");
            throw std::runtime_error("Failed to initialize GLFW!");
        }

        if (!glfwVulkanSupported())
        {
            Logger::Debug("vulkan 不可用（glfwVulkanSupported 返回 false）");
            glfwTerminate();
            throw std::runtime_error("Failed to initialize GLFW!");
        }

        // 必须显式告诉 GLFW 不要创建 OpenGL 上下文，否则 surface 无法创建。
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        GLFWwindow* window = glfwCreateWindow(
            static_cast<int>(m_WindowAttributes.width),
            static_cast<int>(m_WindowAttributes.height),
            m_WindowAttributes.title.c_str(), nullptr, nullptr);

        glfwSetWindowUserPointer(window, Application::Get());

        if (!window)
        {
            Logger::Debug("Failed to create GLFW window!");
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window!");
        }

        m_WindowHandle = window;

        Application::Get()->GetEventBus().Subscribe<WindowResize>([this](const WindowResize& e) {
            m_WindowAttributes.width = e.width;
            m_WindowAttributes.height = e.height;
            return false;
        });
    }

    Window::~Window() {
        glfwDestroyWindow(static_cast<GLFWwindow*>(m_WindowHandle));
        glfwTerminate();
    }

    void Window::SetWindowSize(const uint32_t width, const uint32_t height) {
        m_WindowAttributes.width = width;
        m_WindowAttributes.height = height;

        glfwSetWindowSize(static_cast<GLFWwindow*>(m_WindowHandle),
            static_cast<int>(m_WindowAttributes.width),
            static_cast<int>(m_WindowAttributes.height));
    }
}
