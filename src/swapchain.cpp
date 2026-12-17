#include "core.hpp"
#include "utils.hpp"

void Core::destroySwapchain(){
    for(unsigned long i = 0; i<m_renderCompleteSeamphores.size(); ++i) vkDestroySemaphore(m_logicalDevice, m_renderCompleteSeamphores[i], NULL);
    LOG_INFO("SWAPCHAIN", "Destroyed render complete semaphores");

    for(VkImageView i : m_swapchainImageViews) vkDestroyImageView(m_logicalDevice, i, NULL);
    LOG_INFO("SWAPCHAIN", "Destroyed swapchain image views");

    vkDestroySwapchainKHR(m_logicalDevice, m_swapchain, NULL);
    LOG_INFO("SWAPCHAIN", "Destroyed swapchain");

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
}
