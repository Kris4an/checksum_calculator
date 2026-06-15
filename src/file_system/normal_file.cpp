#include "normal_file.h"

normal_file::normal_file(std::filesystem::path p) : concrete_file(p)
{
    m_size = file_size(p);
}

std::ifstream& normal_file::open()
{
    stream.open(m_path);
    if (!stream.is_open())
        throw std::runtime_error("Could not open file at: " + std::string(m_path.c_str()));

    return stream;
}

void normal_file::close()
{
    stream.close();
}