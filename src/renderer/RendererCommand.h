#pragma once

#include "../base/Base.h"
#include "RendererAPI.h"
#include "../../include/Azer/renderer/Shader.h"

namespace Azer {

    class RendererCommand
    {
    public:
        static void Init() {
            s_RendererAPI = RendererAPI::Create();
            s_RendererAPI->Init();
        }

        static void Shutdown() {
            if (s_RendererAPI) {
                s_RendererAPI->Shutdown();
                s_RendererAPI.reset();
            }
        }

        static void BeginFrame() { s_RendererAPI->BeginFrame(); }
        static void EndFrame() { s_RendererAPI->EndFrame(); }

        static void BeginRenderPass(const glm::vec4& clearColor) {
            s_RendererAPI->BeginRenderPass(clearColor);
        }
        static void EndRenderPass() { s_RendererAPI->EndRenderPass(); }

        static void Draw(const Ref<VertexBuffer>& vbo) {
            s_RendererAPI->Draw(vbo);
        }

        static void DrawIndexed(const Ref<VertexBuffer>& vbo, const Ref<IndexBuffer>& ibo) {
            s_RendererAPI->DrawIndexed(vbo, ibo);
        }

        static void SetShader(const Ref<Shader>& shader) {
            s_RendererAPI->SetShader(shader);
        }

        static void SetViewport(const uint32_t x, const uint32_t y, const uint32_t width, const uint32_t height) {
            s_RendererAPI->SetViewport(x, y, width, height);
        }

    private:
        static Scope<RendererAPI> s_RendererAPI;
    };
}
