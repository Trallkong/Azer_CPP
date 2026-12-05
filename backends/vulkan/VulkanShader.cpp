#include "VulkanShader.h"

namespace SimpleVulkanRenderer {

    VulkanShader::VulkanShader(const std::string &name, const std::string &shaderPath) {
        m_GraphicsPipeline = MakeScope<VulkanGraphicsPipeline>();
    }

    VulkanShader::~VulkanShader() {
        m_GraphicsPipeline.reset();
    }
}
