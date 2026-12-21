#include "stb_image.h"
#include <iostream>
#include <GLFW/glfw3.h>
#include "stb_image.h"
#include "enviro.h"
#include "image.h"
using namespace std;

int main() {
    check_libs();
    general_config();
    
    // Create window with graphics context
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Photo Koshk", nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        return 1;
    }
    set_window_icon(window, "icon.jpeg");
    
    //image i1("eeeim.jpg");
    //image i1;

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync



    init_backends(window);
    work(window);
    cleanup(window);
    
    return 0;
}