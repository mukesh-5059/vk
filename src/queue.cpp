#include "queue.hpp"
#include "utils.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>

void VulkanQueue::init(VkDevice logicalDevice, VkSwapchainKHR swapchain, uint32_t queueFamily, uint32_t queueIndex){
    m_logicalDevice = logicalDevice;
    m_swapchain = swapchain;
    vkGetDeviceQueue(m_logicalDevice, queueFamily, queueIndex, &m_queue);

    VkSemaphoreCreateInfo createSemaphoreInfo{
        .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
        .pNext = NULL,
        .flags = 0
    };
    VkResult res = vkCreateSemaphore(m_logicalDevice, &createSemaphoreInfo, NULL, &m_presentCompleteSem);
    VK_CHECK_RESULT(res, "create present semaphore")
    res = vkCreateSemaphore(m_logicalDevice,  &createSemaphoreInfo, NULL, &m_renderCompleteSem);
    VK_CHECK_RESULT(res, "create render semaphore")

    LOG_INFO("QUEUE", "Initialized queue, Family:%u | Queue Index:%u", queueFamily, queueIndex);
}

void VulkanQueue::destroy(){
    vkDestroySemaphore(m_logicalDevice, m_presentCompleteSem, NULL);
    vkDestroySemaphore(m_logicalDevice, m_renderCompleteSem, NULL);
}

void VulkanQueue::waitIdle(){
    vkQueueWaitIdle(m_queue);
}

uint32_t VulkanQueue::aquireNextImage(){
    uint32_t imageIdx = 0;
    VkResult res = vkAcquireNextImageKHR(m_logicalDevice, m_swapchain, UINT64_MAX, m_presentCompleteSem, NULL, &imageIdx); //telling presentation engine to signal ts if complete
    VK_CHECK_RESULT(res, "aquire next image")
    return imageIdx;
}

void VulkanQueue::submitSync(VkCommandBuffer cmdBuffer){
    VkPipelineStageFlags waitFlags = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo submitInfo{
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .pNext = NULL,
        .waitSemaphoreCount = 0,
        .pWaitSemaphores = VK_NULL_HANDLE,
        .pWaitDstStageMask = &waitFlags,
        .commandBufferCount = 1,
        .pCommandBuffers = &cmdBuffer,
        .signalSemaphoreCount = 0,
        .pSignalSemaphores = VK_NULL_HANDLE
    };

    VkResult res = vkQueueSubmit(m_queue, 1, &submitInfo, NULL);
    VK_CHECK_RESULT(res, "sync queue submit")
}

void VulkanQueue::submitAsync(VkCommandBuffer cmdBuffer){
    VkPipelineStageFlags waitFlags = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    VkSubmitInfo submitInfo{
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .pNext = NULL,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &m_presentCompleteSem,
        .pWaitDstStageMask = &waitFlags,
        .commandBufferCount = 1,
        .pCommandBuffers = &cmdBuffer,
        .signalSemaphoreCount = 1,
        .pSignalSemaphores = &m_renderCompleteSem
    };

    VkResult res = vkQueueSubmit(m_queue, 1, &submitInfo, NULL);
    VK_CHECK_RESULT(res, "async queue submit")
}

void VulkanQueue::present(uint32_t imageIdx){
    VkResult res;
    VkPresentInfoKHR presentInfo{
        .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
        .pNext = NULL,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &m_renderCompleteSem,
        .swapchainCount = 1,
        .pSwapchains = &m_swapchain,
        .pImageIndices = &imageIdx,
        .pResults = &res
    };
    res = vkQueuePresentKHR(m_queue, &presentInfo);
    VK_CHECK_RESULT(res, "present command")
}
