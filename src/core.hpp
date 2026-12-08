#pragma once
#include "physicalDevice.hpp"
#include "window.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>

class Core{
    public:
        Core();
        ~Core();

        void init(const char* appName, const int width, const int height);
        void run();
    private:
        void createInstance(const char* appName);
        void createSurface();
        void createLogicalDevice();

        Window m_window;
        VkInstance m_instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
        PhysicalDevices m_physicalDevices;
        uint32_t m_queueFamily;
        VkDevice m_logicalDevice = VK_NULL_HANDLE;
};
