#include "core.hpp"
#include "utils.hpp"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <vulkan/vulkan_core.h>

Core::Core(){ }

Core::~Core(){
    printf("[CORE] Shutting down...\n");
    if (m_surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(m_instance, m_surface, NULL);
        printf("[SURFACE] Destroyed surface (0x%llx)\n", (unsigned long long)(uintptr_t)m_surface);
        m_surface = VK_NULL_HANDLE;
    } else printf("[SURFACE] Skipped destroy (null)\n");

    if (m_instance != VK_NULL_HANDLE) {
        vkDestroyInstance(m_instance, nullptr);
        printf("[INSTANCE] Destroyed instance (0x%llx)\n", (unsigned long long)(uintptr_t)m_instance);
        m_instance = VK_NULL_HANDLE;
    } else printf("[INSTANCE] Skipped destroy (null)\n");

    if (m_window != NULL) {
        glfwDestroyWindow(m_window);
        printf("[WINDOW] Destroyed window (0x%llx)\n", (unsigned long long)(uintptr_t)m_window);
        m_window = NULL;
    } else printf("[WINDOW] Skipped destroy (null)\n");

    glfwTerminate();
    printf("[WINDOW] GLFW terminated\n");
}

void Core::glfwErrorCallback(int error, const char* description){
    fprintf(stderr, "[GLFW ERROR] (%d): %s\n", error, description ? description : "unknown");
}

void Core::glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods){
    (void)scancode;
    (void)mods;
    if ((key == GLFW_KEY_ESCAPE) && (action == GLFW_PRESS)) {
        printf("[INPUT] Escape pressed, closing window\n");
        glfwSetWindowShouldClose(window, GLFW_TRUE);
    }
}

void Core::createWindow(const char *windowName, int width, int height){
    printf("[WINDOW] Initializing GLFW...\n");
    glfwSetErrorCallback(Core::glfwErrorCallback);
    if (!glfwInit()) {
        fprintf(stderr, "[WINDOW] Failed to initialize GLFW\n");
        exit(1);
    }
    printf("[WINDOW] GLFW initialized (version: %s, platform: 0x%x)\n", glfwGetVersionString(), glfwGetPlatform());

    if (!glfwVulkanSupported()) {
        fprintf(stderr, "[WINDOW] GLFW: Vulkan not supported\n");
        glfwTerminate();
        exit(1);
    }
    printf("[WINDOW] GLFW Vulkan support confirmed\n");

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    printf("[WINDOW] Creating window '%s' (%dx%d)...\n", windowName, width, height);
    m_window = glfwCreateWindow(width, height, windowName, NULL, NULL);
    if (!m_window) {
        fprintf(stderr, "[WINDOW] Failed to create GLFW window\n");
        glfwTerminate();
        exit(EXIT_FAILURE);
    }
    printf("[WINDOW] Created window (0x%llx)\n", (unsigned long long)(uintptr_t)m_window);
    glfwSetKeyCallback(m_window, Core::glfwKeyCallback);
    printf("[WINDOW] Registered key callback\n");
}

void Core::createInstance(const char* appName){
    printf("[INSTANCE] Creating Vulkan instance...\n");

    uint32_t loaderApiVersion = VK_API_VERSION_1_0;
    VkResult res = vkEnumerateInstanceVersion(&loaderApiVersion);
    VK_CHECK_RESULT(res, "API version");
    printf("[INSTANCE] Loader API version: %u.%u.%u\n",
        VK_API_VERSION_MAJOR(loaderApiVersion),
        VK_API_VERSION_MINOR(loaderApiVersion),
        VK_API_VERSION_PATCH(loaderApiVersion));

    std::vector<const char*> layers = {
        "VK_LAYER_KHRONOS_validation"
    };

    uint32_t availLayerCount = 0;
    vkEnumerateInstanceLayerProperties(&availLayerCount, nullptr);
    std::vector<VkLayerProperties> availLayers(availLayerCount);
    vkEnumerateInstanceLayerProperties(&availLayerCount, availLayers.data());
    printf("[INSTANCE] Available instance layers (%u):\n", availLayerCount);
    for (const auto& lp : availLayers) printf("  - %s (spec %u.%u.%u)\n", lp.layerName, VK_API_VERSION_MAJOR(lp.specVersion), VK_API_VERSION_MINOR(lp.specVersion), VK_API_VERSION_PATCH(lp.specVersion));

    printf("[INSTANCE] Requested layers (%zu):\n", layers.size());
    for (const char* req : layers) {
        bool found = false;
        for (const auto& lp : availLayers) if (std::strcmp(req, lp.layerName) == 0) { found = true; break; }
        printf("  - %s [%s]\n", req, found ? "FOUND" : "MISSING");
    }

    uint32_t glfwExtCount = 0;
    const char** glfwExts = glfwGetRequiredInstanceExtensions(&glfwExtCount);
    if (!glfwExts) {
        fprintf(stderr, "[INSTANCE] glfwGetRequiredInstanceExtensions failed\n");
        exit(1);
    }
    printf("[INSTANCE] GLFW required extensions (%u):\n", glfwExtCount);
    for (uint32_t i = 0; i < glfwExtCount; ++i) printf("  - %s\n", glfwExts[i]);

    std::vector<const char*> extensions(glfwExts, glfwExts + glfwExtCount);
    // extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
    uint32_t availExtCount = 0;
    vkEnumerateInstanceExtensionProperties(nullptr, &availExtCount, nullptr);
    std::vector<VkExtensionProperties> availExts(availExtCount);
    vkEnumerateInstanceExtensionProperties(nullptr, &availExtCount, availExts.data());
    printf("[INSTANCE] Available instance extensions: %u\n", availExtCount);

    printf("[INSTANCE] Requested extensions (%zu):\n", extensions.size());
    for (const char* req : extensions) {
        bool found = false;
        for (const auto& ep : availExts) if (std::strcmp(req, ep.extensionName) == 0) { found = true; break; }
        printf("  - %s [%s]\n", req, found ? "FOUND" : "MISSING");
    }

    VkApplicationInfo appInfo = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pNext = NULL,
        .pApplicationName = appName,
        .applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .pEngineName = "iyan engine",
        .engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0),
        .apiVersion = VK_API_VERSION_1_0
    };
    printf("[INSTANCE] AppInfo: app='%s', engine='%s', requested API=%u.%u.%u\n",
        appInfo.pApplicationName,
        appInfo.pEngineName,
        VK_API_VERSION_MAJOR(appInfo.apiVersion),
        VK_API_VERSION_MINOR(appInfo.apiVersion),
        VK_API_VERSION_PATCH(appInfo.apiVersion));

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
    res = vkCreateInstance(&instanceInfo, NULL, &m_instance);
    VK_CHECK_RESULT(res, "Create Instance");
    printf("[INSTANCE] Vulkan instance created (0x%llx)\n", (unsigned long long)(uintptr_t)m_instance);
}

void Core::createSurface(){
    printf("[SURFACE] Creating window surface (instance=0x%llx, window=0x%llx)...\n",
        (unsigned long long)(uintptr_t)m_instance,
        (unsigned long long)(uintptr_t)m_window);
    VkResult res = glfwCreateWindowSurface(m_instance, m_window, NULL, &m_surface);
    VK_CHECK_RESULT(res, "GLFW surface");
    printf("[SURFACE] Window surface created (0x%llx)\n", (unsigned long long)(uintptr_t)m_surface);
}

void Core::init(const char* appName, const int width, const int height){
    printf("[CORE] Initializing '%s' (%dx%d)...\n", appName, width, height);
    createWindow(appName, width, height);
    createInstance(appName);
    createSurface();
    printf("[CORE] Initialization complete\n");
}

void Core::run(){
    printf("[CORE] Entering event loop\n");
    while(!glfwWindowShouldClose(m_window)){
        glfwPollEvents();
    }
    printf("[CORE] Exiting event loop\n");
}
