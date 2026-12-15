set(UNI_ALGO_HEADER_ONLY ON CACHE BOOL "" FORCE)
set(UNI_ALGO_INSTALL OFF CACHE BOOL "" FORCE)
add_subdirectory(${CMAKE_SOURCE_DIR}/extern/uni-algo ${CMAKE_BINARY_DIR}/extern/uni-algo EXCLUDE_FROM_ALL)
target_compile_definitions(uni-algo INTERFACE
    UNI_ALGO_DISABLE_COLLATE
    UNI_ALGO_DISABLE_NFKC_NFKD
    UNI_ALGO_DISABLE_SEGMENT_WORD
    UNI_ALGO_DISABLE_SEGMENT_GRAPHEME
)
target_link_libraries(uni-algo INTERFACE nematex_compile_options)

add_library(Utils STATIC
    compression_utils.cpp
    file_utils.cpp
    md5.cpp
    knuth_prng.cpp
    unicode_utils.cpp
)

target_include_directories(Utils PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)
target_precompile_headers(Utils REUSE_FROM CorePCH)
target_link_libraries(Utils PUBLIC nematex_compile_options libdeflate::libdeflate_static FileIndex uni-algo::uni-algo)

set_source_files_properties(file_utils.cpp PROPERTIES
    SKIP_PRECOMPILE_HEADERS ON
)

set_property(SOURCE file_utils.cpp APPEND PROPERTY
    COMPILE_DEFINITIONS
    PROJECT_ROOT_DIR="${CMAKE_SOURCE_DIR}"
    LOCAL_ASSET_INDEX_PATH="${LOCAL_INDEX_BIN}"
    ${TEXLIVE_COMPILE_DEF}
)
