# Executable target for the unit tests
add_executable(unit-tests)

target_link_libraries(
    unit-tests
    PRIVATE
        samplelib
        tclap_lib
        hashing_algorithms
        json_lib
        Catch2::Catch2WithMain
)

target_sources(
    unit-tests
    PRIVATE
        "test_calculator.cpp"
        "test_hash_stream_writer.cpp"
        "test_file_builder.cpp"
        "test_verifier.cpp"
)

target_compile_definitions(unit-tests PRIVATE
    TEST_RESOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/resource"
)

# Automatically register all tests
catch_discover_tests(unit-tests ADD_TAGS_AS_LABELS)
