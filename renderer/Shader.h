#pragma once
#include "Base.h"

namespace Azer {

    class Shader
    {
    public:
        virtual ~Shader() = default;

        static Ref<Shader> Create(const std::string& name, const std::string& shaderPath);
    };
}
