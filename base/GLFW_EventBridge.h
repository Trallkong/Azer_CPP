#pragma once

#include <GLFW/glfw3.h>

#include "Event.h"

namespace SimpleVulkanRenderer {

    class GlfwEventBridge
    {
    public:
        static void Attach(GLFWwindow* window, EventBus<>& bus) {
            glfwSetWindowUserPointer(window, &bus);

            glfwSetWindowSizeCallback(window, [](GLFWwindow* w, const int width, const int height) {
                GetBus(w).Enqueue(WindowResize{.width = width, .height = height});
            });

            glfwSetWindowCloseCallback(window, [](GLFWwindow* w) {
                GetBus(w).Enqueue(WindowClose{});
            });

            glfwSetKeyCallback(window, [](GLFWwindow* w, const int key, const int scancode, const int action, const int mods) {
                auto& event_bus = GetBus(w);
                if (action == GLFW_PRESS || action == GLFW_REPEAT) {
                    event_bus.Enqueue(KeyPressed{.key = key, .scancode = scancode, .mods = mods, .repeat = action == GLFW_REPEAT});
                } else if (action == GLFW_RELEASE) {
                    event_bus.Enqueue(KeyReleased{.key = key, .scancode = scancode, .mods = mods});
                }
            });

            glfwSetCursorPosCallback(window, [](GLFWwindow* w, const double xPos, const double yPos) {
                GetBus(w).Enqueue(MouseMoved{.x = xPos, .y = yPos});
            });

            glfwSetMouseButtonCallback(window, [](GLFWwindow* w, const int button, const int action, const int mods) {
                GetBus(w).Enqueue(MouseButton{.button = button, .action = action, .mods = mods});
            });

            glfwSetScrollCallback(window, [](GLFWwindow* w, const double xOffset, const double yOffset) {
                GetBus(w).Enqueue(MouseScroll{.xOffset = xOffset, .yOffset = yOffset});
            });
        }

    private:
        static EventBus<>& GetBus(GLFWwindow* window) {
            return *static_cast<EventBus<>*>(glfwGetWindowUserPointer(window));
        }
    };
}
