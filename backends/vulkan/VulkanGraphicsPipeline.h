#pragma once

#include <filesystem>
#include <vulkan/vulkan.hpp>

namespace SimpleVulkanRenderer {

    struct Vertex
    {
        std::array<float, 4> Position;
    };

    class VulkanGraphicsPipeline
    {
    public:
        VulkanGraphicsPipeline();
        ~VulkanGraphicsPipeline();

        [[nodiscard]] const vk::Pipeline& GetPipeline() const { return m_Pipeline; }
        [[nodiscard]] const vk::PipelineLayout& GetPipelineLayout() const { return m_PipelineLayout; }

    private:
        vk::PipelineCache m_PipelineCache;
        vk::PipelineLayout m_PipelineLayout;
        vk::Pipeline m_Pipeline;

        static std::vector<uint32_t> ReadSpvFile(const std::filesystem::path& filePath);
        static vk::ShaderModule CreateShaderModule(const vk::Device& device, const std::vector<uint32_t>& spvCode);
    };
}