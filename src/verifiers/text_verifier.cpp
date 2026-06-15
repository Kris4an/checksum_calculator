#include "text_verifier.h"
#include <fstream>
#include <iostream>
#include <sstream>

text_verifier::text_verifier(std::unique_ptr<checksum_calculator> calc)
    : verifier(std::move(calc)) {}

bool text_verifier::verify(std::string file_path)
{
    bool result = true;
    std::stringstream s("a");
    const int hash_length = calculator->calculate(s).size();
    std::ifstream checksum_file(file_path);
    if(!checksum_file.is_open()) 
        throw std::invalid_argument("Could not open file at path: " + file_path);

    std::string line, hash, path;
    while (!checksum_file.eof())
    {
        std::getline(checksum_file, line);
        if(line == "\n" || line.size() == 0) break;

        if(hash_length >= line.size() + 2)
            throw std::invalid_argument("Invalid checksum format");

        hash = line.substr(0, hash_length);
        path = line.substr(hash_length + 2);

        std::ifstream file_to_hash(path);
        if(!file_to_hash.is_open()) 
        {
            std::cout << path << " " << "REMOVED" << std::endl;
            result = false;
        }

        std::string actual_hash = calculator->calculate(file_to_hash);

        if(actual_hash == hash) std::cout << path << " " << "OK" << std::endl;
        else 
        {
            std::cout << path << " " << "MODIFIED" << std::endl;
            result = false;
        }

        file_to_hash.close();
    }

    checksum_file.close();
    return result;
}