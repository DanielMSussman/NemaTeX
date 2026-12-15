add_library(DiagnosticsBase STATIC
    reporter.cpp
    logger.cpp
    expressiveHelpers.cpp
    tex_formatter.cpp
)

target_precompile_headers(DiagnosticsBase REUSE_FROM CorePCH)

target_include_directories(DiagnosticsBase PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(DiagnosticsBase PUBLIC nematex_compile_options)

target_sources(TeXCore PRIVATE
    knuthReporter.cpp
    displayPrinter.cpp
    expressiveReporter.cpp
    expressiveDisplayPrinter.cpp
)
