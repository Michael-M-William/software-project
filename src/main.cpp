#include "stb_image.h"
#include <iostream>
#include <GLFW/glfw3.h>
<<<<<<< HEAD
#include "stb_image.h"
=======
//custum libs
>>>>>>> efd7e33696c8066d9a0ec56bb969b203767b423c
#include "enviro.h"
using namespace std;

int main() {
    check_libs();
    general_config();
    
    // Create window with graphics context
    GLFWwindow* window = glfwCreateWindow(1280, 720, "best image editor ever", nullptr, nullptr);
    if (window == nullptr) {
        glfwTerminate();
        return 1;
    }
    
<<<<<<< HEAD
=======
    image i1("eeeim.jpg");
    

>>>>>>> efd7e33696c8066d9a0ec56bb969b203767b423c
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync



    init_backends(window);
    work(window);
    cleanup(window);
    
    return 0;
}