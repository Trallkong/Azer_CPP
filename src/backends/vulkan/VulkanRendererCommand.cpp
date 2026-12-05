#include "VulkanRendererCommand.h"

#include "VulkanRendererContext.h"
#include "Window.h"

namespace Azer {

    void VulkanRendererCommand::BeginRenderPass(const glm::vec4& clearColor, const vk::Framebuffer& framebuffer, const vk::CommandBuffer& cmdBuffer) {
        vk::RenderPassBeginInfo renderPassBeginInfo{};
        renderPassBeginInfo.renderPass = VulkanRendererContext::Get().GetDefaultRenderPass();
        renderPassBeginInfo.framebuffer = framebuffer;
        renderPassBeginInfo.renderArea.offset = vk::Offset2D {0, 0};
        renderPassBeginInfo.renderArea.extent = VulkanRendererContext::Get().GetSwapChainExtent();
        renderPassBeginInfo.clearValueCount = 1;
        vk::ClearValue clearValue;
        clearValue.color = vk::ClearColorValue { clearColor.r, clearColor.g, clearColor.b, clearColor.a };
        renderPassBeginInfo.pClearValues = &clearValue;
        cmdBuffer.beginRenderPass(&renderPassBeginInfo, {});
    }

    void VulkanRendererCommand::EndRenderPass(const vk::CommandBuffer& cmdBuffer) {
        cmdBuffer.endRenderPass();
        cmdBuffer.end();
    }
}
