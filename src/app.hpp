#pragma once

#include "core.hpp"
#include "window.hpp"
#include <cstdint>
#include <vector>
#include <vulkan/vulkan_core.h>

class Application{
    public:
        Application();
        ~Application();

        void init(const char* name, const int width, const int height);
        void run();
    private:
        void allocateCommandBuffers();
        void recordCommandBuffers();
        void render();

        Core m_coreInstance;
        Window m_window;
        uint32_t m_numSwapchainImages = 0;
        std::vector<VkCommandBuffer> m_cmdBuffers;
        VkQueue m_queue;
        VkShaderModule m_vertex;
        VkShaderModule m_fragment;
};
