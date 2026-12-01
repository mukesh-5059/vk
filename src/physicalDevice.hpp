#pragma once
#include <cstdint>
#include<vector>
#include <vulkan/vulkan_core.h>


struct device{
    VkPhysicalDevice m_phyDevice;
    VkPhysicalDeviceFeatures m_properties;
};

class PhysicalDevice{
    public:
        PhysicalDevice();
        ~PhysicalDevice();

        void init(const VkInstance& instnce, const VkSurfaceKHR& surface);
        uint32_t selectDevice();
        const device* selected();
    private:
        std::vector<device> m_devices;
        int m_deviceIdx = -1;
};