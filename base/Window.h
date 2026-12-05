#pragma once
#include "Base.h"

namespace SimpleVulkanRenderer {

    struct WindowAttributes
    {
        std::string title { "SimpleVulkanRenderer" };
        uint32_t width { 1280 };
        uint32_t height { 720 };
    };

    class Window
    {
    public:
        explicit Window(WindowAttributes attr);
        ~Window();

        [[nodiscard]] const WindowAttributes& GetWindowAttributes() const { return m_WindowAttributes; }
        [[nodiscard]] void* GetWindowHandle() const { return m_WindowHandle; }

        void SetWindowSize(uint32_t width, uint32_t height);

        void* m_WindowHandle;
        WindowAttributes m_WindowAttributes;

        static Window* Get() { return s_Instance; }
    private:
        static Window* s_Instance;
    };
}
