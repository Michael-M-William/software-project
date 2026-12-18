#include "enviro.h"
#include "ui_state.h"
#include "CME_GUI.h"
#include "ui_buttons.h"
#include "ui_shapes.h" 
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include "ui.h"

#include "stb_image.h" 
#include <GLFW/glfw3.h>

using namespace std;

const char* glsl_version = "#version 330";

static void glfw_error_callback(int error, const char* description) {
    cerr << "GLFW Error " << error << ": " << description << "\n";
}

//-- set up enviroment --
void check_libs() {
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit()) {
        cerr << "\n\nGLFW ERROR";
        exit(1); 
    }
    IMGUI_CHECKVERSION();
}
void general_config() {
    // Decide GL+GLSL versions (OpenGL 3.3 Core)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // gui config
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();

ImFontConfig cfg;
cfg.Flags |= ImFontFlags_NoLoadError;      // لو الملف مش موجود ما يوقفش البرنامج
ImFont* font = io.Fonts->AddFontFromFileTTF("fonts/Inter-Regular.ttf", 22.0f, &cfg);          // خط جنب البرنامج
if (!font) font = io.Fonts->AddFontFromFileTTF("C:/Windows/Fonts/segoeui.ttf", 22.0f, &cfg);   // بديل موجود على أي ويندوز
    
    ImGui::StyleColorsDark();
}

// -- backend set up --
void init_backends(GLFWwindow* window) {
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version); 

    // Enable transparency
    // useful for layers , painting and selection mask display
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}


void work(GLFWwindow* window) {
    // Main loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Draw UI Elements
        draw_ui();

        render(window);
    }
}

void render(GLFWwindow* window) {
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
}


// -- ending --
void cleanup(GLFWwindow* window) {
    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();
}



// -- set window icon --
void set_window_icon(GLFWwindow* window, const char* path) {
    if (!window || !path) return;

    int w = 0, h = 0, channels = 0;

    unsigned char* pixels = stbi_load(path, &w, &h, &channels, 4);
    if (!pixels) {
        cerr << "Failed to load window icon from: " << path << "\n";
        return;
    }

    GLFWimage icon;
    icon.width = w;
    icon.height = h;
    icon.pixels = pixels;

    glfwSetWindowIcon(window, 1, &icon);
    stbi_image_free(pixels);
}