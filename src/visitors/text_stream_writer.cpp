#include "text_stream_writer.h"

text_stream_writer::text_stream_writer(std::unique_ptr<checksum_calculator> calc, std::ostream& out, pauser* p) 
    : hash_stream_writer(std::move(calc), out, p) {}

void text_stream_writer::format_print(const std::string& digest, const std::string& file_path)
{
    out_stream << digest << " *" << file_path << std::endl;
}