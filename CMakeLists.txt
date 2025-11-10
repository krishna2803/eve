cmake_minimum_required(VERSION 4.1)
project(
  eve
    VERSION 1.0
    LANGUAGES C CXX
)

# for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# c/c++ options
set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_EXTENSIONS ON)

# ccache
find_program(CCACHE_PROGRAM ccache)
set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
set(CMAKE_C_COMPILER_LAUNCHER ${CCACHE_PROGRAM})

set(GLFW_BUILD_DOCS OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_INSTALL OFF)
set(GLFW_BUILD_X11 OFF)
set(BUILD_SHARED_LIBS ON)

# required deps
find_package(Vulkan REQUIRED)
find_package(VulkanMemoryAllocator CONFIG REQUIRED)

# use lld
set(CMAKE_LINKER_TYPE LLD)

# add subdirectories
add_subdirectory(include/glfw)
add_subdirectory(include/volk)

# imgui sources
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/include/imgui)

set(IMGUI_SOURCES
  ${IMGUI_DIR}/imgui.cpp
  ${IMGUI_DIR}/imgui_demo.cpp # optional
  ${IMGUI_DIR}/imgui_draw.cpp
  ${IMGUI_DIR}/imgui_tables.cpp
  ${IMGUI_DIR}/imgui_widgets.cpp
  # GLFW + Vulkan
  ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
  ${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp
  ${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp
)

# build imgui lib
add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(
  imgui
    PUBLIC
      ${IMGUI_DIR}
      ${IMGUI_DIR}/backends
      ${IMGUI_DIR}/misc/cpp
)
target_link_libraries(
  imgui
    PUBLIC
      glfw
      Vulkan::Vulkan
)

# sources
file(GLOB_RECURSE PROJECT_SOURCES "src/*.cc")

# main bin
add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})


# config
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)

target_compile_options(
  ${PROJECT_NAME}
    PRIVATE
      -Wall
      -Wextra
      -Werror
      # -O3
)

# headers
target_include_directories(
  ${PROJECT_NAME}
    PRIVATE
      ${CMAKE_SOURCE_DIR}/include
      ${CMAKE_SOURCE_DIR}/src 
)

# link libs
target_link_libraries(
  ${PROJECT_NAME}
    PRIVATE
      glfw
      imgui
      Vulkan::Vulkan
      volk
)
# ninja build / make build
add_custom_target(build
  DEPENDS
    ${PROJECT_NAME}
  COMMENT "Building ${PROJECT_NAME}"
)
