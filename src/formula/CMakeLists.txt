add_library(Formula STATIC
    math_alphabets.cpp
    mathlist.cpp
    math_parameters.cpp
    math_box_builder.cpp
)

target_include_directories(Formula PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/common
)

target_precompile_headers(Formula REUSE_FROM CorePCH)
target_link_libraries(Formula PUBLIC
    Galley
    Impositor
    BoxPacker
    Scanner
    Foundry
    State
    Tagging
    Math
    DiagnosticsBase
    Utils
    nematex_compile_options
)
