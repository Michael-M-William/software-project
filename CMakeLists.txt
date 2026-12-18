cmake_minimum_required(VERSION 3.10)
project(software-project CXX)

set(CMAKE_CXX_STANDARD 17)

# Disable unnecessary GLFW options to make building faster
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

# Tell CMake to build GLFW from your local libs folder
add_subdirectory(libs/glfw-3.5.1)


# Collect core ImGui sources + backend files
file(GLOB IMGUI_SOURCES 
    libs/imgui/*.cpp
    libs/imgui/*.h
)


# Collect all source files from src/ (including stb_image.cpp and main.cpp)
file(GLOB SRC_FILES 
    src/*.cpp
)

# Collect custom source files from include/cust_h/
file(GLOB CUST_SOURCES 
    include/cust_h/*.cpp
    include/cust_h/*.h
)

# Collect custom source files from include/classes/
file(GLOB CUST_classes 
    include/classes/*.cpp
    include/classes/*.h
)

file(GLOB CUST_toolboxs 

    include/classes/toolboxs/*.cpp
    include/classes/toolboxs/*h
)

add_executable(${PROJECT_NAME}
    ${SRC_FILES}
    ${IMGUI_SOURCES}
    ${CUST_SOURCES}
    ${CUST_toolboxs}
    ${CUST_classes}
    app.rc


)

target_include_directories(${PROJECT_NAME} PRIVATE
    include
    include/cust_h
    include/classes
    include/classes/toolboxs
    libs/imgui
)
# target_include_directories(PhotoEditor PRIVATE
#     ${IMGUI_DIR}
#     ${IMGUI_DIR}/backends
# )

# Platform-specific libraries linking
if(WIN32)
    # Link local glfw target and Windows OpenGL
    target_link_libraries(${PROJECT_NAME} PRIVATE 
        glfw
        opengl32
        comdlg32
    )
elseif(APPLE)
    # Link local glfw target and macOS frameworks
    find_package(OpenGL REQUIRED)
    find_library(COCOA_FRAMEWORK Cocoa REQUIRED)
    find_library(IOKIT_FRAMEWORK IOKit REQUIRED)
    find_library(COREVIDEO_FRAMEWORK CoreVideo REQUIRED)

    target_link_libraries(${PROJECT_NAME} PRIVATE 
        glfw
        OpenGL::GL
        ${COCOA_FRAMEWORK}
        ${IOKIT_FRAMEWORK}
        ${COREVIDEO_FRAMEWORK}
    )
endif()


set_target_properties(${PROJECT_NAME} PROPERTIES OUTPUT_NAME "PHotO KOshK")

# Copy icon.jpeg to the build directory after building the target
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/icon.jpeg"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/icon.jpeg"
)

