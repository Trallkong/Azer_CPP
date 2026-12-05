#pragma once

#include <vector>

#include "../base/Base.h"

namespace SimpleVulkanRenderer {

    class VertexBuffer
    {
    public:
        virtual ~VertexBuffer() = default;

        static Ref<VertexBuffer> Create(void* data, uint32_t size);
    };

    class IndexBuffer
    {
    public:
        virtual ~IndexBuffer() = default;

        static Ref<IndexBuffer> Create(const std::vector<uint32_t>& data);
    };
}