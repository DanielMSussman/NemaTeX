add_library(Galley STATIC
    knuthPlassOptimizer.cpp
    linebreaking.cpp
)

target_include_directories(Galley PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
    ${CMAKE_CURRENT_SOURCE_DIR}/../nodes
    ${CMAKE_CURRENT_SOURCE_DIR}/../math
)

target_precompile_headers(Galley REUSE_FROM CorePCH)

target_link_libraries(Galley PUBLIC
    BoxPacker
    Hyphenation
    Foundry
    State
    IR
    Math
    DiagnosticsBase
    Utils
    nematex_compile_options
)
