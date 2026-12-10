#pragma once
#include "physicalDevice.hpp"
#include "window.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>

class Core{
    public:
        Core(){}
        ~Core(){}

        void init(const char* appName, Window& window);
        void cleanup();
    private:
        void createInstance(const char* appName, Window& window);
        void createSurface(Window& window);
        void createLogicalDevice();


        VkInstance m_instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
        PhysicalDevices m_physicalDevices;
        uint32_t m_queueFamily;
        VkDevice m_logicalDevice = VK_NULL_HANDLE;
};
