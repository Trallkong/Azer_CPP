#include "RendererAPI.h"

#include "RendererCommand.h"
#include "VulkanRendererAPI.h"

namespace SimpleVulkanRenderer {

    Scope<RendererAPI> RendererCommand::s_RendererAPI = nullptr;

    GraphicsAPI RendererAPI::s_API = GraphicsAPI::Vulkan;

    Scope<RendererAPI> RendererAPI::Create() {
        return MakeScope<VulkanRendererAPI>();
    }
}
