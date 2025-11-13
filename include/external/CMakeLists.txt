# include/external/cmake

# fastgltf options
set(FASTGLTF_COMPILE_AS_CPP20 ON)

# GLFW options
set(GLFW_BUILD_DOCS OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_INSTALL OFF)
set(GLFW_BUILD_X11 OFF)

# GLM options
set(GLM_ENABLE_CXX_20 ON)
set(GLM_BUILD_TESTS OFF)
set(GLM_ENABLE_LANG_EXTENSIONS ON)
set(GLM_ENABLE_FAST_MATH OFF)

# GLM opt flags
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-mavx2" COMPILER_SUPPORTS_AVX2)
check_cxx_compiler_flag("-mavx" COMPILER_SUPPORTS_AVX)
check_cxx_compiler_flag("-msse4.2" COMPILER_SUPPORTS_SSE42)

if(COMPILER_SUPPORTS_AVX2)
  set(GLM_ENABLE_SIMD_AVX2 ON)
elseif(COMPILER_SUPPORTS_AVX)
  set(GLM_ENABLE_SIMD_AVX ON)
elseif(COMPILER_SUPPORTS_SSE42)
  set(GLM_ENABLE_SIMD_SSE4_2 ON)
endif()

# Add external library subdirectories
add_subdirectory(fastgltf)
add_subdirectory(glfw)
add_subdirectory(glm)
add_subdirectory(quill)
add_subdirectory(rapidobj)
add_subdirectory(vk-bootstrap)

# stb_image.h
set(STB_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/stb PARENT_SCOPE)

# ImGUI compilation
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/imgui)

add_library(
  imgui
    SHARED
      ${IMGUI_DIR}/imgui.cpp
      ${IMGUI_DIR}/imgui_demo.cpp
      ${IMGUI_DIR}/imgui_draw.cpp
      ${IMGUI_DIR}/imgui_tables.cpp
      ${IMGUI_DIR}/imgui_widgets.cpp
      ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
      ${IMGUI_DIR}/backends/imgui_impl_vulkan.cpp
      ${IMGUI_DIR}/misc/cpp/imgui_stdlib.cpp
)

target_include_directories(
  imgui
    PUBLIC
      ${IMGUI_DIR}
      ${IMGUI_DIR}/backends
      ${IMGUI_DIR}/misc/cpp
)

target_link_libraries(imgui PUBLIC glfw Vulkan::Vulkan)
target_compile_definitions(imgui PRIVATE IMGUI_IMPL_GLFW_DISABLE_X11)

# quill
target_compile_options(quill INTERFACE "-march=native" "-mtune=native")
set(QUILL_X86ARCH ON)

add_library(external INTERFACE)
target_link_libraries(
  external
    INTERFACE
      fastgltf
      glfw
      glm
      GPUOpen::VulkanMemoryAllocator
      imgui
      quill::quill
      vk-bootstrap::vk-bootstrap
      Vulkan::Vulkan
)
