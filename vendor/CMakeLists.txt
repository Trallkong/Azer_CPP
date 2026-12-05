add_subdirectory(glfw-3.5.1)
add_subdirectory(glm)

add_library(vendor INTERFACE)

target_link_libraries(vendor INTERFACE glfw glm::glm-header-only)

target_include_directories(vendor INTERFACE
    glfw-3.5.1/include/GLFW
)