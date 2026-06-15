#include <fstream>
#include <stdio.h>
#include "catch2/catch_all.hpp"
#include "verifiers/text_verifier.h"
#include "calculators/general_checksum_calculator.h"
#include "calculators/hash_function_factory.h"


TEST_CASE("Verifier confirms output from md5sum")
{
    const std::string resource_directory_path(TEST_RESOURCE_DIR);
    std::string command = "md5sum " + resource_directory_path+"/simple_directory/* -b >> " + resource_directory_path+"/md5sumChecksums.txt";

    system(command.c_str());

    text_verifier verifier(std::make_unique<general_checksum_calculator>(hash_function_factory::create("md5")));

    bool result = verifier.verify(resource_directory_path + "/md5sumChecksums.txt");

    REQUIRE(result);
}