#pragma once
#include <memory>
#include "../../lib/hashing_algorithms/hash.h"
#include "checksum_calculator.h"

class general_checksum_calculator : public checksum_calculator
{
private:
    std::unique_ptr<Hash> hashFunction; 
public:
    general_checksum_calculator(std::unique_ptr<Hash> func);
    std::string calculate(std::istream& stream) override;
};
