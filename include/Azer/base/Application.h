#pragma once

#include "Base.h"
#include "Window.h"
#include "Event.h"
#include "Shader.h"

namespace Azer {

    class Layer;
    class RendererContext;
    class LayerStack;
    class VertexBuffer;

    class Application
    {
    public:
        Application();
        virtual ~Application();

        void Run();

        void PushLayer(Layer* layer) const;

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

        Scope<LayerStack> m_LayerStack;
    };

    Application* CreateApplication();
}
