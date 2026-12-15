add_library(Math STATIC
    float_evaluator.cpp
)

target_include_directories(Math PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
)

target_precompile_headers(Math REUSE_FROM CorePCH)
target_link_libraries(Math PUBLIC nematex_compile_options)
