cmake_minimum_required(VERSION 3.10)
project(software-project CXX)

set(CMAKE_CXX_STANDARD 17)

# Find the GLFW package cross-platform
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

target_include_directories(${PROJECT_NAME} PRIVATE 
    include
    libs/imgui
)

# Platform-specific libraries linking
if(WIN32)
    # Windows (MSYS2 / MinGW) linking
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        glfw3
        opengl32
    )
elseif(APPLE)
    # macOS linking (requires OpenGL and Apple system frameworks)
    find_package(OpenGL REQUIRED)
    find_library(COCOA_FRAMEWORK Cocoa REQUIRED)
    find_library(IOKIT_FRAMEWORK IOKit REQUIRED)
    find_library(COREVIDEO_FRAMEWORK CoreVideo REQUIRED)

    target_link_libraries(${PROJECT_NAME} PRIVATE 
        glfw3
        OpenGL::GL
        ${COCOA_FRAMEWORK}
        ${IOKIT_FRAMEWORK}
        ${COREVIDEO_FRAMEWORK}
    )
endif()