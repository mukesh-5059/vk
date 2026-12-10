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
        VkSurfaceFormatKHR chooseSurfaceFormatAndColorspace(std::vector<VkSurfaceFormatKHR>& surfaceFormats);
        uint32_t chooseNumImagesForSwapchain(VkSurfaceCapabilitiesKHR cap);
        VkPresentModeKHR choosePresentMode(std::vector<VkPresentModeKHR> modes);
        VkExtent2D chooseImageExtent(VkSurfaceCapabilitiesKHR cap, int width, int height);
        void createSwapchainImageViews(VkFormat surfaceFormat);
        void createSwapchain(int width, int height);


        VkInstance m_instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_surface = VK_NULL_HANDLE;
        PhysicalDevices m_physicalDevices;
        uint32_t m_queueFamily;
        VkDevice m_logicalDevice = VK_NULL_HANDLE;
        VkSwapchainKHR m_swapchain = VK_NULL_HANDLE;
        std::vector<VkImage> m_swapchainImages;
        std::vector<VkImageView> m_swapchainImageViews;
        VkFormat m_swapchainImageFormat;
        VkExtent2D m_swapchainExtend;
};
