#include "general_checksum_calculator.h"

general_checksum_calculator::general_checksum_calculator(std::unique_ptr<Hash> func)
    : hashFunction(std::move(func)) {}
    
std::string general_checksum_calculator::calculate(std::istream& stream)
{
    hashFunction->reset();

    stream.seekg(0, std::ios::end);
    std::streamsize size = stream.tellg();
    stream.seekg(0, std::ios::beg);

    const int buffer_size = 1024 * 10; //10KB
    char buffer[buffer_size];

    uintmax_t read = 0;
    while(read + buffer_size <= size)
    {
        stream.read(buffer, buffer_size);

        hashFunction->add(buffer, buffer_size);

        for(auto i : subscribers) i->on_charectes_proccess(buffer_size);

        read += buffer_size;
    }

    if(read < size)
    {
        const int dif = size - read;
        stream.read(buffer, dif);
        hashFunction->add(buffer, dif);
        for(auto i : subscribers) i->on_charectes_proccess(dif);
    }

    return hashFunction->getHash();
}