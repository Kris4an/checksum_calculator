#include "catch2/catch_all.hpp"
#include "visitors/text_stream_writer.h"
#include "file_system/simple_file_builder.h"
#include "file_system/link_file_builder.h"
#include "calculators/general_checksum_calculator.h"
#include "calculators/hash_function_factory.h"
#include <fstream>
#include <stdio.h>
#include <iostream>

TEST_CASE("md5sum confirms hash_stream_writer results")
{
    const std::string resource_directory_path(TEST_RESOURCE_DIR);
    simple_file_builder builder(false);
    abstract_file* tree = builder.create(resource_directory_path + "/normal_directory");
    std::ofstream output(resource_directory_path + "/data.txt");
    text_stream_writer writer(std::make_unique<general_checksum_calculator>(hash_function_factory::create("md5")), output, nullptr);
    tree->attach_visitor(&writer);

    std::string command = "md5sum --status -c " + resource_directory_path + "/data.txt 2>&1";
    //system(command.c_str());
    FILE* stream = popen(command.c_str(), "r");
    char r[64];
    std::string result;
    while(fgets(r, 64, stream)) result += r;

    //std::cout << result << " " << result.size();
    int status = pclose(stream);
    REQUIRE(result.empty());
    REQUIRE(status == 0);

    delete tree;
}

TEST_CASE("md5sum confirms hash_stream_writer results on link_directory2")
{
    const std::string resource_directory_path(TEST_RESOURCE_DIR);
    link_file_builder builder(false);
    abstract_file* tree = builder.create(resource_directory_path + "/link_directory2");
    std::ofstream output(resource_directory_path + "/data2.txt");
    text_stream_writer writer(std::make_unique<general_checksum_calculator>(hash_function_factory::create("md5")), output, nullptr);
    tree->attach_visitor(&writer);

    std::string command = "md5sum --status -c " + resource_directory_path + "/data2.txt 2>&1";
    //system(command.c_str());
    FILE* stream = popen(command.c_str(), "r");
    char r[64];
    std::string result;
    while(fgets(r, 64, stream)) result += r;

    //std::cout << result << " " << result.size();
    int status = pclose(stream);
    REQUIRE(result.empty());
    REQUIRE(status == 0);

    delete tree;
}

TEST_CASE("sha1sum confirms hash_stream_writer results on link_directory")
{
    const std::string resource_directory_path(TEST_RESOURCE_DIR);
    link_file_builder builder(false);
    abstract_file* tree = builder.create(resource_directory_path + "/link_directory");
    std::ofstream output(resource_directory_path + "/data3.txt");
    text_stream_writer writer(std::make_unique<general_checksum_calculator>(hash_function_factory::create("sha1")), output, nullptr);
    tree->attach_visitor(&writer);

    std::string command = "sha1sum --status -c " + resource_directory_path + "/data3.txt 2>&1";
    //system(command.c_str());
    FILE* stream = popen(command.c_str(), "r");
    char r[64];
    std::string result;
    while(fgets(r, 64, stream)) result += r;

    //std::cout << result << " " << result.size();
    int status = pclose(stream);
    REQUIRE(result.empty());
    REQUIRE(status == 0);

    delete tree;
}