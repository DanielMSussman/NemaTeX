# these tests generate and compare pageIR from a few tests... 
setup_test_fixture(
    NAME Setup_GentlePhase3
    FIXTURE_NAME GentlePhase3Files
    ENVIRONMENT "NEMATEX_TRIP_TEST=1"
    ARGS "--null;--dump-page-ir=${NEMATEX_TEST_OUTPUT_DIR}/gentle_ir.txt;&plain gentle"
    OUT_FILE ${NEMATEX_TEST_OUTPUT_DIR}/gentle.fot
)

compare_output_test(PageIR_gentle gentle_ir.txt gentle_ir.txt ../CompareNonNormalizedFiles.cmake GentlePhase3Files)

setup_test_fixture(
    NAME Setup_UA2Gentle
    FIXTURE_NAME UA2GentleFiles
    ENVIRONMENT "NEMATEX_TRIP_TEST=1"
    ARGS "--null;--dump-page-ir=${NEMATEX_TEST_OUTPUT_DIR}/ua2gentle_ir.txt;--fmt=ua2plain;ua2gentle"
    OUT_FILE ${NEMATEX_TEST_OUTPUT_DIR}/ua2gentle.out
)

compare_output_test(PageIR_ua2gentle ua2gentle_ir.txt ua2gentle_ir.txt ../CompareNonNormalizedFiles.cmake UA2GentleFiles)

# other pageIR things
setup_test_fixture(
    NAME Setup_ImagesPageIR
    FIXTURE_NAME ImagesPageIRFiles
    ARGS "--null;--dump-page-ir=${NEMATEX_TEST_OUTPUT_DIR}/test_images_ir.txt;--fmt=plain;test_images"
    OUT_FILE ${NEMATEX_TEST_OUTPUT_DIR}/test_images.fot
)

compare_output_test(PageIR_images test_images_ir.txt test_images_ir.txt ../CompareNonNormalizedFiles.cmake ImagesPageIRFiles)

add_executable(test_bidi_page_emitter test_bidi_page_emitter.cpp)
target_include_directories(test_bidi_page_emitter PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(test_bidi_page_emitter PRIVATE
    Impositor
    nematex_compile_options
    nematex_test_utils
)
add_test(NAME Test_BidiPageEmitter COMMAND test_bidi_page_emitter)

add_test(
    NAME PageIR_BidiShipout
    COMMAND ${CMAKE_COMMAND}
        -DNEMATEX_EXE=$<TARGET_FILE:nematex>
        -DPLAIN_FMT=${CMAKE_BINARY_DIR}/plain.fmt
        -DTEST_DIR=${CMAKE_BINARY_DIR}/bidi_shipout_test
        -P ${CMAKE_CURRENT_SOURCE_DIR}/test_bidi_shipout.cmake
)

add_executable(test_ir_line_store test_ir_line_store.cpp)
target_include_directories(test_ir_line_store PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
target_link_libraries(test_ir_line_store PRIVATE
    State
    IR
    Utils
    nematex_compile_options
    nematex_test_utils
)
add_test(NAME Test_IRLineStore COMMAND test_ir_line_store)
