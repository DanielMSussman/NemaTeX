add_library(State STATIC
    hashtable.cpp
    save_stack.cpp
    stringpool.cpp
    scoped_state_registry.cpp
    semantic_nest.cpp
    tex_memory.cpp
    line_materializer.cpp
    token_store.cpp
    format_patches.cpp
)

target_include_directories(State PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_precompile_headers(State REUSE_FROM CorePCH)
target_link_libraries(State PUBLIC
    nematex_compile_options
    DiagnosticsBase
    IR
    Utils
    Tagging
)

