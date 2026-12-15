add_library(Registry STATIC
    assetManager.cpp
    fileRegistry.cpp
    write_stream_manager.cpp
    stb_image_impl.cpp
)

target_include_directories(Registry PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/src
)

target_precompile_headers(Registry REUSE_FROM CorePCH)

target_link_libraries(Registry PUBLIC Utils DiagnosticsBase nematex_compile_options)
