#pragma once
#include "text_stream_writer.h"
#include "json_stream_writer.h"

class stream_writer_factory
{
public:
    static hash_stream_writer* create(std::string str, std::unique_ptr<checksum_calculator> calc, std::ostream& out, pauser* p);
    static std::string get_available();
};