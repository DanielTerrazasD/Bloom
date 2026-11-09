# Create the executable
add_executable(engine_tests engine_tests.cpp)

# Link dependencies
target_link_libraries(engine_tests PRIVATE GTest::gtest_main bloom::core)

# Compile-time definitions
target_compile_definitions(engine_tests PRIVATE BLOOM_PROJECT_VERSION="${Bloom_VERSION}")

include(GoogleTest)                 # Load CMake GoogleTest module for test discovery and integration
gtest_discover_tests(engine_tests)  # Automatically discover and register tests in the engine_tests executable

# Custom target to run all tests using CTest.
# This target allows running all tests with a single command: `cmake --build . --target run_tests`
add_custom_target(run_tests
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS engine_tests
    USES_TERMINAL
)