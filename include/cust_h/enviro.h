#pragma once
#include <GLFW/glfw3.h>

void check_libs();
void general_config();
void init_backends(GLFWwindow* window);
void work(GLFWwindow* window);
void render(GLFWwindow* window);
void cleanup(GLFWwindow* window);