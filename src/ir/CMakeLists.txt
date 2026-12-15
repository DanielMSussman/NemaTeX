add_library(IR STATIC
    line_store.cpp
    page_ir.cpp
)

target_include_directories(IR PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_precompile_headers(IR REUSE_FROM CorePCH)

target_link_libraries(IR PUBLIC
    Tagging
    Utils
    nematex_compile_options
)
