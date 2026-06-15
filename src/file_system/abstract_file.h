#pragma once
#include <filesystem>

using namespace std::filesystem;

class visitor;

class abstract_file
{
protected:
   path m_path;
   uintmax_t m_size = 0;
public:
    abstract_file(const path& p);
    virtual ~abstract_file() = default;
    uintmax_t size() const;
    path get_path() const;
    virtual std::string to_string() = 0;
    virtual void attach_visitor(visitor* v) = 0;
};
