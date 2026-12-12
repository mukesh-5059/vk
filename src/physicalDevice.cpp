#include "physicalDevice.hpp"
#include "utils.hpp"
#include <cassert>
#include <cstdlib>
#include <sys/types.h>
#include <vulkan/vulkan_core.h>

static const char* deviceTypeName(VkPhysicalDeviceType type){
    switch (type) {
        case VK_PHYSICAL_DEVICE_TYPE_OTHER: return "Other";
        case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU: return "Integrated GPU";
        case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU: return "Discrete GPU";
        case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU: return "Virtual GPU";
        case VK_PHYSICAL_DEVICE_TYPE_CPU: return "CPU";
        default: return "Unknown";
    }
}

PhysicalDevices::PhysicalDevices() {}
PhysicalDevices::~PhysicalDevices() {}

void PhysicalDevices::findQueueFamilies(Device& device, VkSurfaceKHR surface){
    uint32_t c = 0;
    vkGetPhysicalDeviceQueueFamilyProperties2(device.phyDevice, &c, NULL);
    device.queueFamiliyProerties.resize(c);
    device.supportsPresent.resize(c);
    vkGetPhysicalDeviceQueueFamilyProperties2(device.phyDevice, &c, device.queueFamiliyProerties.data());

    LOG_RAW("  Queue families (%u):", c);
    for (uint32_t i = 0; i < c; ++i) {
        const VkQueueFamilyProperties& qf = device.queueFamiliyProerties[i].queueFamilyProperties;
        VkBool32 presentSupport = VK_FALSE;
        VkResult res = vkGetPhysicalDeviceSurfaceSupportKHR(device.phyDevice, i, surface, &presentSupport);
        VK_CHECK_RESULT(res, "Surface support query");
        device.supportsPresent[i] = presentSupport;

        LOG_RAW("    [%u] count=%u flags=[%s%s%s%s] present=%s",
            i,
            qf.queueCount,
            (qf.queueFlags & VK_QUEUE_GRAPHICS_BIT) ? "G" : "-",
            (qf.queueFlags & VK_QUEUE_COMPUTE_BIT) ? "C" : "-",
            (qf.queueFlags & VK_QUEUE_TRANSFER_BIT) ? "T" : "-",
            (qf.queueFlags & VK_QUEUE_SPARSE_BINDING_BIT) ? "S" : "-",
            presentSupport ? "YES" : "NO");
    }
}

void PhysicalDevices::findSurfaceFormats(Device& device, VkSurfaceKHR surface){
    u_int32_t c = 0;
    VkResult res = vkGetPhysicalDeviceSurfaceFormatsKHR(device.phyDevice, surface, &c, NULL);
    VK_CHECK_RESULT(res, "Surface formats count");
    if(c <= 0) {LOG_ERR("SURF_FORMATS", "No surface formats found"); exit(1);}
    LOG_INFO("SURF_FORMATS", "Found %u surface formats", c);

    device.surfaceFormats.resize(c);
    res = vkGetPhysicalDeviceSurfaceFormatsKHR(device.phyDevice, surface, &c, device.surfaceFormats.data());
    VK_CHECK_RESULT(res, "Surface formats");

    //for(u_int32_t i = 0; i<c; ++i){
    //    VkSurfaceFormatKHR& fmt = device.surfaceFormats[i];
    //    LOG_RAW("   Format %x color space %x", fmt.format, fmt.colorSpace);
    //}
}

void PhysicalDevices::init(const VkInstance& instance, const VkSurfaceKHR& surface){
    LOG_INFO("PHY_DEVICE", "Finding physical devices...");
    uint32_t c = 0;
    VkResult res = vkEnumeratePhysicalDevices(instance, &c, NULL);
    VK_CHECK_RESULT(res, "Enumerate physical devices count");
    assert(c != 0);

    std::vector<VkPhysicalDevice> rawDevices(c);
    res = vkEnumeratePhysicalDevices(instance, &c, rawDevices.data());
    VK_CHECK_RESULT(res, "Enumerate physical devices");
    LOG_INFO("PHY_DEVICE", "Found %u physical device(s)", c);

    m_devices.clear();
    m_devices.resize(c);
    m_deviceIdx = -1;

    for (uint32_t i = 0; i < c; ++i) {
        Device& dev = m_devices[i];
        dev.phyDevice = rawDevices[i];
        vkGetPhysicalDeviceProperties(dev.phyDevice, &dev.properties);
        vkGetPhysicalDeviceFeatures(dev.phyDevice, &dev.features);

        LOG_INFO("PHY_DEVICE", "[%u] %s (%s) | API %u.%u.%u | vendor=0x%04x device=0x%04x",
            i,
            dev.properties.deviceName,
            deviceTypeName(dev.properties.deviceType),
            VK_API_VERSION_MAJOR(dev.properties.apiVersion),
            VK_API_VERSION_MINOR(dev.properties.apiVersion),
            VK_API_VERSION_PATCH(dev.properties.apiVersion),
            dev.properties.vendorID,
            dev.properties.deviceID);

        findQueueFamilies(dev, surface);
        findSurfaceFormats(dev, surface);

        res = vkGetPhysicalDeviceSurfaceCapabilitiesKHR(dev.phyDevice, surface, &dev.surfaceCapabilities);
        VK_CHECK_RESULT(res, "Surface capabilities");

        u_int32_t c = 0;
        res = vkGetPhysicalDeviceSurfacePresentModesKHR(dev.phyDevice, surface, &c, NULL);
        VK_CHECK_RESULT(res, "Present Modes count");
        assert(c!=0);
        dev.presentModes.resize(c);

        res = vkGetPhysicalDeviceSurfacePresentModesKHR(dev.phyDevice, surface, &c, dev.presentModes.data());
        VK_CHECK_RESULT(res, "Present Modes");
        LOG_INFO("PRESENT_MODES", "Present modes count: %u", c);

        vkGetPhysicalDeviceMemoryProperties(dev.phyDevice, &dev.memProperties);
    }
}

uint32_t PhysicalDevices::selectDevice(VkQueueFlags requiredQueueTypes, bool supportsPresent){
    LOG_INFO("PHY_DEVICE", "Selecting physical device...");
    for (uint32_t i = 0; i < m_devices.size(); ++i) {
        Device& dev = m_devices[i];
        for(unsigned long j = 0; j < dev.queueFamiliyProerties.size(); ++i){
            VkQueueFamilyProperties& qf = dev.queueFamiliyProerties[j].queueFamilyProperties;
            if((qf.queueFlags & requiredQueueTypes) && dev.supportsPresent[i] == supportsPresent){
                m_deviceIdx = i;
                int queueFamily = j;
                LOG_INFO("PHY_DEVICE", "Selected Device: %s[%u] QueueFamily: %u",
                    dev.properties.deviceName,
                    i,
                    queueFamily);
                return queueFamily;
            }
        }
    }

    LOG_ERR("PHY_DEVICE", "Failed to find a suitable physical device");
    exit(1);
}

Device* PhysicalDevices::selected(){
    if (m_deviceIdx < 0 || static_cast<size_t>(m_deviceIdx) >= m_devices.size()) return NULL;
    return &m_devices[m_deviceIdx];
}
