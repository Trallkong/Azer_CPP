#include "../../include/Azer/renderer/Shader.h"

#include "VulkanShader.h"

namespace Azer {

    Ref<Shader> Shader::Create(const std::string &name, const std::string &shaderPath) {
        return MakeRef<VulkanShader>(name, shaderPath);
    }
}
