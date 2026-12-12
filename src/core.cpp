#include "core.hpp"
#include "utils.hpp"
#include "window.hpp"
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <vulkan/vulkan_core.h>

void Core::cleanup(){
    LOG_INFO("CORE", "Shutting down...");

    for(unsigned long i = 0; i<m_renderCompleteSeamphores.size(); ++i) vkDestroySemaphore(m_logicalDevice, m_renderCompleteSeamphores[i], NULL);
    LOG_INFO("SWAPCHAIN", "Destroyed render complete semaphores");

    vkDestroyCommandPool(m_logicalDevice, m_cmdBuffPoll, NULL);
    LOG_INFO("CMD_BUFFERS", "Destroyed command buffer pool");

    for(VkImageView i : m_swapchainImageViews) vkDestroyImageView(m_logicalDevice, i, NULL);
    LOG_INFO("SWAPCHAIN", "Destroyed swapchain image views");

    vkDestroySwapchainKHR(m_logicalDevice, m_swapchain, NULL);
    LOG_INFO("SWAPCHAIN", "Destroyed swapchain");

    vkDestroySurfaceKHR(m_instance, m_surface, NULL);
    LOG_INFO("SURFACE", "Destroyed surface");

    vkDestroyDevice(m_logicalDevice, NULL);
    LOG_INFO("LOG_DEEVICE", "Destroyed logical device");

    vkDestroyInstance(m_instance, NULL);
    LOG_INFO("INSTANCE", "Destroyed instance");
}

void Core::createInstance(const char* appName, Window& window){
    LOG_INFO("INSTANCE", "Creating Vulkan instance...");

    uint32_t loaderApiVersion = VK_API_VERSION_1_4;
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

    std::vector<const char*> extensions = window.requiredExtensions();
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
        .apiVersion = VK_API_VERSION_1_4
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

void Core::createSurface(Window& window){
    m_surface = window.createSurface(m_instance);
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

    std::vector<char*> extensions = { VK_KHR_SWAPCHAIN_EXTENSION_NAME };

    VkPhysicalDeviceVulkan14Features vk14Features{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES,
        .pNext = NULL,
    };

    VkPhysicalDeviceVulkan13Features vk13Features{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES,
        .pNext = &vk14Features,
        .synchronization2 = VK_TRUE,
        .dynamicRendering = VK_TRUE
    };

    VkPhysicalDeviceVulkan12Features vk12Features{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES,
        .pNext = &vk13Features,
        .timelineSemaphore = VK_TRUE
    };
    VkPhysicalDeviceFeatures2 features{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,
        .pNext = &vk12Features
    };

    VkDeviceCreateInfo deviceCreateInfo{
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .pNext = &features,
        .flags = 0,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queueCreateInfo,
        .enabledLayerCount = 0,
        .ppEnabledLayerNames = NULL,
        .enabledExtensionCount = (uint32_t)extensions.size(),
        .ppEnabledExtensionNames = extensions.data(),
        .pEnabledFeatures = NULL
    };

    VkResult res = vkCreateDevice(m_physicalDevices.selected()->phyDevice, &deviceCreateInfo, NULL, &m_logicalDevice);
    VK_CHECK_RESULT(res, "Logical device creation");
    vkGetDeviceQueue(m_logicalDevice, m_queueFamily, 0, &m_queue);
    LOG_INFO("LOG_DEVICE", "Logical device and a queue created successfully");

}

VkSurfaceFormatKHR Core::chooseSurfaceFormatAndColorspace(std::vector<VkSurfaceFormatKHR>& surfaceFormats){
    LOG_INFO("SWAPCHAIN", "Selecting surface formats and color space");
    for(VkSurfaceFormatKHR i : surfaceFormats){
        if((i.format == VK_FORMAT_B8G8R8A8_SRGB) && (i.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)){
            LOG_INFO("SWAPCHAIN", "Selected BGRA 32bits per pixel format");
            LOG_INFO("SWAPCHAIN", "Selected SRGB non linear color space");
            return i;
        }
    }
    return surfaceFormats[0];
}

uint32_t Core::chooseNumImagesForSwapchain(VkSurfaceCapabilitiesKHR cap){
    uint32_t reqCount = cap.minImageCount + 1;
    uint32_t final = 0;

    if((cap.maxImageCount > 0) && (reqCount > cap.maxImageCount)) final = cap.maxImageCount;
    else final = reqCount;

    LOG_INFO("SWAPCHAIN", "Image request: min %d | max: %d | final: %d", cap.minImageCount, cap.maxImageCount, final);
    return final;
}

VkExtent2D Core::chooseImageExtent(VkSurfaceCapabilitiesKHR cap, int width, int height){
    VkExtent2D glfwExtent{(uint32_t)width, (uint32_t)height};
    LOG_INFO("SWAPCHAIN", "Image extents: ");
    LOG_RAW("   -Min: %ux%u", cap.minImageExtent.width, cap.minImageExtent.height);
    LOG_RAW("   -Max: %ux%u", cap.maxImageExtent.width, cap.maxImageExtent.height);
    LOG_RAW("   -Current: %ux%u", cap.currentExtent.width, cap.currentExtent.height);
    LOG_RAW("   -GLFW: %ux%u", glfwExtent.width, glfwExtent.height);

    if(cap.currentExtent.width < cap.maxImageExtent.width) return cap.currentExtent;
    else if(glfwExtent.width < cap.maxImageExtent.width) return glfwExtent;
    else return cap.maxImageExtent;
}

VkPresentModeKHR Core::choosePresentMode(std::vector<VkPresentModeKHR> modes){
    for(VkPresentModeKHR i : modes) if(i == VK_PRESENT_MODE_MAILBOX_KHR){
            LOG_INFO("SWAPCHAIN", "Selected mailbox present mode");
            return i;
        }
    LOG_INFO("SWAPCHAIN", "Selected fifo present mode");
    return VK_PRESENT_MODE_FIFO_KHR;
}

void Core::createSwapchainImageViews(){
    for(unsigned long i = 0; i < m_swapchainImages.size(); ++i){
        VkImageViewCreateInfo createImageViewInfo{
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .pNext = NULL,
            .flags = 0,
            .image = m_swapchainImages[i],
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = m_swapchainImageFormat,
            .components = {
                .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                .a = VK_COMPONENT_SWIZZLE_IDENTITY,
            },
            .subresourceRange = {
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .baseMipLevel = 0,
                .levelCount = 1,
                .baseArrayLayer = 0,
                .layerCount = 1,
            }
        };
        VkResult res = vkCreateImageView(m_logicalDevice, &createImageViewInfo, NULL, &m_swapchainImageViews[i]);
        VK_CHECK_RESULT(res, "image views for swapchain images")
    }
    LOG_INFO("SWAPCAHIN", "Created image vieews for swapchain images");
}

void Core::createSwapchain(int width, int height){
    LOG_INFO("SWAPCHAIN", "Creating swapchain....");
    VkSurfaceCapabilitiesKHR& cap = m_physicalDevices.selected()->surfaceCapabilities;
    std::vector<VkSurfaceFormatKHR> surfaceFormats = m_physicalDevices.selected()->surfaceFormats;
    std::vector<VkPresentModeKHR> presentModes = m_physicalDevices.selected()->presentModes;

    VkPresentModeKHR mode = choosePresentMode(presentModes);
    uint32_t numImages = chooseNumImagesForSwapchain(cap);
    VkSurfaceFormatKHR surfaceFormat = chooseSurfaceFormatAndColorspace(surfaceFormats);
    m_swapchainExtend = chooseImageExtent(cap, width, height);
    m_swapchainImageFormat = surfaceFormat.format;

    VkSwapchainCreateInfoKHR createSwapchainInfo = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .pNext = NULL,
        .flags = 0,
        .surface = m_surface,
        .minImageCount = numImages,
        .imageFormat = m_swapchainImageFormat,
        .imageColorSpace = surfaceFormat.colorSpace,
        .imageExtent = m_swapchainExtend,
        .imageArrayLayers = 1, //for vr ig
        .imageUsage = (VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT),
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .queueFamilyIndexCount = 1,
        .pQueueFamilyIndices = &m_queueFamily,
        .preTransform = cap.currentTransform,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = mode,
        .clipped = VK_TRUE,
        .oldSwapchain = VK_NULL_HANDLE
    };
    VkResult res = vkCreateSwapchainKHR(m_logicalDevice, &createSwapchainInfo, NULL, &m_swapchain);
    VK_CHECK_RESULT(res, "create swapchain")
    LOG_INFO("SWAPCHAIN", "Swapchain created successfully");

    uint32_t numImagesCreated = 0;
   res = vkGetSwapchainImagesKHR(m_logicalDevice, m_swapchain, &numImagesCreated, NULL);
   VK_CHECK_RESULT(res, "swapchain created images count")
   LOG_INFO("SWAPCHAIN", "Swapchain created %u images", numImagesCreated);
   m_swapchainImages.resize(numImagesCreated);
   m_swapchainImageViews.resize(numImagesCreated);

   res = vkGetSwapchainImagesKHR(m_logicalDevice, m_swapchain, &numImagesCreated, m_swapchainImages.data());
   VK_CHECK_RESULT(res, "swapchain created images handle")
   createSwapchainImageViews();

   m_renderCompleteSeamphores.resize(numImagesCreated);
   VkSemaphoreCreateInfo createSemaphoreInfo{
       .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
       .pNext = NULL,
       .flags = 0
   };
   for(uint32_t i = 0; i<numImagesCreated; ++i){
       res = vkCreateSemaphore(m_logicalDevice, &createSemaphoreInfo, NULL, &m_renderCompleteSeamphores[i]);
       VK_CHECK_RESULT(res, "create present semaphore")
   }
   LOG_INFO("SWAPCHAIN", "Created render complete semaphores");
}

void Core::createCommandBufferPoll(){
    VkCommandPoolCreateInfo createCmdBufferPoolInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .pNext = NULL,
        .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT,
        .queueFamilyIndex = m_queueFamily
    };
    VkResult res = vkCreateCommandPool(m_logicalDevice, &createCmdBufferPoolInfo, NULL, &m_cmdBuffPoll);
    VK_CHECK_RESULT(res, "command buffer pool creation")
    LOG_INFO("CMD_BUFFERS", "command buffer pool created for queue family %u", m_queueFamily);
}

void Core::allocateCmdBuffers(uint32_t n, VkCommandBuffer *buffers){
    VkCommandBufferAllocateInfo allocCmdBufferInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .pNext = NULL,
        .commandPool = m_cmdBuffPoll,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = n
    };
    VkResult res = vkAllocateCommandBuffers(m_logicalDevice, &allocCmdBufferInfo, buffers);
    VK_CHECK_RESULT(res, "command buffer allocation")
    LOG_INFO("CMD_BUFFERS", "allocated %u command buffers", n);
}

void Core::freeCmdBuffers(uint32_t n, VkCommandBuffer *buffers){
    vkFreeCommandBuffers(m_logicalDevice, m_cmdBuffPoll, n, buffers);
    LOG_INFO("CMD_BUFFERS", "freed %u command buffers", n);
}

void Core::init(const char* appName, Window&  window){
    LOG_INFO("CORE", "Initializing '%s'...", appName);
    createInstance(appName, window);
    createSurface(window);
    m_physicalDevices.init(m_instance, m_surface);
    m_queueFamily = m_physicalDevices.selectDevice(VK_QUEUE_GRAPHICS_BIT);
    createLogicalDevice();
    int buffWidth, buffHeight;
    window.getFrameBufferSize(&buffWidth, &buffHeight);
    createSwapchain(buffWidth, buffHeight);
    createCommandBufferPoll();

    LOG_INFO("CORE", "Initialization complete");
}
