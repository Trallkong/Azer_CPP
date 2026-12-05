#pragma once

#include "RendererAPI.h"
#include <vulkan/vulkan.hpp>

namespace SimpleVulkanRenderer {

    class VulkanRendererAPI : public RendererAPI {
    public:
        void Init() override;

        void Shutdown() override;

        void BeginFrame() override;

        void EndFrame() override;

        void BeginRenderPass(const glm::vec4 &clearColor) override;

        void EndRenderPass() override;

        void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) override;

        void Draw(const Ref<VertexBuffer> &vertexBuffer) override;

        void DrawIndexed(const Ref<VertexBuffer> &vertexBuffer, const Ref<IndexBuffer> &indexBuffer) override;

        void SetShader(const Ref<Shader> &shader) override;

    private:
        static constexpr uint32_t MAX_FRAMES_IN_FLIGHT = 3;

        uint32_t m_ImageIndex = -1;
        uint32_t m_FrameIndex = 0;

        std::array<vk::Fence, MAX_FRAMES_IN_FLIGHT> m_Fences;
        std::array<vk::Semaphore, MAX_FRAMES_IN_FLIGHT> m_AcquireSemaphores;
        std::array<vk::Semaphore, MAX_FRAMES_IN_FLIGHT> m_RenderSemaphores;

        std::array<std::vector<vk::CommandBuffer>, MAX_FRAMES_IN_FLIGHT> m_CommandBuffers;
    };
}