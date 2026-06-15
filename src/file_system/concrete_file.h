#pragma once
#include "abstract_file.h"

class concrete_file : public abstract_file
{
public:
    concrete_file(const path& _path);
    std::string to_string() override;
    void attach_visitor(visitor* v) override;
    virtual void canonize();
    virtual std::istream& open() = 0;
    virtual void close() = 0;
};