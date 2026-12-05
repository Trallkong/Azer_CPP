#include "Application.h"

#include <print>
#include <GLFW/glfw3.h>

#include "GLFW_EventBridge.h"
#include "Renderer.h"

namespace SimpleVulkanRenderer {

    Application* Application::s_Instance = nullptr;

    Application::Application() {

        s_Instance = this;

        WindowAttributes window_attributes{};
        m_Window = MakeScope<Window>(window_attributes);

        GlfwEventBridge::Attach(static_cast<GLFWwindow*>(m_Window->GetWindowHandle()), m_EventBus);

        m_RendererContext = RendererContext::Create();

        Renderer::Init();

        m_EventBus.Subscribe<WindowClose>([this](const WindowClose& e) {
            m_IsRunning = false;
            return false;
        });

        float vertices[] = {
            -0.5f, -0.5f, 0.0f,
            0.5f, -0.5f, 0.0f,
            0.0f, 0.5f, 0.0f,
        };

        m_VertexBuffer = VertexBuffer::Create(vertices, sizeof(vertices));

        m_Shader = Shader::Create("test shader", "");
    }

    Application::~Application() {

        m_VertexBuffer.reset();
        m_Shader.reset();
        Renderer::Shutdown();

        m_RendererContext.reset();
        m_Window.reset();
    }

    void Application::Run() {
        while (m_IsRunning) {
            glfwPollEvents();

            m_EventBus.InspectQueue([](const Event& e) {
               e.visit(Overloaded{
                   [](const MouseButton& mb) { std::println("Mouse btn: {}", mb.button); },
                    [](const auto&) {}
               });
            });

            m_EventBus.DispatchAll();

            Renderer::BeginFrame({ 0.0f, 0.0f, 0.0f, 0.f });

            RendererCommand::SetShader(m_Shader);
            RendererCommand::Draw(m_VertexBuffer);

            Renderer::EndFrame();
        }
    }
}
