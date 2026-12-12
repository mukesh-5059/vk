cmake_minimum_required(VERSION 3.16)
project(vk VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(Vulkan_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/includes")
find_package(Vulkan REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(SHADERC REQUIRED IMPORTED_TARGET shaderc)

set(GLFW_STATIC_LIB "${CMAKE_CURRENT_SOURCE_DIR}/../../Libraries/glfw-3.4/build/src/libglfw3.a")
if(NOT EXISTS "${GLFW_STATIC_LIB}")
    message(FATAL_ERROR "Static GLFW library not found at ${GLFW_STATIC_LIB}")
endif()

file(GLOB_RECURSE VK_SOURCES CONFIGURE_DEPENDS src/*.cpp)

add_executable(vk ${VK_SOURCES})

target_compile_options(vk PRIVATE -Wall -Wextra -Wpedantic)
target_compile_definitions(vk PRIVATE GLFW_INCLUDE_VULKAN)

target_include_directories(vk PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/dependencies/includes"
    "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(vk PRIVATE
    "${GLFW_STATIC_LIB}"
    Vulkan::Vulkan
    PkgConfig::SHADERC
    dl
    pthread
    m
)
