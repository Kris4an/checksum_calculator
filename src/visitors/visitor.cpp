#include "visitor.h"

void visitor::visit(concrete_file& file)
{
    proccess_file(file);
}

void visitor::visit(concrete_directory& directory)
{
    for(auto i : directory.get_contents()) i->attach_visitor(this);
}