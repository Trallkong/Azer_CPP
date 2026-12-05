#pragma once
#include "../base/Base.h"
#include "glfw3.h"

namespace SimpleVulkanRenderer {

    class RendererContext
    {
    public:
        virtual ~RendererContext() = default;

        static Scope<RendererContext> Create();
    };
}