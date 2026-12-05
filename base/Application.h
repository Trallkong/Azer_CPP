#pragma once
#include "Base.h"
#include "RendererContext.h"
#include "Window.h"
#include "Event.h"
#include "Shader.h"

#include "VertexBuffer.h"

namespace SimpleVulkanRenderer {

    class Application
    {
    public:
        Application();
        ~Application();

        void Run();

        static Application* Get() { return s_Instance; }
    private:
        static Application* s_Instance;

        Scope<Window> m_Window;
        Scope<RendererContext> m_RendererContext;

        EventBus<> m_EventBus;

        bool m_IsRunning = true;

        Ref<VertexBuffer> m_VertexBuffer;
        Ref<Shader> m_Shader;
    };
}
