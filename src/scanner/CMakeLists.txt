add_library(Scanner STATIC
    token_reader.cpp
    token_utils.cpp
    conditional_manager.cpp
    file_manager.cpp
    math_parser.cpp
    macro_expander.cpp
    keyval_utils.cpp
    keyval_engine.cpp
    value_scanner.cpp
)

target_include_directories(Scanner PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
    ${CMAKE_CURRENT_SOURCE_DIR}/../nodes
    ${CMAKE_CURRENT_SOURCE_DIR}/../utility
    ${CMAKE_CURRENT_SOURCE_DIR}/../state
)

target_precompile_headers(Scanner REUSE_FROM CorePCH)

target_link_libraries(Scanner PUBLIC
    Foundry
    Registry
    State
    Math
    DiagnosticsBase
    Utils
    nematex_compile_options
)
