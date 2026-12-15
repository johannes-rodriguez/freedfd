add_executable(test_ieee754_eval test_ieee754_eval.cpp)
target_link_libraries(test_ieee754_eval PRIVATE freedfd_core)
add_test(NAME ieee754_eval COMMAND test_ieee754_eval)

add_executable(test_model_execution test_model_execution.cpp)
target_link_libraries(test_model_execution PRIVATE freedfd_core)
add_test(NAME model_execution COMMAND test_model_execution)

add_executable(test_dfd_serializer test_dfd_serializer.cpp)
target_link_libraries(test_dfd_serializer PRIVATE freedfd_core)
target_compile_definitions(test_dfd_serializer PRIVATE
    FREEDFD_EXAMPLES_DIR="${CMAKE_SOURCE_DIR}/examples"
)
add_test(NAME dfd_serializer COMMAND test_dfd_serializer)

add_executable(test_integration_examples test_integration_examples.cpp)
target_link_libraries(test_integration_examples PRIVATE freedfd_core)
target_compile_definitions(test_integration_examples PRIVATE
    FREEDFD_EXAMPLES_DIR="${CMAKE_SOURCE_DIR}/examples"
)
add_test(NAME integration_examples COMMAND test_integration_examples)