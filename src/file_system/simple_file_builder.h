#pragma once
#include "abstract_file_builder.h"

class simple_file_builder : public abstract_file_builder
{
public:
    abstract_file* create(const std::filesystem::path& p) override;
    simple_file_builder(bool absolute_paths);
};