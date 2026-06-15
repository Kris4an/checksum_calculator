#pragma once
#include "abstract_file_builder.h"

using namespace std::filesystem;

class link_file_builder : public abstract_file_builder
{
private:
    abstract_file* create(const path& p, std::vector<path>& link_history);
public:
    abstract_file* create(const path& p) override;
    link_file_builder(bool absolute_paths);
};
