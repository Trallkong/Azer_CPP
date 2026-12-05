#pragma once
#include "Base.h"
#include "RendererContext.h"
#include "Window.h"
#include "Event.h"
#include "Shader.h"

#include "VertexBuffer.h"

namespace Azer {

    class Application
    {
    public:
        Application();
        ~Application();

        void Run();

        [[nodiscard]] EventBus<>& GetEventBus() { return m_EventBus; }

        static Application* Get() { return s_Instance; }
    private:
        static Application* s_Instance;

        Scope<Window> m_Window;
        Scope<RendererContext> m_RendererContext;

        EventBus<> m_EventBus;

        bool m_IsRunning = true;
        bool m_Minimized = false;

        Ref<VertexBuffer> m_VertexBuffer;
        Ref<Shader> m_Shader;
    };
}
