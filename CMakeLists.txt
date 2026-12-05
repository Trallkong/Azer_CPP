cmake_minimum_required(VERSION 4.4)
project(Azer)

set(CMAKE_CXX_STANDARD 26)

find_package(Vulkan REQUIRED)

add_executable(Azer
        main.cpp
        base/Base.h
        base/Logger.h
        base/Window.h
        base/Window.cpp
        base/Application.h
        base/Application.cpp
        base/Event.h
        base/GLFW_EventBridge.h
        base/Layer.h
        base/LayerStack.h
        base/LayerStack.cpp

        renderer/RendererAPI.h
        renderer/RendererAPI.cpp
        renderer/VertexBuffer.h
        renderer/VertexBuffer.cpp
        renderer/RendererCommand.h
        renderer/RendererContext.h
        renderer/RendererContext.cpp
        renderer/Renderer.h
        renderer/Shader.h
        renderer/Shader.cpp

        backends/vulkan/VulkanVertexBuffer.h
        backends/vulkan/VulkanVertexBuffer.cpp
        backends/vulkan/VulkanRendererContext.h
        backends/vulkan/VulkanRendererContext.cpp
        backends/vulkan/VulkanRendererCommand.h
        backends/vulkan/VulkanRendererCommand.cpp
        backends/vulkan/VulkanRendererAPI.h
        backends/vulkan/VulkanRendererAPI.cpp
        backends/vulkan/VulkanGraphicsPipeline.h
        backends/vulkan/VulkanGraphicsPipeline.cpp
        backends/vulkan/VulkanShader.h
        backends/vulkan/VulkanShader.cpp
)

add_subdirectory(vendor)

target_link_libraries(Azer PRIVATE Vulkan::Vulkan vendor)
if(MINGW)
    target_link_libraries(Azer PRIVATE stdc++exp)
endif()
target_include_directories(Azer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/
    ${CMAKE_CURRENT_SOURCE_DIR}/base
    ${CMAKE_CURRENT_SOURCE_DIR}/backends
    ${CMAKE_CURRENT_SOURCE_DIR}/backends/vulkan
    ${CMAKE_CURRENT_SOURCE_DIR}/renderer
)
