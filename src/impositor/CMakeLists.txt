add_library(Impositor STATIC
    page_emitter.cpp
    rtl_reflector.cpp
    shipout.cpp
    page_committer.cpp
    pagebuilder.cpp
)

target_include_directories(Impositor PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
    ${CMAKE_CURRENT_SOURCE_DIR}/../nodes
    ${CMAKE_CURRENT_SOURCE_DIR}/../math
)

target_precompile_headers(Impositor REUSE_FROM CorePCH)

target_link_libraries(Impositor PUBLIC
    BoxPacker
    Scanner
    Press
    IR
    Foundry
    State
    Tagging
    DiagnosticsBase
    Utils
    nematex_compile_options
)
