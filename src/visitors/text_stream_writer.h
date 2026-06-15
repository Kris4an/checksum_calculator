#pragma once
#include "hash_stream_writer.h"

class text_stream_writer : public hash_stream_writer
{
private:
    void format_print(const std::string& digest, const std::string& file_path) override;
public:
    text_stream_writer(std::unique_ptr<checksum_calculator> calc, std::ostream& out, pauser* p);
};