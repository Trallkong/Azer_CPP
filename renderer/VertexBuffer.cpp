#include "VertexBuffer.h"

#include "VulkanVertexBuffer.h"

namespace SimpleVulkanRenderer {

    Ref<VertexBuffer> VertexBuffer::Create(void *data, uint32_t size) {
        return MakeRef<VulkanVertexBuffer>(data, size);
    }

    Ref<IndexBuffer> IndexBuffer::Create(const std::vector<uint32_t>& data) {
        return MakeRef<VulkanIndexBuffer>(data);
    }
}
