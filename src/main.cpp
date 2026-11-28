#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include <cstdlib>
#include <iostream>
#include "core.hpp"

int main() {
    Core app;
    app.init("iyan", 1920, 1080);
    app.run();
    return 0;
}
