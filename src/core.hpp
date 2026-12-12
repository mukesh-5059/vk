#pragma once
#include "physicalDevice.hpp"
#include "queue.hpp"
#include "window.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>

class Core{
    public:
        Core(){}
        ~Core(){}

        void init(const char* appName, Window& window);
        void freeCmdBuffers(uint32_t n, VkCommandBuffer *buffers);
        void allocateCmdBuffers(uint32_t n, VkCommandBuffer *buffers);
        uint32_t getSwapchainImagesCount(){return m_swapchainImages.size();}
        VkImage getSwapchainImage(uint32_t i){return m_swapchainImages[i];}
        VulkanQueue* getQueue(){return &m_queue;}
        void cleanup();
    private:
        void createInstance(const char* appName, Window& window);
        void createSurface(Window& window);
        void createLogicalDevice();
        VkSurfaceFormatKHR chooseSurfaceFormatAndColorspace(std::vector<VkSurfaceFormatKHR>& surfaceFormats);
        uint32_t chooseNumImagesForSwapchain(VkSurfaceCapabilitiesKHR cap);
        VkPresentModeKHR choosePresentMode(std::vector<VkPresentModeKHR> modes);
        VkExtent2D chooseImageExtent(VkSurfaceCapabilitiesKHR cap, int width, int height);
        void createSwapchainImageViews();
        void createSwapchain(int width, int height);
        void createCommandBufferPoll();
        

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
        VkCommandPool m_cmdBuffPoll;
        VulkanQueue m_queue;
};
