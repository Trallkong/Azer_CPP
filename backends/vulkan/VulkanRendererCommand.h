#pragma once

#include <vulkan/vulkan.hpp>

#include "glm/vec4.hpp"

namespace SimpleVulkanRenderer {

    class VulkanRendererCommand
    {
    public:
        static void BeginRenderPass(
            const glm::vec4& clearColor,
            const vk::Framebuffer& framebuffer,
            const vk::CommandBuffer& cmdBuffer);

        static void EndRenderPass(const vk::CommandBuffer& cmdBuffer);
    };
}
