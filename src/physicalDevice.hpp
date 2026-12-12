#pragma once
#include <cstdint>
#include<vector>
#include <vulkan/vulkan_core.h>

struct Device{
    VkPhysicalDevice phyDevice;
    VkPhysicalDeviceFeatures features;
    VkPhysicalDeviceProperties properties;
    VkSurfaceCapabilitiesKHR surfaceCapabilities;
    std::vector<VkPresentModeKHR> presentModes;
    std::vector<VkQueueFamilyProperties2> queueFamiliyProerties;
    std::vector<VkBool32> supportsPresent;
    std::vector<VkSurfaceFormatKHR> surfaceFormats;
    VkPhysicalDeviceMemoryProperties memProperties;
};

class PhysicalDevices{
    public:
        PhysicalDevices();
        ~PhysicalDevices();

        void init(const VkInstance& instance, const VkSurfaceKHR& surface);
        uint32_t selectDevice(VkQueueFlags requiredQueueTypes, bool supportsPresent = true);
        Device* selected();
    private:
        void findSurfaceFormats(Device& device, VkSurfaceKHR surface);
        void findQueueFamilies(Device& device, VkSurfaceKHR surface);
        bool isSuitable(Device& device);
        std::vector<Device> m_devices;
        int m_deviceIdx = -1;
};
