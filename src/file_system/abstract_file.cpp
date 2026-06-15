#include "abstract_file.h"

abstract_file::abstract_file(const path& p) : m_path(p)
{}

uintmax_t abstract_file::size() const
{
    return m_size;
}

path abstract_file::get_path() const
{
    return m_path;
}