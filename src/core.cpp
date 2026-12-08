#include "core.hpp"
#include "utils.hpp"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <vulkan/vulkan_core.h>

Core::Core(){ }

Core::~Core(){
    LOG_INFO("CORE", "Shutting down...");
    vkDestroySurfaceKHR(m_instance, m_surface, NULL);
    LOG_INFO("SURFACE", "Destroyed surface");

    vkDestroyInstance(m_instance, NULL);
    LOG_INFO("INSTANCE", "Destroyed instance");

    vkDestroyDevice(m_logicalDevice, NULL);
    LOG_INFO("LOG_DEEVICE", "Destroyed logical device");
}

void Core::createLogicalDevice(){
    float qPriorities[] = { 1.0 };
    VkDeviceQueueCreateInfo queueCreateInfo{
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0,
        .queueFamilyIndex = m_queueFamily,
        .queueCount = 1,
        .pQueuePriorities = qPriorities
    };

    std::vector<char*> extensions = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        VK_KHR_SHADER_DRAW_PARAMETERS_EXTENSION_NAME
    };

    VkPhysicalDeviceFeatures features{
        .geometryShader = VK_TRUE,
        .tessellationShader = VK_TRUE
    };

    VkDeviceCreateInfo deviceCreateInfo{
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queueCreateInfo,
        .enabledLayerCount = 0,
        .ppEnabledLayerNames = NULL,
        .enabledExtensionCount = (uint32_t)extensions.size(),
        .ppEnabledExtensionNames = extensions.data(),
        .pEnabledFeatures = &features
    };

    VkResult res = vkCreateDevice(m_physicalDevices.selected()->phyDevice, &deviceCreateInfo, NULL, &m_logicalDevice);
    VK_CHECK_RESULT(res, "Logical device creation");
    LOG_INFO("LOG_DEVICE", "Logical device created successfully");
}

void Core::createInstance(const char* appName){
    LOG_INFO("INSTANCE", "Creating Vulkan instance...");

    uint32_t loaderApiVersion = VK_API_VERSION_1_0;
    VkResult res = vkEnumerateInstanceVersion(&loaderApiVersion);
    VK_CHECK_RESULT(res, "API version");
    LOG_INFO("INSTANCE", "Loader API version: %u.%u.%u",
        VK_API_VERSION_MAJOR(loaderApiVersion),
        VK_API_VERSION_MINOR(loaderApiVersion),
        VK_API_VERSION_PATCH(loaderApiVersion));

    std::vector<const char*> layers = {
        "VK_LAYER_KHRONOS_validation"
    };

    uint32_t availLayerCount = 0;
    vkEnumerateInstanceLayerProperties(&availLayerCount, nullptr);
    std::vector<VkLayerProperties> availLayers(availLayerCount);
    vkEnumerateInstanceLayerProperties(&availLayerCount, availLayers.data());
    LOG_INFO("INSTANCE", "Available instance layers (%u):", availLayerCount);
    for (const auto& lp : availLayers) LOG_RAW("  - %s (spec %u.%u.%u)", lp.layerName, VK_API_VERSION_MAJOR(lp.specVersion), VK_API_VERSION_MINOR(lp.specVersion), VK_API_VERSION_PATCH(lp.specVersion));

    LOG_INFO("INSTANCE", "Requested layers (%zu):", layers.size());
    for (const char* req : layers) {
        bool found = false;
        for (const auto& lp : availLayers) if (std::strcmp(req, lp.layerName) == 0) { found = true; break; }
        LOG_RAW("  - %s [%s]", req, found ? "FOUND" : "MISSING");
    }

    std::vector<const char*> extensions = m_window.requiredExtensions();
    // extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    uint32_t availExtCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &availExtCount, nullptr);
    std::vector<VkExtensionProperties> availExts(availExtCount);
    vkEnumerateInstanceExtensionProperties(nullptr, &availExtCount, availExts.data());
    LOG_INFO("INSTANCE", "Available instance extensions: %u", availExtCount);

    LOG_INFO("INSTANCE", "Requested extensions (%zu):", extensions.size());
    for (const char* req : extensions) {
        bool found = false;
        for (const auto& ep : availExts) if (std::strcmp(req, ep.extensionName) == 0) { found = true; break; }
        LOG_RAW("  - %s [%s]", req, found ? "FOUND" : "MISSING");
    }

    VkApplicationInfo appInfo = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pNext = NULL,
        .pApplicationName = appName,
        .applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .pEngineName = "iyan engine",
        .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .apiVersion = VK_API_VERSION_1_0
    };
    LOG_INFO("INSTANCE", "AppInfo: app='%s', engine='%s', requested API=%u.%u.%u",
        appInfo.pApplicationName,
        appInfo.pEngineName,
        VK_API_VERSION_MAJOR(appInfo.apiVersion),
        VK_API_VERSION_MINOR(appInfo.apiVersion),
        VK_API_VERSION_PATCH(appInfo.apiVersion));

    VkInstanceCreateInfo instanceInfo = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0,
        .pApplicationInfo = &appInfo,
        .enabledLayerCount = (uint32_t)layers.size(),
        .ppEnabledLayerNames = layers.data(),
        .enabledExtensionCount = (uint32_t)extensions.size(),
        .ppEnabledExtensionNames = extensions.data()
    };
    res = vkCreateInstance(&instanceInfo, NULL, &m_instance);
    VK_CHECK_RESULT(res, "Create Instance");
    LOG_INFO("INSTANCE", "Vulkan instance created (0x%llx)", (unsigned long long)(uintptr_t)m_instance);
}

void Core::createSurface(){
    m_surface = m_window.createSurface(m_instance);
}


void Core::init(const char* appName, const int width, const int height){
    LOG_INFO("CORE", "Initializing '%s' (%dx%d)...", appName, width, height);
    m_window.init(appName, width, height);
    createInstance(appName);
    createSurface();
    m_physicalDevices.init(m_instance, m_surface);
    m_queueFamily = m_physicalDevices.selectDevice(VK_QUEUE_GRAPHICS_BIT);
    createLogicalDevice();

    LOG_INFO("CORE", "Initialization complete");
}

void Core::run(){
    LOG_INFO("CORE", "Entering event loop");
    while (!m_window.shouldClose()) m_window.pollEvents();
    LOG_INFO("CORE", "Exiting event loop");
}
