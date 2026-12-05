#pragma once

#include <chrono>
#include <print>

namespace SimpleVulkanRenderer {

    class Logger
    {
    public:
        Logger() = default;
        ~Logger() = default;

        static void Debug(const std::string& msg) {
            auto now = std::chrono::system_clock::now();
            std::println("[{:%Y-%m-%d %H:%M:%S}] {}", now, msg);
        }
    };
}