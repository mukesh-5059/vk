#pragma once
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
#include <GL/gl.h>
#include <GLFW/glfw3.h>

class Core{
    public:
        Core();
        ~Core();

        void init(const char* appName, const int width, const int height);
        void run();
    private:
        static void glfwKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
        void createWindow(const char* windowName, int width, int height);
        void createInstance(const char* appName);
        VkInstance m_instance = NULL;
        GLFWwindow* m_window = NULL;
};
