#pragma once

#include <cstdint>
#include <vulkan/vulkan_core.h>

class VulkanQueue{
    public:
        VulkanQueue() {}
        ~VulkanQueue() {}
        void init(VkDevice logicalDevice, VkSwapchainKHR swapchain, uint32_t queueFamily, uint32_t queue);
        uint32_t aquireNextImage();
        void destroy();
        void submitSync(VkCommandBuffer cmdBuffer);
        void submitAsync(VkCommandBuffer cmdBuffer);
        void present(uint32_t imageIdx);
        void waitIdle();
    private:
        VkDevice m_logicalDevice = VK_NULL_HANDLE;
        VkSwapchainKHR m_swapchain = VK_NULL_HANDLE;
        VkQueue m_queue = VK_NULL_HANDLE;
        VkSemaphore m_renderCompleteSem;
        VkSemaphore m_presentCompleteSem;
};