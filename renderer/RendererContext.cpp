#include "RendererContext.h"
#include "VulkanRendererContext.h"

namespace Azer {

    Scope<RendererContext> RendererContext::Create() {
        return MakeScope<VulkanRendererContext>();
    }
}
