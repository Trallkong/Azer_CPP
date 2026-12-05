cmake_minimum_required(VERSION 4.4)
project(Azer)

set(CMAKE_CXX_STANDARD 26)

find_package(Vulkan REQUIRED)

add_library(Azer STATIC

        include/Azer/EntryPoint.h
        include/Azer/Azer.h
        include/Azer/base/Application.h
        include/Azer/base/Base.h
        include/Azer/base/Event.h
        include/Azer/base/Layer.h
        include/Azer/base/Logger.h
        include/Azer/base/Window.h

        src/base/Application.cpp
        src/base/GLFW_EventBridge.h
        src/base/LayerStack.h
        src/base/LayerStack.cpp
        src/base/Window.cpp

        src/renderer/RendererAPI.h
        src/renderer/RendererAPI.cpp
        src/renderer/VertexBuffer.h
        src/renderer/VertexBuffer.cpp
        src/renderer/RendererCommand.h
        src/renderer/RendererContext.h
        src/renderer/RendererContext.cpp
        src/renderer/Renderer.h
        include/Azer/renderer/Shader.h
        src/renderer/Shader.cpp

        src/backends/vulkan/VulkanVertexBuffer.h
        src/backends/vulkan/VulkanVertexBuffer.cpp
        src/backends/vulkan/VulkanRendererContext.h
        src/backends/vulkan/VulkanRendererContext.cpp
        src/backends/vulkan/VulkanRendererCommand.h
        src/backends/vulkan/VulkanRendererCommand.cpp
        src/backends/vulkan/VulkanRendererAPI.h
        src/backends/vulkan/VulkanRendererAPI.cpp
        src/backends/vulkan/VulkanGraphicsPipeline.h
        src/backends/vulkan/VulkanGraphicsPipeline.cpp
        src/backends/vulkan/VulkanShader.h
        src/backends/vulkan/VulkanShader.cpp
)

add_subdirectory(vendor)

target_link_libraries(Azer PRIVATE Vulkan::Vulkan vendor)
if(MINGW)
    target_link_libraries(Azer PRIVATE stdc++exp)
endif()
target_include_directories(Azer
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include/Azer
        ${CMAKE_CURRENT_SOURCE_DIR}/include/Azer/base
        ${CMAKE_CURRENT_SOURCE_DIR}/include/Azer/renderer
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src/base
        ${CMAKE_CURRENT_SOURCE_DIR}/src/backends
        ${CMAKE_CURRENT_SOURCE_DIR}/src/backends/vulkan
        ${CMAKE_CURRENT_SOURCE_DIR}/src/renderer
)
