#include "app.hpp"
#include "utils.hpp"
#include <shaderc/shaderc.h>
#include <vulkan/vulkan_core.h>

Application::Application() {}

Application::~Application(){
    LOG_INFO("APP", "Shutting down...");
    m_coreInstance.destroyShaderModule(m_vertex);
    m_coreInstance.destroyShaderModule(m_fragment);
    m_coreInstance.freeCmdBuffers(m_numSwapchainImages, m_cmdBuffers.data());
    m_coreInstance.cleanup();
    m_window.cleanup();
}

void Application::allocateCommandBuffers(){
    m_cmdBuffers.resize(m_numSwapchainImages);
    m_coreInstance.allocateCmdBuffers(m_numSwapchainImages, m_cmdBuffers.data());
}

void Application::recordCommandBuffers(){
    VkClearColorValue clearColor[4];
    clearColor[0] = {{0.0f, 0.0f, 0.0f, 0.0f }};
    clearColor[1] = {{0.1f, 0.0f, 0.0f, 0.0f }};
    clearColor[2] = {{0.0f, 1.0f, 0.0f, 0.0f }};
    clearColor[3] = {{0.0f, 0.0f, 1.0f, 0.0f }};

    VkImageSubresourceRange imageRange{
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1,
    };
    VkCommandBufferBeginInfo bufferBeginInfo{
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .pNext = NULL,
        .flags = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,
        .pInheritanceInfo = NULL //used by secondary cmd buffers
    };
    for(long unsigned i = 0; i < m_cmdBuffers.size(); ++i){
        VkImageMemoryBarrier presentToClearBarrier{
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .pNext = NULL,
            .srcAccessMask = VK_ACCESS_MEMORY_READ_BIT,
            .dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .newLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = m_coreInstance.getSwapchainImage(i),
            .subresourceRange = imageRange
        };

        VkImageMemoryBarrier clearToPresentBarrier{
            .sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER,
            .pNext = NULL,
            .srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT,
            .dstAccessMask = VK_ACCESS_MEMORY_READ_BIT,
            .oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            .newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
            .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
            .image = m_coreInstance.getSwapchainImage(i),
            .subresourceRange = imageRange
        };

        VkResult res = vkBeginCommandBuffer(m_cmdBuffers[i], &bufferBeginInfo);
        VK_CHECK_RESULT(res, "befin command buffer")

        vkCmdPipelineBarrier(m_cmdBuffers[i], VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
             0,
             0, NULL,
             0, NULL,
             1, &presentToClearBarrier);

        vkCmdClearColorImage(m_cmdBuffers[i], m_coreInstance.getSwapchainImage(i), VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &clearColor[i%4], 1, &imageRange);

        vkCmdPipelineBarrier(m_cmdBuffers[i], VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT,
             0,
             0, NULL,
             0, NULL,
             1, &clearToPresentBarrier);

        res = vkEndCommandBuffer(m_cmdBuffers[i]);
        VK_CHECK_RESULT(res, "end command buffer")
    }
    LOG_INFO("APP", "Recorded clear in cmd buffers");
}

void Application::init(const char* name, const int width, const int height){
    m_window.init(name, width, height);
    m_coreInstance.init(name, m_window);
    m_queue = m_coreInstance.getQueue();
    m_numSwapchainImages = m_coreInstance.getSwapchainImagesCount();
    m_vertex = m_coreInstance.createShaderModule("shader.vert", shaderc_vertex_shader);
    m_fragment = m_coreInstance.createShaderModule("shader.frag", shaderc_fragment_shader);
    allocateCommandBuffers();
    recordCommandBuffers();
}

void Application::render(){

}

void Application::run(){
    LOG_INFO("APP", "Entering event loop");
    while (!m_window.shouldClose()){
        m_window.pollEvents();
        render();
    }
    LOG_INFO("APP", "Exiting event loop");
}
