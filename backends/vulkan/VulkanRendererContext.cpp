#include "VulkanRendererContext.h"

#include "Logger.h"

#include <GLFW/glfw3.h>

#include "Window.h"

namespace Azer {

    VulkanRendererContext* VulkanRendererContext::s_Instance = nullptr;

    VulkanRendererContext::VulkanRendererContext() {
        s_Instance = this;

        CreateInstance();
        CreateSurface();
        PickPhysicalDevice();
        CreateDevice();
        CreateSwapChain();
        UpdateSwapChainImages();
        CreateDefaultRenderPass();
        CreateFramebuffers();
        CreateCommandPool();
    }

    VulkanRendererContext::~VulkanRendererContext() {
        m_Device.waitIdle();

        if (m_CommandPool) m_Device.destroyCommandPool(m_CommandPool);

        if (!m_SwapChainFramebuffers.empty()) {
            for (const auto& swapChainFramebuffer : m_SwapChainFramebuffers) {
                m_Device.destroyFramebuffer(swapChainFramebuffer);
            }
        }

        if (m_DefaultRenderPass) m_Device.destroyRenderPass(m_DefaultRenderPass);

        if (!m_SwapChainImageViews.empty()) {
            for (const auto& swapChainImageView : m_SwapChainImageViews) {
                m_Device.destroyImageView(swapChainImageView);
            }
        }

        if (m_SwapChain) m_Device.destroySwapchainKHR(m_SwapChain);

        if (m_Device)   { m_Device.destroy(); }
        if (m_Surface)  { m_Instance.destroySurfaceKHR(m_Surface); }
        if (m_Instance) { m_Instance.destroy(); }

        s_Instance = nullptr;
    }

    vk::CommandBuffer VulkanRendererContext::AcquireCommandBuffer() const {
        VkCommandBufferAllocateInfo cmdBufferAllocateInfo {};
        cmdBufferAllocateInfo.commandBufferCount = 1;
        cmdBufferAllocateInfo.commandPool = m_CommandPool;
        cmdBufferAllocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        cmdBufferAllocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;

        std::vector<VkCommandBuffer> cmdBuffers;
        cmdBuffers.resize(1);
        vkAllocateCommandBuffers(m_Device, &cmdBufferAllocateInfo, cmdBuffers.data());
        return cmdBuffers[0];
    }

    void VulkanRendererContext::RecreateSwapChain() {
        m_Device.waitIdle();

        CreateSwapChain(true);

        UpdateSwapChainImages();

        for (const auto& framebuffer : m_SwapChainFramebuffers) {
            m_Device.destroyFramebuffer(framebuffer);
        }
        m_SwapChainFramebuffers.clear();
        CreateFramebuffers();
    }

    bool VulkanRendererContext::IsInstanceLayerAvailable(const char *name) {
        for (const auto& property : vk::enumerateInstanceLayerProperties())
        {
            if (std::strcmp(property.layerName, name) == 0)
            {
                return true;
            }
        }
        return false;
    }

    void VulkanRendererContext::CreateInstance() {
        // apiVersion 才是"我要用哪个 vulkan 版本"，这里要 1.3。
        constexpr vk::ApplicationInfo appInfo(
            "SimpleVulkanRenderer",
            VK_MAKE_VERSION(1, 0, 0),
            "CustomEngine",
            VK_MAKE_VERSION(1, 0, 0),
            VK_API_VERSION_1_3);

        std::vector<const char*> layers;
        if (IsInstanceLayerAvailable("VK_LAYER_KHRONOS_validation"))
        {
            layers.emplace_back("VK_LAYER_KHRONOS_validation");
        }
        else
        {
            Logger::Debug("Validation layer VK_LAYER_KHRONOS_validation 不可用，跳过");
        }

        uint32_t glfwExtensionCount = 0;
        const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);
        if (glfwExtensions == nullptr)
        {
            throw std::runtime_error("GLFW 报告 vulkan 不可用（无法获取必需的实例扩展）");
        }
        const std::vector<const char*> extensions(glfwExtensions, glfwExtensions + glfwExtensionCount);

        vk::InstanceCreateInfo instanceCreateInfo{};
        instanceCreateInfo.pApplicationInfo = &appInfo;
        instanceCreateInfo.enabledLayerCount = static_cast<uint32_t>(layers.size());
        instanceCreateInfo.ppEnabledLayerNames = layers.data();
        instanceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(extensions.size());
        instanceCreateInfo.ppEnabledExtensionNames = extensions.data();

        m_Instance = vk::createInstance(instanceCreateInfo);
    }

    void VulkanRendererContext::CreateSurface() {
        VkSurfaceKHR surface = VK_NULL_HANDLE;
        if (const VkResult result = glfwCreateWindowSurface(m_Instance, static_cast<GLFWwindow*>(Window::Get()->GetWindowHandle()), nullptr, &surface); result != VK_SUCCESS)
        {
            throw std::runtime_error(std::format(
                "glfwCreateWindowSurface 失败，VkResult = {}", static_cast<int>(result)));
        }
        m_Surface = vk::SurfaceKHR(surface);
    }

    void VulkanRendererContext::PickPhysicalDevice() {
        const std::vector<vk::PhysicalDevice> physicalDevices = m_Instance.enumeratePhysicalDevices();
        if (physicalDevices.empty())
        {
            throw std::runtime_error("没有找到任何 vulkan 物理设备");
        }

        for (const vk::PhysicalDevice& device : physicalDevices)
        {
            const vk::PhysicalDeviceProperties properties = device.getProperties();
            const std::vector<vk::QueueFamilyProperties> queueFamilies = device.getQueueFamilyProperties();

            for (uint32_t i = 0; i < static_cast<uint32_t>(queueFamilies.size()); ++i)
            {
                // queueFlags 是位掩码，不能直接 == eGraphics，必须做按位与。
                const bool supportsGraphics = static_cast<bool>(queueFamilies[i].queueFlags & vk::QueueFlagBits::eGraphics);
                if (!supportsGraphics || queueFamilies[i].queueCount == 0)
                {
                    continue;
                }

                // 同一个队列族必须也能向这个 surface 呈现（surface 已在本函数之前创建）。
                if (device.getSurfaceSupportKHR(i, m_Surface) == VK_FALSE)
                {
                    continue;
                }

                m_PhysicalDevice = device;
                m_QueueFamilyIndex = i;
                Logger::Debug(std::format(
                    "Chosen {} ({}) queue family {}",
                    properties.deviceName.data(),
                    vk::to_string(properties.deviceType),
                    i));
                return;
            }
        }

        throw std::runtime_error("没有找到同时支持图形与呈现的队列族");
    }

    void VulkanRendererContext::CreateDevice() {
        const std::vector<const char*> deviceExtensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };
        for (const char* required : deviceExtensions)
        {
            bool found = false;
            for (const auto& available : m_PhysicalDevice.enumerateDeviceExtensionProperties())
            {
                if (std::strcmp(available.extensionName, required) == 0)
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                throw std::runtime_error(std::format("设备扩展 {} 不可用", required));
            }
        }

        constexpr float queuePriority = 1.0f;
        vk::DeviceQueueCreateInfo queueCreateInfo{};
        queueCreateInfo.queueFamilyIndex = m_QueueFamilyIndex;
        queueCreateInfo.queueCount = 1; // 只申请一个队列，pQueuePriorities 也只指向一个值
        queueCreateInfo.pQueuePriorities = &queuePriority;

        vk::DeviceCreateInfo deviceCreateInfo{};
        deviceCreateInfo.queueCreateInfoCount = 1;
        deviceCreateInfo.pQueueCreateInfos = &queueCreateInfo;
        deviceCreateInfo.enabledExtensionCount = static_cast<uint32_t>(deviceExtensions.size());
        deviceCreateInfo.ppEnabledExtensionNames = deviceExtensions.data();

        m_Device = m_PhysicalDevice.createDevice(deviceCreateInfo);
        m_GraphicsQueue = m_Device.getQueue(m_QueueFamilyIndex, 0);
    }

    void VulkanRendererContext::CreateSwapChain(const bool recreate) {
        int width, height;
        glfwGetFramebufferSize(static_cast<GLFWwindow*>(Window::Get()->GetWindowHandle()), &width, &height);
        if (width <= 0 || height <= 0) {
            return;
        }

        vk::SwapchainCreateInfoKHR createInfo{};
        if (recreate) {
            createInfo.oldSwapchain = m_SwapChain;
        }
        createInfo.presentMode = vk::PresentModeKHR::eFifo;
        createInfo.imageFormat = vk::Format::eR8G8B8A8Unorm;
        createInfo.imageColorSpace = vk::ColorSpaceKHR::eSrgbNonlinear;
        createInfo.imageUsage = vk::ImageUsageFlagBits::eColorAttachment;
        createInfo.compositeAlpha = vk::CompositeAlphaFlagBitsKHR::eOpaque;
        createInfo.surface = m_Surface;

        VkSurfaceCapabilitiesKHR surfaceCapabilities;
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_PhysicalDevice, m_Surface, &surfaceCapabilities);

        createInfo.imageArrayLayers = surfaceCapabilities.maxImageArrayLayers;
        createInfo.imageExtent = surfaceCapabilities.currentExtent;
        createInfo.minImageCount = surfaceCapabilities.minImageCount;

        const auto newSwapChain = m_Device.createSwapchainKHR(createInfo);
        if (recreate) {
            m_Device.waitIdle();
            m_Device.destroySwapchainKHR(m_SwapChain);
            m_SwapChain = newSwapChain;
        } else {
            m_SwapChain = newSwapChain;
        }

        m_SwapChainExtent = surfaceCapabilities.currentExtent;
    }

    void VulkanRendererContext::UpdateSwapChainImages() {
        m_Device.waitIdle();
        for (const auto& imageView : m_SwapChainImageViews) {
            m_Device.destroyImageView(imageView);
        }
        m_SwapChainImageViews.clear();

        m_SwapChainImages = m_Device.getSwapchainImagesKHR(m_SwapChain);

        for (const auto m_SwapChainImage : m_SwapChainImages) {
            vk::ImageViewCreateInfo imageViewCreateInfo{};
            imageViewCreateInfo.image = m_SwapChainImage;
            imageViewCreateInfo.format = vk::Format::eR8G8B8A8Unorm;
            imageViewCreateInfo.subresourceRange.aspectMask = vk::ImageAspectFlagBits::eColor;
            imageViewCreateInfo.subresourceRange.levelCount = 1;
            imageViewCreateInfo.subresourceRange.layerCount = 1;
            imageViewCreateInfo.viewType = vk::ImageViewType::e2D;
            auto imageView = m_Device.createImageView(imageViewCreateInfo);
            m_SwapChainImageViews.push_back(imageView);
        }
    }

    void VulkanRendererContext::CreateDefaultRenderPass() {

        vk::AttachmentDescription attachmentDescription{};
        attachmentDescription.loadOp = vk::AttachmentLoadOp::eClear;
        attachmentDescription.format = vk::Format::eR8G8B8A8Unorm;
        attachmentDescription.initialLayout = vk::ImageLayout::eUndefined;
        attachmentDescription.finalLayout = vk::ImageLayout::ePresentSrcKHR;

        vk::AttachmentReference attachmentReference;
        attachmentReference.attachment = 0;
        attachmentReference.layout = vk::ImageLayout::eColorAttachmentOptimal;

        vk::SubpassDescription subpassDescription{};
        subpassDescription.pipelineBindPoint = vk::PipelineBindPoint::eGraphics;
        subpassDescription.colorAttachmentCount = 1;
        subpassDescription.pColorAttachments = &attachmentReference;

        vk::RenderPassCreateInfo renderPassCreateInfo{};
        renderPassCreateInfo.attachmentCount = 1;
        renderPassCreateInfo.pAttachments = &attachmentDescription;
        renderPassCreateInfo.subpassCount = 1;
        renderPassCreateInfo.pSubpasses = &subpassDescription;

        m_DefaultRenderPass = m_Device.createRenderPass(renderPassCreateInfo);
    }

    void VulkanRendererContext::CreateFramebuffers() {
        for (auto & m_SwapChainImageView : m_SwapChainImageViews) {

            vk::FramebufferCreateInfo framebufferCreateInfo{};
            framebufferCreateInfo.renderPass = m_DefaultRenderPass;
            framebufferCreateInfo.attachmentCount = 1;
            framebufferCreateInfo.pAttachments = &m_SwapChainImageView;

            framebufferCreateInfo.width = m_SwapChainExtent.width;
            framebufferCreateInfo.height = m_SwapChainExtent.height;
            framebufferCreateInfo.layers = 1;

            auto framebuffer = m_Device.createFramebuffer(framebufferCreateInfo);
            m_SwapChainFramebuffers.push_back(framebuffer);
        }
    }

    void VulkanRendererContext::CreateCommandPool() {
        vk::CommandPoolCreateInfo commandPoolCreateInfo{};
        commandPoolCreateInfo.flags = vk::CommandPoolCreateFlagBits::eResetCommandBuffer;
        m_CommandPool = m_Device.createCommandPool(commandPoolCreateInfo);
    }
}
