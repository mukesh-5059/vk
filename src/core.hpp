#pragma once
#include "window.hpp"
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
        Window m_window;
        VkInstance m_instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
};
