#pragma once
#include "Base.h"
#include "glfw3.h"

namespace Azer {

    class RendererContext
    {
    public:
        virtual ~RendererContext() = default;

        static Scope<RendererContext> Create();
    };
}