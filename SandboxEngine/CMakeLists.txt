cmake_minimum_required(VERSION 3.16)

project(SandboxEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Disable unnecessary GLFW components
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "Don't build GLFW examples")
set(GLFW_BUILD_TESTS OFF CACHE BOOL "Don't build GLFW tests")
set(GLFW_BUILD_DOCS OFF CACHE BOOL "Don't build GLFW docs")
set(GLFW_BUILD_SHARED_LIBS OFF CACHE BOOL "Build GLFW as a static library")

# Add GLFW as a submodule
add_subdirectory(external/GLFW)

# Add GLAD
add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)

# Add spdlog
add_subdirectory(external/spdlog)

# Add Assimp as a submodule
add_subdirectory(external/assimp)

# Connect OpenGL
find_package(OpenGL REQUIRED)

# Engine sources
file(GLOB_RECURSE ENGINE_SOURCES
    src/Core/*.cpp src/Core/*.h
    src/Graphics/*.cpp src/Graphics/*.h
    src/Backends/OpenGL/*.cpp src/Backends/OpenGL/*.h
    src/Renderer/*.cpp src/Renderer/*.h
    src/Scenes/*.cpp src/Scenes/*.h
    src/Utils/Logger/*.cpp src/Utils/Logger/*.h
    src/Utils/Filesystem/*.cpp src/Utils/Filesystem/*.h
    src/Tests/*.cpp src/Tests/*.h
)

# Organize files into groups (Visual Studio folders)
foreach(FILE_PATH ${ENGINE_SOURCES})
    file(RELATIVE_PATH GROUP_PATH "${CMAKE_SOURCE_DIR}/src" "${FILE_PATH}")
    string(REGEX REPLACE "(.*)/.*" "\\1" GROUP_NAME "${GROUP_PATH}")
    source_group("${GROUP_NAME}" FILES "${FILE_PATH}")
endforeach()

# Add the SandboxEngine executable file
add_executable(SandboxEngine 
    src/source.cpp
    ${ENGINE_SOURCES}
)

# Add precompiled header
target_precompile_headers(SandboxEngine PRIVATE src/pch.h)

# Apply UTF-8 flag for MSVC
if (MSVC)
    target_compile_options(SandboxEngine PRIVATE /utf-8)
endif()

# Linking with GLFW, GLAD, spdlog, OpenGL and assimp
target_link_libraries(SandboxEngine PRIVATE glfw glad spdlog::spdlog OpenGL::GL assimp)

# Connecting the include directory
target_include_directories(SandboxEngine PRIVATE 
    src
    external/GLFW/include
    external/glad/include
    external/glm
    external/stb_image
    external/nlohmann_json/include
    external/spdlog/include
	external/assimp/include
)

# Platform-dependent linking
if (WIN32)
    target_link_libraries(SandboxEngine PRIVATE opengl32)
elseif (APPLE)
    find_library(COCOA_LIBRARY Cocoa REQUIRED)
    find_library(IOKIT_LIBRARY IOKit REQUIRED)
    find_library(CORE_FOUNDATION_LIBRARY CoreFoundation REQUIRED)
    target_link_libraries(SandboxEngine PRIVATE ${COCOA_LIBRARY} ${IOKIT_LIBRARY} ${CORE_FOUNDATION_LIBRARY})
elseif (UNIX AND NOT APPLE)
    find_package(X11 REQUIRED)
    target_link_libraries(SandboxEngine PRIVATE dl X11 pthread)
endif()

# If GLFW is built as a shared library
if (GLFW_BUILD_SHARED_LIBS)
    add_custom_command(TARGET SandboxEngine POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:glfw>
        $<TARGET_FILE_DIR:SandboxEngine>)
endif()
