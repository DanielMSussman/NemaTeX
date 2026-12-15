add_library(BoxPacker STATIC
    span_solver.cpp
    tagging_helpers.cpp
    vlist_operations.cpp
    box_packer.cpp
)

target_include_directories(BoxPacker PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
    ${CMAKE_CURRENT_SOURCE_DIR}/../nodes
)

target_precompile_headers(BoxPacker REUSE_FROM CorePCH)

target_link_libraries(BoxPacker PUBLIC
    State
    Foundry
    DiagnosticsBase
    Tagging
    nematex_compile_options
)

