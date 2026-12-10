#include "app.hpp"
#include "utils.hpp"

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

void Application::init(const char* name, const int width, const int height){
    m_window.init(name, width, height);
    m_coreInstance.init(name, m_window);
    m_numSwapchainImages = m_coreInstance.getImagesCount();
    allocateCommandBuffers();
}

void Application::run(){
    LOG_INFO("APP", "Entering event loop");
    while (!m_window.shouldClose()) m_window.pollEvents();
    LOG_INFO("APP", "Exiting event loop");
}
