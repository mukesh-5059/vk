#include "app.hpp"
#include "utils.hpp"

Application::Application() {}

Application::~Application(){
    m_coreInstance.cleanup();
    m_window.cleanup();
}

void Application::init(const char* name, const int width, const int height){
    m_window.init(name, width, height);
    m_coreInstance.init(name, m_window);
}

void Application::run(){
    LOG_INFO("APP", "Entering event loop");
    while (!m_window.shouldClose()) m_window.pollEvents();
    LOG_INFO("APP", "Exiting event loop");
}
