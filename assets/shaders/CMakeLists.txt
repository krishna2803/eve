find_program(GLSL_VALIDATOR glslangValidator)
find_program(DXC_COMPILER dxc)

if(NOT GLSL_VALIDATOR OR NOT DXC_COMPILER)
  message(WARNING "Missing shader compilers. GLSL: ${GLSL_VALIDATOR}, DXC: ${DXC_COMPILER}")
  return()
endif()

# glsl sources
file(GLOB_RECURSE GLSL_SOURCE_FILES
  "${CMAKE_CURRENT_SOURCE_DIR}/*.frag.glsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.vert.glsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.comp.glsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.geom.glsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.tesc.glsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.tese.glsl"
)

# hlsl sources
file(GLOB_RECURSE HLSL_SOURCE_FILES
  "${CMAKE_CURRENT_SOURCE_DIR}/*.vert.hlsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.frag.hlsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.comp.hlsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.geom.hlsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.tesc.hlsl"
  "${CMAKE_CURRENT_SOURCE_DIR}/*.tese.hlsl"
)

# hlsl compile options
function(get_shader_stage SHADER_PATH OUT_STAGE OUT_PROFILE)
  get_filename_component(SHADER_NAME ${SHADER_PATH} NAME)
  
  if(SHADER_NAME MATCHES "\\.vert\\.hlsl$")
    set(${OUT_STAGE} "vs" PARENT_SCOPE)
    set(${OUT_PROFILE} "vs_6_8" PARENT_SCOPE)
  elseif(SHADER_NAME MATCHES "\\.frag\\.hlsl$")
    set(${OUT_STAGE} "ps" PARENT_SCOPE)
    set(${OUT_PROFILE} "ps_6_8" PARENT_SCOPE)
  elseif(SHADER_NAME MATCHES "\\.comp\\.hlsl$")
    set(${OUT_STAGE} "cs" PARENT_SCOPE)
    set(${OUT_PROFILE} "cs_6_8" PARENT_SCOPE)
  elseif(SHADER_NAME MATCHES "\\.geom\\.hlsl$")
    set(${OUT_STAGE} "gs" PARENT_SCOPE)
    set(${OUT_PROFILE} "gs_6_8" PARENT_SCOPE)
  elseif(SHADER_NAME MATCHES "\\.tesc\\.hlsl$")
    set(${OUT_STAGE} "hs" PARENT_SCOPE)
    set(${OUT_PROFILE} "hs_6_8" PARENT_SCOPE)
  elseif(SHADER_NAME MATCHES "\\.tese\\.hlsl$")
    set(${OUT_STAGE} "ds" PARENT_SCOPE)
    set(${OUT_PROFILE} "ds_6_8" PARENT_SCOPE)
  else()
    message(FATAL_ERROR "Unknown HLSL shader type: ${SHADER_NAME}")
  endif()
endfunction()

set(SHADER_OUTPUT_DIR ${CMAKE_BINARY_DIR}/shaders)
file(MAKE_DIRECTORY ${SHADER_OUTPUT_DIR})

# compile glsl shaders
foreach(GLSL ${GLSL_SOURCE_FILES})
  get_filename_component(FILE_NAME ${GLSL} NAME)
  set(SPIRV "${SHADER_OUTPUT_DIR}/${FILE_NAME}.spv")
  
  add_custom_command(
    OUTPUT ${SPIRV}
    COMMAND ${GLSL_VALIDATOR} -V ${GLSL} -o ${SPIRV}
    DEPENDS ${GLSL}
  )
  list(APPEND SPIRV_FILES ${SPIRV})
endforeach()

# compile hlsl shaders
foreach(HLSL ${HLSL_SOURCE_FILES})
  get_filename_component(FILE_NAME ${HLSL} NAME)
  set(SPIRV "${SHADER_OUTPUT_DIR}/${FILE_NAME}.spv")
  
  get_shader_stage(${HLSL} SHADER_STAGE SHADER_PROFILE)
  
  add_custom_command(
    OUTPUT ${SPIRV}
    COMMAND ${DXC_COMPILER} -T ${SHADER_PROFILE} -E main -spirv -O3 -Qstrip_debug ${HLSL} -Fo ${SPIRV}
    DEPENDS ${HLSL}
  )
  list(APPEND SPIRV_FILES ${SPIRV})
endforeach()

# custom target to compile shaders
add_custom_target(shaders ALL DEPENDS ${SPIRV_FILES})
