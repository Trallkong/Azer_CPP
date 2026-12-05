#pragma once
#include "Base.h"

namespace SimpleVulkanRenderer {

    class Shader
    {
    public:
        virtual ~Shader() = default;

        static Ref<Shader> Create(const std::string& name, const std::string& shaderPath);
    };
}
