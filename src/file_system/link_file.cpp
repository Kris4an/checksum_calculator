#include "link_file.h"
#include <sys/stat.h>
#include <iostream>

std::uintmax_t symlink_size(const std::filesystem::path& p) {
    struct stat sb{};
    if (lstat(p.c_str(), &sb) != 0)
        throw std::system_error(errno, std::generic_category());
    return sb.st_size;
}

link_file::link_file(std::filesystem::path p) : concrete_file(p) 
{
    m_size = symlink_size(p);
    std::cout << '\n' << m_path.string() << " " << is_symlink(p) << std::endl << std::endl;
}

std::istream& link_file::open()
{
    std::cout << '\n' << is_symlink(m_path) << " - " << m_path.string()  << std::endl<< std::endl;
    stream = std::stringstream{
        read_symlink(m_path).string()
    };

    return stream;
}

void link_file::close() {}

void link_file::canonize()
{
    
}