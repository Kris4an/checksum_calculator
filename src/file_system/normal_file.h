#pragma once
#include "concrete_file.h"
#include <fstream>

class normal_file : public concrete_file
{
private:
    std::ifstream stream;
public:
    normal_file(std::filesystem::path p);
    std::ifstream& open() override;
    void close() override;
};