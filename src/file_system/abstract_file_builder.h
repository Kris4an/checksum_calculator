#pragma once
#include <filesystem>
#include "abstract_file.h"

class abstract_file_builder
{
protected:
    bool canonize_paths;
public:
    abstract_file_builder(bool canon_p);
    virtual abstract_file* create(const std::filesystem::path& p) = 0;
    virtual ~abstract_file_builder() = default;
};
