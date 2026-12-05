#include "Application.h"

#include <print>
#include <GLFW/glfw3.h>

#include "GLFW_EventBridge.h"
#include "RendererContext.h"
#include "Renderer.h"
#include "LayerStack.h"
#include "VulkanGraphicsPipeline.h"
#include "VertexBuffer.h"


namespace Azer {

    Application* Application::s_Instance = nullptr;

    Application::Application() {

        s_Instance = this;

        m_LayerStack = MakeScope<LayerStack>();

        WindowAttributes window_attributes{};
        m_Window = MakeScope<Window>(window_attributes);

        GlfwEventBridge::Attach(static_cast<GLFWwindow*>(m_Window->GetWindowHandle()), m_EventBus);

        m_RendererContext = RendererContext::Create();

        Renderer::Init();

        m_EventBus.Subscribe<WindowClose>([this](const WindowClose& e) {
            m_IsRunning = false;
            return false;
        });

        m_EventBus.Subscribe<WindowResize>([this](const WindowResize& e) {
            if (e.width <= 0 || e.height <= 0) {
                m_Minimized = true;
            } else {
                m_Minimized = false;
            }
            return false;
        });

        Vertex vertices[] = {
            Vertex { .Position = { -0.5f, -0.5f, 0.0f } },
            Vertex { .Position = {  0.5f, -0.5f, 0.0f } },
            Vertex { .Position = {  0.0f,  0.5f, 0.0f } },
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

            if (!m_Minimized)
            {
                Renderer::BeginFrame({ 0.0f, 0.0f, 0.0f, 0.f });

                RendererCommand::SetShader(m_Shader);
                RendererCommand::SetViewport(0, 0, Window::Get()->GetWindowAttributes().width, Window::Get()->GetWindowAttributes().height);
                RendererCommand::Draw(m_VertexBuffer);

                Renderer::EndFrame();
            }
        }
    }

    void Application::PushLayer(Layer* layer) const {
        layer->OnAttached();
        m_LayerStack->PushLayer(layer);
    }
}
