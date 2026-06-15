#include "catch2/catch_all.hpp"
#include "file_system/simple_file_builder.h"
#include "file_system/link_file_builder.h"
#include "file_system/concrete_file.h"
#include "file_system/concrete_directory.h"
#include <iostream>

TEST_CASE("Simple file builder works on simple directory")
{
    std::string simple_dir_path(TEST_RESOURCE_DIR);
    simple_dir_path+="/simple_directory";

    simple_file_builder builder(false);

    std::filesystem::path p(simple_dir_path);
    abstract_file* tree = builder.create(p);

    REQUIRE(tree->size() == 387104);

    concrete_directory* dir = nullptr;
    dir = dynamic_cast<concrete_directory*>(tree);
    REQUIRE(dir);

    REQUIRE(dir->get_contents().size() == 3);

    delete tree;
}

TEST_CASE("Simple file builder works on link_directory")
{
    std::string simple_dir_path(TEST_RESOURCE_DIR);
    simple_dir_path+="/link_directory";

    simple_file_builder builder(false);

    std::filesystem::path p(simple_dir_path);
    concrete_directory* tree = dynamic_cast<concrete_directory*>(builder.create(p));

    //std::cout << tree->to_string();

    REQUIRE(tree);
    REQUIRE(tree->get_contents().size() == 3);
    REQUIRE(tree->size() == 93);


    delete tree;
}

TEST_CASE("Link file builder works on link_directory")
{
    std::string simple_dir_path(TEST_RESOURCE_DIR);
    simple_dir_path+="/link_directory";

    link_file_builder builder(false);

    std::filesystem::path p(simple_dir_path);
    concrete_directory* tree = dynamic_cast<concrete_directory*>(builder.create(p));

    //std::cout << tree->to_string();

    REQUIRE(tree);
    REQUIRE(tree->get_contents().size() == 3);
    REQUIRE(tree->size() > 1024 * 1024);


    delete tree;
}