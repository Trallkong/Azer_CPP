#include "VulkanVertexBuffer.h"

#include "VulkanRendererContext.h"

namespace Azer {

    VulkanVertexBuffer::VulkanVertexBuffer(void *data, const uint32_t size)
        : m_Size(size)
    {
        vk::BufferCreateInfo bufferCreateInfo{};
        bufferCreateInfo.queueFamilyIndexCount = 1;
        const uint32_t familyIndex = VulkanRendererContext::Get().GetQueueFamilyIndex();
        bufferCreateInfo.pQueueFamilyIndices = &familyIndex;
        bufferCreateInfo.size = size;
        bufferCreateInfo.usage = vk::BufferUsageFlagBits::eVertexBuffer;
        bufferCreateInfo.sharingMode = vk::SharingMode::eExclusive;

        const auto& device = VulkanRendererContext::Get().GetDevice();

        m_Buffer = device.createBuffer(bufferCreateInfo);

        const vk::MemoryRequirements memoryRequirements = device.getBufferMemoryRequirements(m_Buffer);

        vk::MemoryAllocateInfo memoryAllocateInfo{};
        memoryAllocateInfo.allocationSize = memoryRequirements.size;
        memoryAllocateInfo.memoryTypeIndex = FindMemoryType(
            VulkanRendererContext::Get().GetPhysicalDevice(),
            memoryRequirements.memoryTypeBits,
            vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent
        );

        m_Memory = device.allocateMemory(memoryAllocateInfo);

        void* addr = device.mapMemory(m_Memory, 0, size);
        std::memcpy(addr, data, size);
        device.unmapMemory(m_Memory);

        device.bindBufferMemory(m_Buffer, m_Memory, 0);
    }

    VulkanVertexBuffer::~VulkanVertexBuffer() {
        const auto& device = VulkanRendererContext::Get().GetDevice();
        device.waitIdle();

        if (m_Buffer) device.destroyBuffer(m_Buffer);
        if (m_Memory) device.freeMemory(m_Memory);
    }

    uint32_t VulkanVertexBuffer::FindMemoryType(vk::PhysicalDevice physicalDevice, uint32_t typeFilter,
        vk::MemoryPropertyFlags properties) {

        vk::PhysicalDeviceMemoryProperties memProperties = physicalDevice.getMemoryProperties();

        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++) {
            // 1. 检查该 Buffer 是否支持第 i 种内存类型
            bool typeSupported = (typeFilter & (1 << i)) != 0;
            // 2. 检查该内存类型是否包含我们需要的所有属性
            bool propsMatch = (memProperties.memoryTypes[i].propertyFlags & properties) == properties;

            if (typeSupported && propsMatch) {
                return i;
            }
        }

        throw std::runtime_error("failed to find suitable memory type!");
    }

    VulkanIndexBuffer::VulkanIndexBuffer(const std::vector<uint32_t> &data) {
    }

    VulkanIndexBuffer::~VulkanIndexBuffer() {
    }
}
