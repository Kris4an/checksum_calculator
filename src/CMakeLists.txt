# Sample static library
add_library(samplelib STATIC)

set_target_properties(samplelib PROPERTIES OUTPUT_NAME "sample")

target_link_libraries(samplelib PRIVATE json_lib)

target_sources(
    samplelib
    PRIVATE
        "calculators/checksum_calculator.h"
        "calculators/general_checksum_calculator.cpp"
        "calculators/general_checksum_calculator.h"
        "calculators/hash_function_factory.cpp"
        "calculators/hash_function_factory.h"
        "file_system/abstract_file_builder.h"
        "file_system/abstract_file_builder.cpp"
        "file_system/abstract_file.cpp"
        "file_system/abstract_file.h"
        "file_system/concrete_directory.cpp"
        "file_system/concrete_directory.h"
        "file_system/concrete_file.cpp"
        "file_system/concrete_file.h"
        "file_system/link_file_builder.cpp"
        "file_system/link_file_builder.h"
        "file_system/simple_file_builder.cpp"
        "file_system/simple_file_builder.h"
        "observers/observable.cpp"
        "observers/observable.h"
        "observers/observer.h"
        "observers/progress_reporter.cpp"
        "observers/progress_reporter.h"
        "visitors/hash_stream_writer.cpp"
        "visitors/hash_stream_writer.h"
        "visitors/json_stream_writer.cpp"
        "visitors/json_stream_writer.h"
        "visitors/report_writer.cpp"
        "visitors/report_writer.h"
        "visitors/stream_writer_factory.cpp"
        "visitors/stream_writer_factory.h"
        "visitors/text_stream_writer.cpp"
        "visitors/text_stream_writer.h"
        "visitors/visitor.cpp"
        "visitors/visitor.h"
        "pauser.h"
        "pauser.cpp"
        "memento.cpp"
        "memento.h"
        "verifiers/verifier.h"
        "verifiers/verifier.cpp"
        "verifiers/text_verifier.h"
        "verifiers/text_verifier.cpp"
        "verifiers/json_verifier.h"
        "verifiers/json_verifier.cpp"
        "file_system/normal_file.h"
        "file_system/normal_file.cpp"
        "file_system/link_file.h"
        "file_system/link_file.cpp"
        
)


# Executable target for the application
add_executable(application)

set_target_properties(application PROPERTIES OUTPUT_NAME "checksum_calculator")

target_link_libraries(
    application
    PRIVATE
        json_lib
        samplelib
        tclap_lib
        hashing_algorithms
)


target_sources(
    application
    PRIVATE
        "application.cpp"
)