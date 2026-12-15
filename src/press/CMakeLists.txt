add_library(PDFHelpers STATIC
    pdf/PDFSerializer.cpp
    pdf/PDFStructureManager.cpp
    pdf/PDFTextBuffer.cpp
    pdf/PDFXObjectManager.cpp
    pdf/pdf_utils.cpp
)

target_precompile_headers(PDFHelpers REUSE_FROM CorePCH)

target_include_directories(PDFHelpers PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}/pdf
)

target_link_libraries(PDFHelpers PUBLIC
    Utils
    nematex_compile_options
)

add_library(Press STATIC
    outputDriver.cpp
    DVIGenerator.cpp
    PDFGenerator.cpp
    HTMLGeneratorBase.cpp
    HTMLTextBuffer.cpp
    FixedHTMLGenerator.cpp
)

target_include_directories(Press PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/..
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_precompile_headers(Press REUSE_FROM CorePCH)

target_link_libraries(Press PUBLIC
    IR
    PDFHelpers
    PkgConfig::WOFF2
    nematex_compile_options
)
