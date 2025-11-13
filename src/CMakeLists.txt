# src/Cmakelists.txt

# main binary
add_executable(${PROJECT_NAME} main.cc)

# pre-compile headers
target_precompile_headers(${PROJECT_NAME} PUBLIC
  <optional>
  <string>
  <vector>
  <vulkan/vulkan.h>
  <vulkan/vulkan.hpp>
  <vulkan/vulkan_raii.hpp>
)

# compilation options
target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_23)
set_target_properties(${PROJECT_NAME} PROPERTIES
  UNITY_BUILD ON
  RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

target_compile_options(${PROJECT_NAME} PRIVATE
  -Wall
  -Wextra
  -Werror
)

# include paths
target_include_directories(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}
  ${STB_INCLUDE_DIR}
)

# link libraries
target_link_libraries(${PROJECT_NAME} PRIVATE eve_lib)

# subdirectories
add_subdirectory(eve)
