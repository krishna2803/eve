set(
  EVE_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/core/engine.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/core/vma_impl.cc
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/logger.cc
)

add_library(eve_lib STATIC ${EVE_SOURCES})
target_link_libraries(eve_lib PUBLIC eve_headers external)
