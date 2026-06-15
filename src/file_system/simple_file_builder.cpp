#include <vector>
#include <stdexcept>
#include "simple_file_builder.h"
#include "concrete_file.h"
#include "concrete_directory.h"
#include "normal_file.h"
#include "link_file.h"
#include <iostream>

using namespace std::filesystem;

abstract_file* simple_file_builder::create(const path& p)
{
    if(is_symlink(p))
    { 
        concrete_file* file_ptr = new link_file(p);
        if(canonize_paths) file_ptr->canonize();
        return file_ptr;
    }

    if(!exists(p)) 
    {
        throw std::invalid_argument("Invalid path: " + std::string(p.c_str()));
    }

    if(is_regular_file(p))
    {
        concrete_file* file_ptr = new normal_file(p);
        if(canonize_paths) file_ptr->canonize();
        return file_ptr;
    }
    if(is_directory(p))
    {
        std::vector<abstract_file*> contents;
        for(auto const& dir_entry : directory_iterator(p))
        {
            contents.push_back(create(dir_entry.path()));
        }
        return new concrete_directory(p, contents);
    }

    return nullptr;
}

simple_file_builder::simple_file_builder(bool absolute_paths) 
    : abstract_file_builder(absolute_paths) {}