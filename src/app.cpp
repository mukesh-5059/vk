#include "app.hpp"
#include "utils.hpp"
#include <cstdint>
#include <vulkan/vulkan_core.h>

Application::Application() {}

Application::~Application(){
    m_coreInstance.freeCmdBuffers(m_numSwapchainImages, m_cmdBuffers.data());
    m_coreInstance.cleanup();
    m_window.cleanup();
}

void Application::allocateCommandBuffers(){
    m_cmdBuffers.resize(m_numSwapchainImages);
    m_coreInstance.allocateCmdBuffers(m_numSwapchainImages, m_cmdBuffers.data());
}

void Application::recordCommandBuffers(){
    VkClearColorValue clearColor{{1.0f, 0.0f, 1.0f, 0.0f }};

    VkImageSubresourceRange imageRange{
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1,
    };

    for(long unsigned i = 0; i < m_cmdBuffers.size(); ++i){
        VkCommandBufferBeginInfo bufferBeginInfo{
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
            .pNext = NULL,
            .flags = 0,
            .pInheritanceInfo = NULL //used by secondary cmd buffers
        };
        VkResult res = vkBeginCommandBuffer(m_cmdBuffers[i], &bufferBeginInfo);
        VK_CHECK_RESULT(res, "befin command buffer")

        vkCmdClearColorImage(m_cmdBuffers[i], m_coreInstance.getSwapchainImage(i), VK_IMAGE_LAYOUT_GENERAL, &clearColor, 1, &imageRange);

        res = vkEndCommandBuffer(m_cmdBuffers[i]);
        VK_CHECK_RESULT(res, "end command buffer")
    }
    LOG_INFO("APP", "Recorded clear in cmd buffers");
}

void Application::init(const char* name, const int width, const int height){
    m_window.init(name, width, height);
    m_coreInstance.init(name, m_window);
    m_numSwapchainImages = m_coreInstance.getSwapchainImagesCount();
    allocateCommandBuffers();
    recordCommandBuffers();
}

void render(){}

void Application::run(){
    LOG_INFO("APP", "Entering event loop");
    while (!m_window.shouldClose()){
        m_window.pollEvents();
        render();
    }
    LOG_INFO("APP", "Exiting event loop");
}
