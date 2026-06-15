#include <fstream>
#include <iostream>
#include "json_verifier.h"
#include "njson/json.hpp" 

using json = nlohmann::json;

json_verifier::json_verifier(std::unique_ptr<checksum_calculator> calc)
    : verifier(std::move(calc)) {}
bool json_verifier::verify(std::string file_path)
{
    bool result = true;
    std::ifstream checksum_file(file_path);

    if(!checksum_file.is_open())
        throw std::invalid_argument("Could not open file at path: " + file_path);

    json data = json::parse(checksum_file);
    checksum_file.close();
    
    for(auto i = data.begin(); i != data.end(); i++)
    {
        std::ifstream file_to_hash(i.key());
        if(!file_to_hash.is_open())
        {
            std::cout << i.key() << " " << "REMOVED" << std::endl;
            result = false;
        }
        
        const std::string quoted_hash = "\"" + calculator->calculate(file_to_hash) + "\"";
        file_to_hash.close();

        if(quoted_hash == i->dump()) std::cout << i.key() << " " << "OK" << std::endl;
        else 
        {
            std::cout << i.key() << " " << "MODIFIED" << std::endl;
            result = false;
        }
    }

    return result;
}