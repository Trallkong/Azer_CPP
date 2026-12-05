#include "VulkanGraphicsPipeline.h"

#include <fstream>

#include "VulkanRendererContext.h"
#include "Window.h"

namespace SimpleVulkanRenderer {

    VulkanGraphicsPipeline::VulkanGraphicsPipeline() {
        const auto& device = VulkanRendererContext::Get().GetDevice();

        m_PipelineCache = device.createPipelineCache({});

        vk::PipelineLayoutCreateInfo pipelineLayoutCreateInfo;
        pipelineLayoutCreateInfo.pushConstantRangeCount = 0;
        pipelineLayoutCreateInfo.pPushConstantRanges = nullptr;
        pipelineLayoutCreateInfo.pSetLayouts = nullptr;
        pipelineLayoutCreateInfo.setLayoutCount = 0;
        m_PipelineLayout = device.createPipelineLayout(pipelineLayoutCreateInfo);

        // 多重采样状态(关闭)
        vk::PipelineMultisampleStateCreateInfo pipelineMultisampleStateCreateInfo{};
        pipelineMultisampleStateCreateInfo.rasterizationSamples = vk::SampleCountFlagBits::e1;
        pipelineMultisampleStateCreateInfo.sampleShadingEnable = vk::False;

        // 顶点输入状态
        vk::VertexInputBindingDescription vertexInputBindingDescription{};
        vertexInputBindingDescription.binding = 0;
        vertexInputBindingDescription.stride = sizeof(Vertex);
        vertexInputBindingDescription.inputRate = vk::VertexInputRate::eVertex;

        vk::VertexInputAttributeDescription vertexInputAttributeDescription{}; // vec3 a_Position
        vertexInputAttributeDescription.binding = 0;
        vertexInputAttributeDescription.location = 0;
        vertexInputAttributeDescription.format = vk::Format::eR32G32B32Sfloat;
        vertexInputAttributeDescription.offset = offsetof(Vertex, Position);

        vk::PipelineVertexInputStateCreateInfo pipelineVertexInputStateCreateInfo{};
        pipelineVertexInputStateCreateInfo.vertexBindingDescriptionCount = 1;
        pipelineVertexInputStateCreateInfo.pVertexBindingDescriptions = &vertexInputBindingDescription;
        pipelineVertexInputStateCreateInfo.vertexAttributeDescriptionCount = 1;
        pipelineVertexInputStateCreateInfo.pVertexAttributeDescriptions = &vertexInputAttributeDescription;

        // 图元装配状态
        vk::PipelineInputAssemblyStateCreateInfo pipelineInputAssemblyStateCreateInfo{};
        pipelineInputAssemblyStateCreateInfo.topology = vk::PrimitiveTopology::eTriangleList;
        pipelineInputAssemblyStateCreateInfo.primitiveRestartEnable = vk::False;

        // 光栅化状态
        vk::PipelineRasterizationStateCreateInfo pipelineRasterizationStateCreateInfo{};
        pipelineRasterizationStateCreateInfo.rasterizerDiscardEnable = vk::False;
        pipelineRasterizationStateCreateInfo.depthClampEnable = vk::False;
        pipelineRasterizationStateCreateInfo.polygonMode = vk::PolygonMode::eFill;
        pipelineRasterizationStateCreateInfo.lineWidth = 1.0f;
        pipelineRasterizationStateCreateInfo.cullMode = vk::CullModeFlagBits::eBack;
        pipelineRasterizationStateCreateInfo.frontFace = vk::FrontFace::eClockwise;
        pipelineRasterizationStateCreateInfo.depthBiasEnable = vk::False;

        // 深度模板状态(earlier or later than fragment shader)
        vk::PipelineDepthStencilStateCreateInfo pipelineDepthStencilStateCreateInfo{};
        pipelineDepthStencilStateCreateInfo.depthWriteEnable = vk::False;
        pipelineDepthStencilStateCreateInfo.depthTestEnable = vk::True;
        pipelineDepthStencilStateCreateInfo.depthCompareOp = vk::CompareOp::eLessOrEqual;
        pipelineDepthStencilStateCreateInfo.depthBoundsTestEnable = vk::False;
        pipelineDepthStencilStateCreateInfo.stencilTestEnable = vk::False;

        // 颜色混合状态
        // 颜色混合附件状态
        vk::PipelineColorBlendAttachmentState pipelineColorBlendAttachmentState;
        pipelineColorBlendAttachmentState.colorWriteMask =
            vk::ColorComponentFlagBits::eR |
                vk::ColorComponentFlagBits::eG |
                    vk::ColorComponentFlagBits::eB |
                        vk::ColorComponentFlagBits::eA;

        pipelineColorBlendAttachmentState.blendEnable = vk::True;
        pipelineColorBlendAttachmentState.srcColorBlendFactor = vk::BlendFactor::eSrcAlpha;
        pipelineColorBlendAttachmentState.dstColorBlendFactor = vk::BlendFactor::eOneMinusSrcAlpha;
        pipelineColorBlendAttachmentState.colorBlendOp = vk::BlendOp::eAdd;

        pipelineColorBlendAttachmentState.srcAlphaBlendFactor = vk::BlendFactor::eOne;
        pipelineColorBlendAttachmentState.dstAlphaBlendFactor = vk::BlendFactor::eZero;
        pipelineColorBlendAttachmentState.alphaBlendOp = vk::BlendOp::eAdd;

        vk::PipelineColorBlendStateCreateInfo pipelineColorBlendStateCreateInfo{};
        pipelineColorBlendStateCreateInfo.attachmentCount = 1;
        pipelineColorBlendStateCreateInfo.pAttachments = &pipelineColorBlendAttachmentState;

        // 视口状态
        vk::Viewport viewport{};
        viewport.x = 0;
        viewport.y = 0;
        viewport.width = static_cast<float>(Window::Get()->GetWindowAttributes().width);
        viewport.height = static_cast<float>(Window::Get()->GetWindowAttributes().height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;

        vk::Rect2D scissor{};
        scissor.offset.x = 0;
        scissor.offset.y = 0;
        scissor.extent.width = Window::Get()->GetWindowAttributes().width;
        scissor.extent.height = Window::Get()->GetWindowAttributes().height;

        vk::PipelineViewportStateCreateInfo pipelineViewportStateCreateInfo{};
        pipelineViewportStateCreateInfo.viewportCount = 1;
        pipelineViewportStateCreateInfo.pViewports = &viewport;
        pipelineViewportStateCreateInfo.scissorCount = 1;
        pipelineViewportStateCreateInfo.pScissors = &scissor;

        // 动态状态
        std::vector dynamicStates{ vk::DynamicState::eViewport, vk::DynamicState::eScissor };
        vk::PipelineDynamicStateCreateInfo pipelineDynamicStateCreateInfo{};
        pipelineDynamicStateCreateInfo.dynamicStateCount = 2;
        pipelineDynamicStateCreateInfo.pDynamicStates = dynamicStates.data();

        // 着色器阶段
        auto vertCode = ReadSpvFile("/home/trallkong/CLionProjects/SimpleVulkanRenderer/shaders/vert.spv");
        auto fragCode = ReadSpvFile("/home/trallkong/CLionProjects/SimpleVulkanRenderer/shaders/frag.spv");

        vk::ShaderModule vertShaderModule = CreateShaderModule(device, vertCode);
        vk::ShaderModule fragShaderModule = CreateShaderModule(device, fragCode);

        vk::PipelineShaderStageCreateInfo vertexShaderStageCreateInfo{};
        vertexShaderStageCreateInfo.pName = "main";
        vertexShaderStageCreateInfo.module = vertShaderModule;
        vertexShaderStageCreateInfo.stage = vk::ShaderStageFlagBits::eVertex;

        vk::PipelineShaderStageCreateInfo fragmentShaderStageCreateInfo{};
        fragmentShaderStageCreateInfo.pName = "main";
        fragmentShaderStageCreateInfo.module = fragShaderModule;
        fragmentShaderStageCreateInfo.stage = vk::ShaderStageFlagBits::eFragment;

        std::array pipelineShaderStageCreateInfo{ vertexShaderStageCreateInfo, fragmentShaderStageCreateInfo };

        // 图形管线
        vk::GraphicsPipelineCreateInfo pipelineCreateInfo{};
        pipelineCreateInfo.layout               = m_PipelineLayout;
        pipelineCreateInfo.renderPass           = VulkanRendererContext::Get().GetDefaultRenderPass();
        pipelineCreateInfo.pVertexInputState    = &pipelineVertexInputStateCreateInfo;
        pipelineCreateInfo.pInputAssemblyState  = &pipelineInputAssemblyStateCreateInfo;
        pipelineCreateInfo.pDepthStencilState   = &pipelineDepthStencilStateCreateInfo;
        pipelineCreateInfo.pColorBlendState     = &pipelineColorBlendStateCreateInfo;
        pipelineCreateInfo.pMultisampleState    = &pipelineMultisampleStateCreateInfo;
        pipelineCreateInfo.pViewportState       = &pipelineViewportStateCreateInfo;
        pipelineCreateInfo.pRasterizationState  = &pipelineRasterizationStateCreateInfo;
        pipelineCreateInfo.pDynamicState        = &pipelineDynamicStateCreateInfo;
        pipelineCreateInfo.pTessellationState   = nullptr; // 不使用曲面细分
        pipelineCreateInfo.stageCount           = pipelineShaderStageCreateInfo.size();
        pipelineCreateInfo.pStages              = pipelineShaderStageCreateInfo.data();

        auto result = device.createGraphicsPipeline(m_PipelineCache, pipelineCreateInfo);
        if (result.result != vk::Result::eSuccess) {
            throw std::runtime_error("failed to create graphics pipeline");
        }
        m_Pipeline = result.value;

        device.destroyShaderModule(vertShaderModule);
        device.destroyShaderModule(fragShaderModule);
    }

    VulkanGraphicsPipeline::~VulkanGraphicsPipeline() {
        // 释放资源
        const auto& device = VulkanRendererContext::Get().GetDevice();

        device.waitIdle();

        if (m_Pipeline)
            device.destroyPipeline(m_Pipeline);

        if (m_PipelineCache)
            device.destroyPipelineCache(m_PipelineCache);

        if (m_PipelineLayout)
            device.destroyPipelineLayout(m_PipelineLayout);
    }

    std::vector<uint32_t> VulkanGraphicsPipeline::ReadSpvFile(const std::filesystem::path &filePath) {
        std::ifstream file(filePath, std::ios::ate | std::ios::binary);
        if (!file.is_open()) {
            throw std::runtime_error("failed to open file" + filePath.string());
        }

        const size_t fileSize = file.tellg();
        if (fileSize == 0 || fileSize % sizeof(uint32_t) != 0) {
            throw std::runtime_error("invalid SPIR-V file size: " + filePath.string());
        }

        std::vector<uint32_t> buffer(fileSize / sizeof(uint32_t));
        file.seekg(0);
        file.read(reinterpret_cast<char*>(buffer.data()), fileSize);
        file.close();

        return buffer;
    }

    vk::ShaderModule VulkanGraphicsPipeline::CreateShaderModule(const vk::Device &device,
        const std::vector<uint32_t> &spvCode) {

        vk::ShaderModuleCreateInfo shaderModuleCreateInfo{};
        shaderModuleCreateInfo.codeSize = spvCode.size() * sizeof(uint32_t);
        shaderModuleCreateInfo.pCode = spvCode.data();

        return device.createShaderModule(shaderModuleCreateInfo);
    }
}
