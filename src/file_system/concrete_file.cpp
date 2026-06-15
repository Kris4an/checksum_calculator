#include "concrete_file.h"
#include <sys/stat.h>
#include "../visitors/visitor.h"
#include <iostream>

/*std::uintmax_t symlink_size(const std::filesystem::path& p) {
    struct stat sb{};
    if (lstat(p.c_str(), &sb) != 0)
        throw std::system_error(errno, std::generic_category());
    return sb.st_size;
}*/

concrete_file::concrete_file(const path& p) : abstract_file(p)
{
    // //if(is_symlink(p)) m_size = symlink_size(p);
    // //if(!is_symlink(p))
    // if(is_directory(p)) std::cerr << "It's directory!";
    // if(!is_directory(p))m_size = file_size(m_path);
}

std::string concrete_file::to_string()
{
    return "File: " +  std::string(m_path.filename());
}

void concrete_file::attach_visitor(visitor* v)
{
    v->visit(*this);
}

void concrete_file::canonize()
{
    m_path = weakly_canonical(m_path);
}