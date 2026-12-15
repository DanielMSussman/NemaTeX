setup_test_fixture(
    NAME Setup_MathTagging
    FIXTURE_NAME MathTaggingFiles
    ARGS "math_tagging;-p;-c=0;--fmt=ua2plain"
    OUT_FILE ${NEMATEX_TEST_OUTPUT_DIR}/mathtagging.out
    MOVE_SRC math_tagging.pdf
    MOVE_DST ${NEMATEX_TEST_OUTPUT_DIR}/math_tagging.pdf
)

add_test(
    NAME Tagging_MathStructure
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/verify_math_tagging.py
            ${NEMATEX_TEST_OUTPUT_DIR}/math_tagging.pdf
            ${CMAKE_CURRENT_SOURCE_DIR}/reference_math_tagging.json
            ${NEMATEX_TEST_OUTPUT_DIR}/math_tagging_structure.out
)
set_tests_properties(Tagging_MathStructure PROPERTIES
    FIXTURES_REQUIRED MathTaggingFiles
)

add_test(
    NAME Tagging_MathContentStream
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/verify_content_stream.py
            ${NEMATEX_TEST_OUTPUT_DIR}/math_tagging.pdf
            --tagged
            --output-log ${NEMATEX_TEST_OUTPUT_DIR}/math_tagging_content_stream.out
)
set_tests_properties(Tagging_MathContentStream PROPERTIES
    FIXTURES_REQUIRED MathTaggingFiles
)

setup_test_fixture(
    NAME Setup_ContentStreamTagging
    FIXTURE_NAME ContentStreamTaggingFiles
    ARGS "content_stream_tagging;-p;-c=0;--fmt=ua2plain"
    OUT_FILE ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_tagging.out
    MOVE_SRC content_stream_tagging.pdf
    MOVE_DST ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_tagging.pdf
)

add_test(
    NAME Tagging_ContentStream
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/verify_content_stream.py
            ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_tagging.pdf
            --tagged
            --check-structure
            --check-word-spaces
            --output-log ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_tagging_verify.out
)
set_tests_properties(Tagging_ContentStream PROPERTIES
    FIXTURES_REQUIRED ContentStreamTaggingFiles
)

setup_test_fixture(
    NAME Setup_ContentStreamUntagged
    FIXTURE_NAME ContentStreamUntaggedFiles
    ARGS "content_stream_untagged;-p;-c=0;--fmt=ua2plain"
    OUT_FILE ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_untagged.out
    MOVE_SRC content_stream_untagged.pdf
    MOVE_DST ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_untagged.pdf
)

add_test(
    NAME Tagging_ContentStreamUntagged
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/verify_content_stream.py
            ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_untagged.pdf
            --untagged
            --check-word-spaces
            --check-soft-hyphens
            --output-log ${NEMATEX_TEST_OUTPUT_DIR}/content_stream_untagged_verify.out
)
set_tests_properties(Tagging_ContentStreamUntagged PROPERTIES
    FIXTURES_REQUIRED ContentStreamUntaggedFiles
)
