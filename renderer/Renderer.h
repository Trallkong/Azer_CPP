#pragma once

#include "RendererCommand.h"

namespace SimpleVulkanRenderer {

    class Renderer
    {
    public:
        static void Init() {
            RendererCommand::Init();
        }

        static void BeginFrame(const glm::vec4& clearColor) {
            RendererCommand::BeginFrame();
            RendererCommand::BeginRenderPass(clearColor);
        }

        static void EndFrame() {
            RendererCommand::EndRenderPass();
            RendererCommand::EndFrame();
        }

        static void Shutdown() {
            RendererCommand::Shutdown();
        }
    };
}
