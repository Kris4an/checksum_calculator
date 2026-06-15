#pragma once
#include "verifier.h"

class text_verifier : public verifier
{
public:
    text_verifier(std::unique_ptr<checksum_calculator> calc);
    bool verify(std::string path) override;
};