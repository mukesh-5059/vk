#include "core.hpp"
#include "utils.hpp"
#include <cstdio>
#include <cstdlib>
#include <vector>

Core::Core(){ }

Core::~Core(){
    vkDestroyInstance(m_instance, nullptr);
    glfwTerminate();
}

void Core::glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods){
    if((key == GLFW_KEY_ESCAPE) && (action == GLFW_PRESS)) glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void Core::createWindow(const char *windowName, int width, int height){
    if (!glfwInit()) {
        printf("Failed to initialize GLFW\n");
        exit(1);
    }
    printf("GLFW initialized\n");

    if (!glfwVulkanSupported()) {
        printf("GLFW: Vulkan not supported\n");
        glfwTerminate();
        exit(1);
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    m_window = glfwCreateWindow(width, height, windowName, NULL, NULL);
    if(!m_window){
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    glfwSetKeyCallback(m_window, Core::glfwKeyCallback);
}

void Core::createInstance(const char* appName){
    std::vector<const char*> layers = {
        "VK_LAYER_KHRONOS_validation"
    };

    std::vector<const char*> extensions = {
        VK_KHR_SURFACE_EXTENSION_NAME,
#if defined (__linux__)
        "VK_KHR_surface",
        "VK_KHR_wayland_surface",
#endif
        VK_EXT_DEBUG_UTILS_EXTENSION_NAME,
        VK_EXT_DEBUG_REPORT_EXTENSION_NAME
    };

    VkApplicationInfo appInfo = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pNext = NULL,
        .pApplicationName = appName,
        .applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .pEngineName = "iyan engine",
        .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .apiVersion = VK_API_VERSION_1_0
    };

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
    VkResult res = vkCreateInstance(&instanceInfo, NULL, &m_instance);
    VK_CHECK_RESULT(res, "Create Instance");
    printf("Vlukan instance created successfully.\n");
}

void Core::init(const char* appName, const int width, const int height){
    createWindow(appName, width, height);
    createInstance(appName);
}

void Core::run(){
    while(!glfwWindowShouldClose(m_window)){
        glfwPollEvents();
    }
}
