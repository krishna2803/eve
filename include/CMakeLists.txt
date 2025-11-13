add_subdirectory(external)

add_library(eve_headers INTERFACE)

target_include_directories(
  eve_headers
    INTERFACE
      ${CMAKE_CURRENT_SOURCE_DIR}/eve
      ${CMAKE_CURRENT_SOURCE_DIR}/external
)

target_link_libraries(eve_headers INTERFACE external)
