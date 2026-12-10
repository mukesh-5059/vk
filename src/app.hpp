#pragma once

#include "core.hpp"
#include "window.hpp"

class Application{
    public:
        Application();
        ~Application();

        void init(const char* name, const int width, const int height);
        void run();
    private:
        Core m_coreInstance;
        Window m_window;
        
};