add_library(Tagging STATIC
    tagging_context.cpp
    indexed_sibling_tree.cpp
    tags.cpp
    tagging_schema.cpp
)

target_include_directories(Tagging PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_precompile_headers(Tagging REUSE_FROM CorePCH)
target_link_libraries(Tagging PUBLIC Utils nematex_compile_options)
target_link_libraries(TeXCore PUBLIC
    Tagging
)
