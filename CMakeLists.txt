cmake_minimum_required(VERSION 4.0)
project(eve VERSION 1.0 LANGUAGES C CXX)

# for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# c/c++ standards
set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS ON)

# ccache
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
  set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
  set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

# required packages
find_package(Vulkan REQUIRED)
find_package(VulkanMemoryAllocator CONFIG REQUIRED)

# global compile options
# add_compile_options(-march=native -mtune=native)

# use lld
set(CMAKE_LINKER_TYPE LLD)

# compile time definitions
add_compile_definitions(ASSET_DIR="${CMAKE_SOURCE_DIR}/assets")

# dynamic linking
set(BUILD_SHARED_LIBS OFF)

# output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

# add subdirectories
add_subdirectory(include)
add_subdirectory(assets/shaders)
add_subdirectory(src)
