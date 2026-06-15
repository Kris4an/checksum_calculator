#include <stdexcept>
#include <memory>
#include "hash_function_factory.h"

std::unique_ptr<Hash> hash_function_factory::create(std::string str)
{
    for(char& c : str) c = std::toupper(c);

    if(str == "CRC32") return std::make_unique<CRC32>();
    if(str == "MD5") return std::make_unique<MD5>();
    if(str == "SHA1") return std::make_unique<SHA1>();
    if(str == "SHA3") return std::make_unique<SHA3>();
    if(str == "SHA256") return std::make_unique<SHA256>();

    throw std::invalid_argument("Hashing function " + str + " is not supported");
}

std::string hash_function_factory::get_available()
{
    return "CRC32, MD5, SHA1, SHA3, SHA256";
}