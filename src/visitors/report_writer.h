#pragma once
#include "visitor.h"

class report_writer : public visitor
{
private:
    std::ostream& out_stream;
    void proccess_file(concrete_file& file) override;
public:
    report_writer(std::ostream& out);
    //void visit(const concrete_directory& directory) override;
};