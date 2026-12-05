#pragma once

#include <vector>

#include "VertexBuffer.h"
#include <vulkan/vulkan.hpp>

namespace Azer {

    class VulkanVertexBuffer : public VertexBuffer
    {
    public:
        VulkanVertexBuffer(void* data, uint32_t size);

        ~VulkanVertexBuffer() override;

        [[nodiscard]] const vk::Buffer& GetBuffer() const { return m_Buffer; }
        [[nodiscard]] uint32_t GetSize() const { return m_Size; }

    private:
        uint32_t m_Size;
        vk::Buffer m_Buffer;
        vk::DeviceMemory m_Memory;

        static uint32_t FindMemoryType(
            vk::PhysicalDevice physicalDevice,
            uint32_t typeFilter,
            vk::MemoryPropertyFlags properties);
    };

    class VulkanIndexBuffer : public IndexBuffer
    {
    public:
        explicit VulkanIndexBuffer(const std::vector<uint32_t>& data);

        ~VulkanIndexBuffer() override;
    };
}
