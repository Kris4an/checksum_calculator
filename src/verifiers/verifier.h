#pragma once
#include <memory>
#include <string>
#include "calculators/checksum_calculator.h"

class verifier
{
protected:
    std::unique_ptr<checksum_calculator> calculator;
public:
    verifier(std::unique_ptr<checksum_calculator> calc);
    virtual ~verifier() = default;
    virtual bool verify(std::string path) = 0;
};
