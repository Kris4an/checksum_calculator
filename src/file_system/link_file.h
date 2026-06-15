#pragma once
#include "concrete_file.h"
#include "sstream"

class link_file : public concrete_file
{
private:
    std::stringstream stream;
public:
    link_file(std::filesystem::path p);
    std::istream& open() override;
    void close() override;
    void canonize() override;
};