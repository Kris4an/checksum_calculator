#pragma once
#include "verifier.h"

class json_verifier : public verifier
{
public:
    json_verifier(std::unique_ptr<checksum_calculator> calc);
    bool verify(std::string path) override;
};