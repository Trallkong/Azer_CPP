#include "VulkanRendererAPI.h"

#include "Application.h"
#include "VulkanRendererCommand.h"
#include "VulkanRendererContext.h"
#include "VulkanShader.h"
#include "VulkanVertexBuffer.h"

namespace Azer {

    void VulkanRendererAPI::Init() {
        const auto& context = VulkanRendererContext::Get();

        vk::FenceCreateInfo fenceCreateInfo{};
        fenceCreateInfo.flags = vk::FenceCreateFlagBits::eSignaled;

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
        {
            m_Fences[i] = context.GetDevice().createFence(fenceCreateInfo);
            m_AcquireSemaphores[i] = context.GetDevice().createSemaphore({});
            m_CommandBuffers[i] = context.AcquireCommandBuffer();
        }

        for (int i = 0; i < context.GetSwapChainImageCount(); i++) {
            m_RenderSemaphores.push_back(context.GetDevice().createSemaphore({}));
        }

        Application::Get()->GetEventBus().Subscribe<WindowResize>([](const WindowResize& e) {
            VulkanRendererContext::Get().RecreateSwapChain();
            return false;
        });
    }

    void VulkanRendererAPI::Shutdown() {
        const auto& context = VulkanRendererContext::Get();

        context.GetDevice().waitIdle();

        for (int i = 0; i < MAX_FRAMES_IN_FLIGHT; i++)
        {
            context.GetDevice().destroyFence(m_Fences[i]);
            context.GetDevice().destroySemaphore(m_AcquireSemaphores[i]);
        }

        for (const auto& semaphore : m_RenderSemaphores) {
            if (semaphore) {
                context.GetDevice().destroySemaphore(semaphore);
            }
        }
    }

    void VulkanRendererAPI::BeginFrame() {
        if (m_SwapChainDirty) {
            VulkanRendererContext::Get().RecreateSwapChain();
            m_SwapChainDirty = false;
        }

        const auto& context = VulkanRendererContext::Get();

        if (const auto result = context.GetDevice().waitForFences(1, &m_Fences[m_FrameIndex], vk::True, UINT64_MAX); result != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to wait for fence!");
        }

        const auto result = context.GetDevice().acquireNextImageKHR(context.GetSwapChain(), UINT64_MAX, m_AcquireSemaphores[m_FrameIndex], {}, &m_ImageIndex);
        if (result == vk::Result::eErrorOutOfDateKHR || result == vk::Result::eErrorSurfaceLostKHR) {
            m_SwapChainDirty = true;
            return;
        }
        if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR) {
            throw std::runtime_error("Failed to acquire fence!");
        }

        if (const auto result1 = context.GetDevice().resetFences(1, &m_Fences[m_FrameIndex]); result1 != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to reset fence!");
        }

        m_CommandBuffers[m_FrameIndex].reset();

        vk::CommandBufferBeginInfo cmdBufferBeginInfo{};
        cmdBufferBeginInfo.flags = vk::CommandBufferUsageFlagBits::eOneTimeSubmit;
        m_CommandBuffers[m_FrameIndex].begin(cmdBufferBeginInfo);
    }

    void VulkanRendererAPI::EndFrame() {
        if (m_SwapChainDirty) return;

        const auto& context = VulkanRendererContext::Get();

        constexpr vk::PipelineStageFlags waitStages = vk::PipelineStageFlagBits::eColorAttachmentOutput;

        vk::SubmitInfo submitInfo{};
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &m_CommandBuffers[m_FrameIndex];
        submitInfo.signalSemaphoreCount = 1;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = &m_AcquireSemaphores[m_FrameIndex];
        submitInfo.pSignalSemaphores = &m_RenderSemaphores[m_ImageIndex];
        submitInfo.pWaitDstStageMask = &waitStages;

        if (const auto result = context.GetGraphicsQueue().submit(1, &submitInfo, m_Fences[m_FrameIndex]); result != vk::Result::eSuccess) {
            throw std::runtime_error("Failed to submit!");
        }

        vk::PresentInfoKHR presentInfo{};
        presentInfo.pWaitSemaphores = &m_RenderSemaphores[m_ImageIndex];
        const std::vector swapChains = { context.GetSwapChain() };
        presentInfo.pSwapchains = swapChains.data();
        presentInfo.pImageIndices = &m_ImageIndex;
        presentInfo.swapchainCount = swapChains.size();
        presentInfo.waitSemaphoreCount = 1;

        if (const auto result = context.GetGraphicsQueue().presentKHR(&presentInfo); result != vk::Result::eSuccess) {
            if (result == vk::Result::eSuboptimalKHR || result == vk::Result::eErrorOutOfDateKHR || result == vk::Result::eErrorSurfaceLostKHR) {
                m_SwapChainDirty = true;
                return;
            }
            throw std::runtime_error("Failed to present fence!");
        }

        m_FrameIndex = (m_FrameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
    }

    void VulkanRendererAPI::BeginRenderPass(const glm::vec4 &clearColor) {
        if (m_SwapChainDirty) return;
        VulkanRendererCommand::BeginRenderPass(clearColor, VulkanRendererContext::Get().GetSwapChainFramebuffer(m_ImageIndex), m_CommandBuffers[m_FrameIndex]);
    }

    void VulkanRendererAPI::EndRenderPass() {
        if (m_SwapChainDirty) return;
        VulkanRendererCommand::EndRenderPass(m_CommandBuffers[m_FrameIndex]);
    }

    void VulkanRendererAPI::SetViewport(const uint32_t x, const uint32_t y, const uint32_t width, const uint32_t height) {
        if (m_SwapChainDirty) return;

        vk::Viewport viewport;
        viewport.x = static_cast<float>(x);
        viewport.y = static_cast<float>(y);
        viewport.width = static_cast<float>(width);
        viewport.height = static_cast<float>(height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;

        vk::Rect2D rect;
        rect.offset.x = static_cast<int32_t>(x);
        rect.offset.y = static_cast<int32_t>(y);
        rect.extent.width = width;
        rect.extent.height = height;

        const auto& cmdBuffer = m_CommandBuffers[m_FrameIndex];
        cmdBuffer.setViewport(0, 1, &viewport);
        cmdBuffer.setScissor(0, 1, &rect);
    }

    void VulkanRendererAPI::Draw(const Ref<VertexBuffer>& vertexBuffer) {
        if (m_SwapChainDirty) return;
        const auto& cmdBuffer = m_CommandBuffers[m_FrameIndex];
        const auto vulkanVertexBuffer = dynamic_cast<VulkanVertexBuffer*>(vertexBuffer.get());

        constexpr vk::DeviceSize offset = 0;
        cmdBuffer.bindVertexBuffers(0, 1, &vulkanVertexBuffer->GetBuffer(), &offset);
        cmdBuffer.draw(vulkanVertexBuffer->GetSize(), 1, 0, 0);
    }

    void VulkanRendererAPI::DrawIndexed(const Ref<VertexBuffer> &vertexBuffer, const Ref<IndexBuffer> &indexBuffer) {
        if (m_SwapChainDirty) return;
    }

    void VulkanRendererAPI::SetShader(const Ref<Shader> &shader) {
        if (m_SwapChainDirty) return;
        const auto& cmdBuffer = m_CommandBuffers[m_FrameIndex];
        auto vksd = dynamic_cast<VulkanShader*>(shader.get());
        cmdBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, vksd->GetPipeline());
    }
}
