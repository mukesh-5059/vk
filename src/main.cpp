#include <GL/gl.h>
#include <GLFW/glfw3.h>
#include "app.hpp"

int main() {
    Application app;
    app.init("iyan", 1920, 1080);
    app.run();
    return 0;
}
