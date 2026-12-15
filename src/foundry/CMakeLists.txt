add_library(Foundry STATIC
    fontHelpers.cpp
    FontStore.cpp
    LegacyFont.cpp
    opentype_shared_metrics.cpp
    OpenTypeFont.cpp
    opentype_math.cpp
    opentype_embedding.cpp
    FontSubsetter.cpp
    ClassicLigKernShaper.cpp
    fontManager.cpp
    typeface_registry.cpp
)

target_include_directories(Foundry PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
    ${CMAKE_CURRENT_SOURCE_DIR}/../state
    ${CMAKE_CURRENT_SOURCE_DIR}/../utility
    ${CMAKE_CURRENT_SOURCE_DIR}/../diagnostics
    ${CMAKE_CURRENT_SOURCE_DIR}/../nodes
)

target_precompile_headers(Foundry REUSE_FROM CorePCH)

target_link_libraries(Foundry PUBLIC
    State
    DiagnosticsBase
    Math
    PkgConfig::HarfBuzz
    PkgConfig::WOFF2
    Utils
    nematex_compile_options
)
