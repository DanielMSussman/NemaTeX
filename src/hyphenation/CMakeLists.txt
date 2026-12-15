add_library(Hyphenation STATIC
    trie.cpp
    LiangHyphenator.cpp
    LegacyReconstituter.cpp
    OTFReconstituter.cpp
)
target_include_directories(Hyphenation PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../common
)
target_precompile_headers(Hyphenation REUSE_FROM CorePCH)
target_link_libraries(Hyphenation PUBLIC
    nematex_compile_options
    State
    Foundry
    DiagnosticsBase
)

