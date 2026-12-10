#pragma once

#include <cstdint>
#include <vulkan/vulkan_core.h>

class VulkanQueue{
    public:
        VulkanQueue() {}
        ~VulkanQueue() {}
        void init(VkDevice logicalDevice, VkSwapchainKHR swapchain, uint32_t queueFamily, uint32_t queue);
    private:
};