cmake_minimum_required(VERSION 3.10)
project(software-project CXX)

set(CMAKE_CXX_STANDARD 17)

# Find the MSYS2 GLFW package
find_package(glfw3 REQUIRED)

# Collect core ImGui sources + backend files
file(GLOB IMGUI_SOURCES 
    libs/imgui/*.cpp
    libs/imgui/*.h
)

add_executable(${PROJECT_NAME} 
    src/main.cpp 
    ${IMGUI_SOURCES}
)

<<<<<<< HEAD
target_include_directories(${PROJECT_NAME} PRIVATE 
    include
    libs/imgui
=======
target_include_directories(PhotoEditor PRIVATE
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
>>>>>>> parent of b15c695 (Configure cross-platform Dear ImGui build)
)

# Link GLFW and OpenGL
target_link_libraries(${PROJECT_NAME} PRIVATE 
    glfw3
    opengl32
)