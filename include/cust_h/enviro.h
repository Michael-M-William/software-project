#pragma once
#include <GLFW/glfw3.h>

void set_window_icon(GLFWwindow* window, const char* path);//for setting the window icon

void check_libs();
void general_config();
void init_backends(GLFWwindow* window);
void work(GLFWwindow* window);
void render(GLFWwindow* window);
void cleanup(GLFWwindow* window);