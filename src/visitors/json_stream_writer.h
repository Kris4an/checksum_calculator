#pragma once
#include "hash_stream_writer.h"

class json_stream_writer : public hash_stream_writer
{
private:
    bool first_print = true;
    void format_print(const std::string& digest, const std::string& file_path) override;
public:
    json_stream_writer(std::unique_ptr<checksum_calculator> calc, std::ostream& out, pauser* p);
};