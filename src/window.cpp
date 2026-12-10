#include "window.hpp"
#include "utils.hpp"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <cstdlib>

void Window::cleanup(){
    if (m_window != nullptr) {
        glfwDestroyWindow(m_window);
        LOG_INFO("WINDOW", "Destroyed window (0x%llx)", (unsigned long long)(uintptr_t)m_window);
        m_window = nullptr;
    } else LOG_INFO("WINDOW", "Skipped destroy (null)");

    if (m_glfwInitialized) {
        glfwTerminate();
        m_glfwInitialized = false;
        LOG_INFO("WINDOW", "GLFW terminated");
    }
}

void Window::glfwErrorCallback(int error, const char* description){
    LOG_ERR("GLFW", "(%d): %s", error, description ? description : "unknown");
}

void Window::glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods){
    (void)scancode;
    (void)mods;
    if ((key == GLFW_KEY_ESCAPE) && (action == GLFW_PRESS)) {
        LOG_INFO("INPUT", "Escape pressed, closing window");
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

void Window::init(const char* name, int width, int height){
    LOG_INFO("WINDOW", "Initializing GLFW...");
    glfwSetErrorCallback(Window::glfwErrorCallback);
    if (!glfwInit()) {
        LOG_ERR("WINDOW", "Failed to initialize GLFW");
        exit(1);
    }
    m_glfwInitialized = true;
    LOG_INFO("WINDOW", "GLFW initialized (version: %s, platform: 0x%x)", glfwGetVersionString(), glfwGetPlatform());

    if (!glfwVulkanSupported()) {
        LOG_ERR("WINDOW", "GLFW: Vulkan not supported");
        glfwTerminate();
        m_glfwInitialized = false;
        exit(1);
    }
    LOG_INFO("WINDOW", "GLFW Vulkan support confirmed");

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    LOG_INFO("WINDOW", "Creating window '%s' (%dx%d)...", name, width, height);
    m_window = glfwCreateWindow(width, height, name, NULL, NULL);
    if (!m_window) {
        LOG_ERR("WINDOW", "Failed to create GLFW window");
        glfwTerminate();
        m_glfwInitialized = false;
        exit(EXIT_FAILURE);
    }
    LOG_INFO("WINDOW", "Created window (0x%llx)", (unsigned long long)(uintptr_t)m_window);
    glfwSetKeyCallback(m_window, Window::glfwKeyCallback);
    LOG_INFO("WINDOW", "Registered key callback");
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(m_window);
}

void Window::pollEvents() const {
    glfwPollEvents();
}

std::vector<const char*> Window::requiredExtensions() const {
    uint32_t glfwExtCount = 0;
    const char** glfwExts = glfwGetRequiredInstanceExtensions(&glfwExtCount);
    if (!glfwExts) {
        LOG_ERR("INSTANCE", "glfwGetRequiredInstanceExtensions failed");
        exit(1);
    }
    LOG_INFO("INSTANCE", "GLFW required extensions (%u):", glfwExtCount);
    for (uint32_t i = 0; i < glfwExtCount; ++i) LOG_RAW("  - %s", glfwExts[i]);
    return std::vector<const char*>(glfwExts, glfwExts + glfwExtCount);
}

VkSurfaceKHR Window::createSurface(VkInstance instance) const {
    LOG_INFO("SURFACE", "Creating window surface (instance=0x%llx, window=0x%llx)...",
        (unsigned long long)(uintptr_t)instance,
        (unsigned long long)(uintptr_t)m_window);
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkResult res = glfwCreateWindowSurface(instance, m_window, NULL, &surface);
    VK_CHECK_RESULT(res, "GLFW surface");
    LOG_INFO("SURFACE", "Window surface created (0x%llx)", (unsigned long long)(uintptr_t)surface);
    return surface;
}

void Window::getFrameBufferSize(int *width, int *height){
    glfwGetFramebufferSize(m_window, width, height);
}
