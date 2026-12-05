#include "Shader.h"

#include "VulkanShader.h"

namespace SimpleVulkanRenderer {

    Ref<Shader> Shader::Create(const std::string &name, const std::string &shaderPath) {
        return MakeRef<VulkanShader>(name, shaderPath);
    }
}
