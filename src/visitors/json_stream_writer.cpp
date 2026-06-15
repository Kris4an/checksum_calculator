#include "json_stream_writer.h"
#include <format>
//#include "njson/json.hpp" 
//using json = nlohmann::json;

json_stream_writer::json_stream_writer(std::unique_ptr<checksum_calculator> calc, std::ostream& out, pauser* p) 
    : hash_stream_writer(std::move(calc), out, p) 
{
    out_stream << "{\n\n}" << std::flush;
    out_stream.seekp(2, std::ios::beg);
}

void json_stream_writer::format_print(const std::string& digest, const std::string& file_path)
{
    std::string entry = std::format("    \"{}\" : \"{}\"", (file_path), (digest));
    if(first_print) first_print = false;
    else entry = ",\n" + entry;
    out_stream << entry << "\n}" << std::flush;
    out_stream.seekp(-2, std::ios::end);
}