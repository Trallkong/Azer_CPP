#include "RendererContext.h"
#include "VulkanRendererContext.h"

namespace SimpleVulkanRenderer {

    Scope<RendererContext> RendererContext::Create() {
        return MakeScope<VulkanRendererContext>();
    }
}
