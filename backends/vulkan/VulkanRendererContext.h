#pragma once

#define GLFW_INCLUDE_VULKAN

#include <vulkan/vulkan.hpp>
#include <GLFW/glfw3.h>

#include "../../base/Base.h"
#include "../../renderer/RendererContext.h"

namespace Azer {

    class VulkanRendererContext : public RendererContext
    {
    public:
        explicit VulkanRendererContext();

        ~VulkanRendererContext() override;

        VulkanRendererContext(const VulkanRendererContext&) = delete;
        VulkanRendererContext& operator=(const VulkanRendererContext&) = delete;

        [[nodiscard]] vk::PhysicalDevice    GetPhysicalDevice()     const { return m_PhysicalDevice; }
        [[nodiscard]] vk::Device            GetDevice()             const { return m_Device; }
        [[nodiscard]] vk::Queue             GetGraphicsQueue()      const { return m_GraphicsQueue; }
        [[nodiscard]] vk::SwapchainKHR      GetSwapChain()          const { return m_SwapChain; }
        [[nodiscard]] vk::RenderPass        GetDefaultRenderPass()  const { return m_DefaultRenderPass; }
        [[nodiscard]] vk::Framebuffer       GetSwapChainFramebuffer(const uint32_t imageIndex) const { return m_SwapChainFramebuffers[imageIndex]; }
        [[nodiscard]] vk::Image             GetSwapChainImage(const uint32_t imageIndex) const { return m_SwapChainImages[imageIndex]; }
        [[nodiscard]] uint32_t              GetSwapChainImageCount()    const { return m_SwapChainImages.size(); }
        [[nodiscard]] vk::Extent2D          GetSwapChainExtent()        const { return m_SwapChainExtent; }
        [[nodiscard]] uint32_t              GetQueueFamilyIndex()       const { return m_QueueFamilyIndex; }
        [[nodiscard]] vk::CommandPool       GetCommandPool()            const { return m_CommandPool; }

        [[nodiscard]] vk::CommandBuffer AcquireCommandBuffer() const;
        void RecreateSwapChain();

        static VulkanRendererContext& Get() { return *s_Instance; }
    private:
        static bool IsInstanceLayerAvailable(const char* name);

        void CreateInstance();

        void CreateSurface();

        void PickPhysicalDevice();

        void CreateDevice();

        void CreateSwapChain(bool recreate = false);

        void UpdateSwapChainImages();

        void CreateDefaultRenderPass();

        void CreateFramebuffers();

        void CreateCommandPool();

    private:
        static VulkanRendererContext* s_Instance;

        vk::Instance m_Instance;
        vk::PhysicalDevice m_PhysicalDevice;
        uint32_t m_QueueFamilyIndex = 0;
        vk::Device m_Device;
        vk::Queue m_GraphicsQueue;
        vk::SurfaceKHR m_Surface;
        vk::SwapchainKHR m_SwapChain;
        vk::Extent2D m_SwapChainExtent;
        vk::RenderPass m_DefaultRenderPass;
        std::vector<vk::Image> m_SwapChainImages;
        std::vector<vk::ImageView> m_SwapChainImageViews;
        std::vector<vk::Framebuffer> m_SwapChainFramebuffers;
        vk::CommandPool m_CommandPool;
    };
}
