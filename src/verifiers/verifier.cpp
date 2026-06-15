#include "verifier.h"

verifier::verifier(std::unique_ptr<checksum_calculator> calc) 
    : calculator(std::move(calc)) {}