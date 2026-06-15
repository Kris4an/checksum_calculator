#include "concrete_directory.h"
#include "../visitors/visitor.h"

concrete_directory::concrete_directory(const path& p, std::vector<abstract_file*> contents) 
    : abstract_file(p), m_contents(contents)
{
    for(size_t i = 0; i < m_contents.size(); ++i)
    {
        m_size += m_contents[i]->size();
    }
}

concrete_directory::~concrete_directory()
{
    for(size_t i = 0; i < m_contents.size(); ++i) delete m_contents.at(i);
}

std::string concrete_directory::to_string()
{
    std::string result =  "Directory at: " + std::string(m_path.c_str());

    for(auto i : m_contents) result += '\n' + i->to_string();

    return result;
}

const std::vector<abstract_file*> concrete_directory::get_contents() const
{
    return m_contents;
}

void concrete_directory::attach_visitor(visitor* v)
{
    v->visit(*this);
}