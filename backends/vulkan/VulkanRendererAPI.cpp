#include "VulkanRendererAPI.h"

#include "VulkanRendererCommand.h"
#include "VulkanRendererContext.h"
#include "VulkanShader.h"
#include "VulkanVertexBuffer.h"

namespace SimpleVulkanRenderer {

    void VulkanRendererAPI::Init() {
        const auto& context = VulkanRendererContext::Get();

        vk::FenceCreateInfo fenceCreateInfo{};
        fenceCreateInfo.flags = vk::FenceCreateFlagBits::eSignaled;

        constexpr vk::SemaphoreCreateInfo semaphoreCreateInfo{};

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
        {
            m_Fences[i] = context.GetDevice().createFence(fenceCreateInfo);
            m_AcquireSemaphores[i] = context.GetDevice().createSemaphore(semaphoreCreateInfo);
            m_RenderSemaphores[i] = context.GetDevice().createSemaphore(semaphoreCreateInfo);
        }
    }

    void VulkanRendererAPI::Shutdown() {
        const auto& context = VulkanRendererContext::Get();

        context.GetDevice().waitIdle();

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
        {
            context.GetDevice().destroyFence(m_Fences[i]);
            context.GetDevice().destroySemaphore(m_AcquireSemaphores[i]);
            context.GetDevice().destroySemaphore(m_RenderSemaphores[i]);
        }
    }

    void VulkanRendererAPI::BeginFrame() {
        const auto& context = VulkanRendererContext::Get();

        if (const auto result = context.GetDevice().waitForFences(1, &m_Fences[m_FrameIndex], vk::True, UINT64_MAX); result != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to wait for fence!");
        }

        if (const auto result = context.GetDevice().resetFences(1, &m_Fences[m_FrameIndex]); result != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to reset fence!");
        }

        m_CommandBuffers[m_FrameIndex].clear();

        if (const auto result = context.GetDevice().acquireNextImageKHR(context.GetSwapChain(), UINT64_MAX, m_AcquireSemaphores[m_FrameIndex], {}, &m_ImageIndex); result != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to acquire fence!");
        }

        assert(m_ImageIndex >= 0 && m_ImageIndex < MAX_FRAMES_IN_FLIGHT);

        const auto cmdBuffer = VulkanRendererContext::Get().AcquireCommandBuffer();
        m_CommandBuffers[m_FrameIndex].push_back(cmdBuffer);
        vk::CommandBufferBeginInfo cmdBufferBeginInfo{};
        cmdBufferBeginInfo.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit;
        m_CommandBuffers[m_FrameIndex][0].begin(cmdBufferBeginInfo);
    }

    void VulkanRendererAPI::EndFrame() {
        const auto& context = VulkanRendererContext::Get();

        constexpr vk::PipelineStageFlags waitStages = vk::PipelineStageFlagBits::eColorAttachmentOutput;

        vk::SubmitInfo submitInfo{};
        submitInfo.commandBufferCount = m_CommandBuffers[m_FrameIndex].size();
        submitInfo.pCommandBuffers = m_CommandBuffers[m_FrameIndex].data();
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = &m_AcquireSemaphores[m_FrameIndex];
        submitInfo.pSignalSemaphores = &m_RenderSemaphores[m_FrameIndex];
        submitInfo.pWaitDstStageMask = &waitStages;

        if (const auto result = context.GetGraphicsQueue().submit(1, &submitInfo, m_Fences[m_FrameIndex]); result != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to submit!");
        }

        vk::PresentInfoKHR presentInfo{};
        presentInfo.pWaitSemaphores = &m_RenderSemaphores[m_FrameIndex];
        const std::vector swapChains = { context.GetSwapChain() };
        presentInfo.pSwapchains = swapChains.data();
        presentInfo.pImageIndices = &m_ImageIndex;
        presentInfo.swapchainCount = swapChains.size();
        presentInfo.waitSemaphoreCount = 1;

        if (const auto result = context.GetGraphicsQueue().presentKHR(&presentInfo); result != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to present fence!");
        }

        m_FrameIndex = (m_FrameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
    }

    void VulkanRendererAPI::BeginRenderPass(const glm::vec4 &clearColor) {
        VulkanRendererCommand::BeginRenderPass(clearColor, VulkanRendererContext::Get().GetSwapChainFramebuffer(m_ImageIndex), m_CommandBuffers[m_FrameIndex][0]);
    }

    void VulkanRendererAPI::EndRenderPass() {
        VulkanRendererCommand::EndRenderPass(m_CommandBuffers[m_FrameIndex][0]);
    }

    void VulkanRendererAPI::SetViewport(const uint32_t x, const uint32_t y, const uint32_t width, const uint32_t height) {
        vk::Viewport viewport;
        viewport.x = static_cast<float>(x);
        viewport.y = static_cast<float>(y);
        viewport.width = static_cast<float>(width);
        viewport.height = static_cast<float>(height);

        vk::Rect2D rect;
        rect.offset.x = static_cast<int32_t>(x);
        rect.offset.y = static_cast<int32_t>(y);
        rect.extent.width = width;
        rect.extent.height = height;

        const auto& cmdBuffer = m_CommandBuffers[m_FrameIndex][0];
        cmdBuffer.setViewport(0, 1, &viewport);
        cmdBuffer.setScissor(0, 1, &rect);
    }

    void VulkanRendererAPI::Draw(const Ref<VertexBuffer>& vertexBuffer) {
        const auto& cmdBuffer = m_CommandBuffers[m_FrameIndex][0];
        const auto vulkanVertexBuffer = dynamic_cast<VulkanVertexBuffer*>(vertexBuffer.get());

        constexpr vk::DeviceSize offset = 0;
        cmdBuffer.bindVertexBuffers(0, 1, &vulkanVertexBuffer->GetBuffer(), &offset);
    }

    void VulkanRendererAPI::DrawIndexed(const Ref<VertexBuffer> &vertexBuffer, const Ref<IndexBuffer> &indexBuffer) {

    }

    void VulkanRendererAPI::SetShader(const Ref<Shader> &shader) {
        const auto& cmdBuffer = m_CommandBuffers[m_FrameIndex][0];
        auto vksd = dynamic_cast<VulkanShader*>(shader.get());
        cmdBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, vksd->GetPipeline());
    }
}
