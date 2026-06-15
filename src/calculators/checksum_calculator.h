#pragma once
#include <istream>
#include <string>
#include "../observers/observable.h"

class checksum_calculator : public observable
{
public:
    virtual ~checksum_calculator() = default;
    virtual std::string calculate(std::istream& stream) = 0;
};