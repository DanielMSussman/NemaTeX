add_executable(test_float_evaluator test_float_evaluator.cpp)

target_include_directories(test_float_evaluator PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/math
)

target_link_libraries(test_float_evaluator PRIVATE
    Math
    nematex_compile_options
    nematex_test_utils
)

add_test(NAME Test_FloatEvaluator COMMAND test_float_evaluator)

add_executable(test_math_alphabets test_math_alphabets.cpp)
target_include_directories(test_math_alphabets PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/formula
)
target_link_libraries(test_math_alphabets PRIVATE
    Formula
    nematex_compile_options
    nematex_test_utils
)
add_test(NAME Test_MathAlphabets COMMAND test_math_alphabets)

add_primitive_test(FloatEval floateval NewPrimitives)
add_primitive_test(FloatEvalD floatevald NewPrimitives)
add_primitive_test(KeyParse keyparse NewPrimitives)
add_primitive_test(KeyEngine keyengine NewPrimitives)

add_test(
    NAME LaTeX_L3Keys
    COMMAND ${CMAKE_COMMAND}
        -DNEMATEX_EXE=$<TARGET_FILE:nematex>
        -DLATEX_FMT=${CMAKE_BINARY_DIR}/latex.fmt
        -DTEST_DIR=${CMAKE_BINARY_DIR}/l3keys_test
        -P ${CMAKE_CURRENT_SOURCE_DIR}/test_latex_l3keys.cmake
)
