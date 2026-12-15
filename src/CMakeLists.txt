add_library(TeXCore STATIC)

target_include_directories(TeXCore PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/common
    ${CMAKE_CURRENT_SOURCE_DIR}/packaging
    ${CMAKE_CURRENT_SOURCE_DIR}/compositors
    ${CMAKE_CURRENT_SOURCE_DIR}/engine
    ${CMAKE_CURRENT_SOURCE_DIR}/foundry
    ${CMAKE_CURRENT_SOURCE_DIR}/galley
    ${CMAKE_CURRENT_SOURCE_DIR}/hyphenation
    ${CMAKE_CURRENT_SOURCE_DIR}/impositor
    ${CMAKE_CURRENT_SOURCE_DIR}/ir
    ${CMAKE_CURRENT_SOURCE_DIR}/scanner
    ${CMAKE_CURRENT_SOURCE_DIR}/state
    ${CMAKE_CURRENT_SOURCE_DIR}/registry
    ${CMAKE_CURRENT_SOURCE_DIR}/tagging
    ${CMAKE_CURRENT_SOURCE_DIR}/diagnostics
    ${CMAKE_CURRENT_SOURCE_DIR}/utility
    ${CMAKE_CURRENT_SOURCE_DIR}/math
    ${CMAKE_CURRENT_SOURCE_DIR}/formula
    ${CMAKE_CURRENT_SOURCE_DIR}/press
    ${CMAKE_CURRENT_SOURCE_DIR}/press/pdf
)

add_library(CorePCH STATIC empty.cpp)
target_link_libraries(CorePCH PUBLIC nematex_compile_options)
target_include_directories(CorePCH PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/common
    ${CMAKE_CURRENT_SOURCE_DIR}/extern
)
target_precompile_headers(CorePCH PUBLIC 
    <vector> <string> <array> <string_view> <cstdlib> <cstdint> <variant> <memory> <format>
    <map> <deque> <list> <queue> <span>
    <mutex> <condition_variable> <atomic> <functional> <future> 
    <algorithm> <cmath> <chrono> <charconv> <iostream>
    <utility> <type_traits>
    "${CMAKE_CURRENT_SOURCE_DIR}/common/primitive_types.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/common/constants.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/common/enums.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/utility/flat_map.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/state/stringpool.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/nodes/node_views.h"
)

add_subdirectory(utility)
add_subdirectory(tagging)
add_subdirectory(ir)
add_subdirectory(math)
add_subdirectory(packaging)
add_subdirectory(formula)
add_subdirectory(registry)
add_subdirectory(compositors)
add_subdirectory(engine)
add_subdirectory(foundry)
add_subdirectory(galley)
add_subdirectory(hyphenation)
add_subdirectory(impositor)
add_subdirectory(scanner)
add_subdirectory(state)
add_subdirectory(diagnostics)
add_subdirectory(press)

target_precompile_headers(TeXCore REUSE_FROM CorePCH)

target_link_libraries(TeXCore PUBLIC
    nematex_compile_options
    IR
    State
    DiagnosticsBase
    Utils
    Registry
    Hyphenation
    Foundry
    Math
    Compositors
    Formula
    Galley
    Impositor
    Press
    BoxPacker
    Scanner
)
