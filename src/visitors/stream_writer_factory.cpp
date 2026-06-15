#include "stream_writer_factory.h"

hash_stream_writer* stream_writer_factory::create(std::string str, std::unique_ptr<checksum_calculator> calc, std::ostream& out, pauser* p)
{
    for(char& c : str) c = std::tolower(c);

    if(str == "text") return new text_stream_writer(std::move(calc), out, p);
    if(str == "json") return new json_stream_writer(std::move(calc), out, p);

    throw std::invalid_argument("Unsopported format: " + str);
}
std::string stream_writer_factory::get_available()
{
    return "text, json";
}