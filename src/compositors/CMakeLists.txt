add_library(Compositors STATIC
    alignmentBuilder.cpp
    paragraphBuilder.cpp
    boxBuilder.cpp
)

target_include_directories(Compositors PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
    ${CMAKE_CURRENT_SOURCE_DIR}/../nodes
)

target_precompile_headers(Compositors REUSE_FROM CorePCH)

target_link_libraries(Compositors PUBLIC
    Galley
    Impositor
    BoxPacker
    Scanner
    Foundry
    State
    Tagging
    DiagnosticsBase
    Utils
    nematex_compile_options
)
