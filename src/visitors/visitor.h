#pragma once
#include <ostream>
#include "../file_system/concrete_file.h"
#include "../file_system/concrete_directory.h"

class visitor
{
private:
    virtual void proccess_file(concrete_file& file) = 0;
public:
    virtual ~visitor() = default;
    virtual void visit(concrete_file& file);
    virtual void visit(concrete_directory& directory);  
};