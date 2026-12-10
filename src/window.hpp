#pragma once
#include <GLFW/glfw3.h>
#include <cstdint>
#include <sys/types.h>
#include <vector>
#include <vulkan/vulkan_core.h>

class Window{
    public:
        Window(){}
        ~Window(){}

        void init(const char* name, int width, int height);
        void cleanup();
        bool shouldClose() const;
        void pollEvents() const;
        std::vector<const char*> requiredExtensions() const;
        VkSurfaceKHR createSurface(VkInstance instance) const;
        GLFWwindow* getWindow() const { return m_window; }
        void getFrameBufferSize(int *width, int *height);
    private:
        static void glfwErrorCallback(int error, const char* description);
        static void glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        GLFWwindow* m_window = nullptr;
        bool m_glfwInitialized = false;
};
