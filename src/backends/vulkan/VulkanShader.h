#pragma once

#include "../../../include/Azer/renderer/Shader.h"
#include "VulkanGraphicsPipeline.h"

namespace vk {
    class Pipeline;
}

namespace Azer {

    class VulkanGraphicsPipeline;

    class VulkanShader : public Shader
    {
    public:
        VulkanShader(const std::string& name, const std::string& shaderPath);
        ~VulkanShader() override;

        [[nodiscard]] const vk::Pipeline& GetPipeline() const { return m_GraphicsPipeline->GetPipeline(); }

    private:
        Scope<VulkanGraphicsPipeline> m_GraphicsPipeline;
    };
}
