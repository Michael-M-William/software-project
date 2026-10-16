#include "ui.h"
#include "imgui.h"
#include <iostream>

// -- drowing ui --
void draw_ui() {
    ImGui::Begin("nnnnnnnnnnnnnnnnnnnnnn    ");
    ImGui::Text("Our ImGui and stb_image project is set up!");
    if (ImGui::Button("Click Me")) {
        std::cout << "Button clicked!\n";
    }
    ImGui::End();
}