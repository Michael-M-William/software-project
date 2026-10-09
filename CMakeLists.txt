cmake_minimum_required(VERSION 3.10)
project(SoftwareProject CXX)

set(CMAKE_CXX_STANDARD 17)

# Add ImGui sources
file(GLOB IMGUI_SOURCES 
    libs/imgui/*.cpp
    libs/imgui/*.h
)

add_executable(${PROJECT_NAME} 
    src/main.cpp 
    ${IMGUI_SOURCES}
)

# Include directories for headers
target_include_directories(${PROJECT_NAME} PRIVATE 
    include
    libs/imgui
)