#pragma once

#include <vulkan/vulkan_handles.hpp>

#include "Base.h"
#include "Event.h"

namespace Azer {

    class Layer
    {
    public:
        virtual ~Layer() = default;

        virtual void OnAttached() {}
        virtual void Enter() {}
        virtual void OnUpdate(float delta) {}
        virtual void OnDraw() {}
        virtual void OnEvent(const Event& event) {}
        virtual void Exit() {}
        virtual void OnDetached() {}
    };
}
