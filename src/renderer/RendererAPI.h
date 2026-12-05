#pragma once

#include "../../include/Azer/renderer/Shader.h"
#include "../base/Base.h"
#include "VertexBuffer.h"
#include "glm/glm.hpp"

namespace Azer {

    enum class GraphicsAPI { None = 0, OpenGL, Vulkan, DirectX };

    class RendererAPI
    {
    public:
        virtual ~RendererAPI() = default;

        virtual void Init() = 0;
        virtual void Shutdown() = 0;

        // 帧与 RenderPass 控制
        virtual void BeginFrame() = 0;
        virtual void EndFrame() = 0;
        virtual void BeginRenderPass(const glm::vec4& clearColor) = 0;
        virtual void EndRenderPass() = 0;

        // 视口与绘制命令
        virtual void SetViewport(uint32_t x, uint32_t y, uint32_t width, uint32_t height) = 0;
        virtual void Draw(const Ref<VertexBuffer>& vertexBuffer) = 0;
        virtual void DrawIndexed(const Ref<VertexBuffer>& vertexBuffer, const Ref<IndexBuffer>& indexBuffer) = 0;
        virtual void SetShader(const Ref<Shader>& shader) = 0;

        static GraphicsAPI GetAPI() { return s_API; }
        static Scope<RendererAPI> Create();

    private:
        static GraphicsAPI s_API;
    };
}