#pragma once
#include <vector>
#include "abstract_file.h"

class concrete_directory : public abstract_file
{
private:
    std::vector<abstract_file*> m_contents;
public:
    concrete_directory(const path& p, std::vector<abstract_file*> contents);
    ~concrete_directory();
    std::string to_string() override;
    const std::vector<abstract_file*> get_contents() const;
    virtual void attach_visitor(visitor* v) override;
};
