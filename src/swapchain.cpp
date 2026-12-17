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
