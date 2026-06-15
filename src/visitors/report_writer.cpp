#include "report_writer.h"

report_writer::report_writer(std::ostream& out) : out_stream(out)
{}

void report_writer::proccess_file(concrete_file& file)
{
    out_stream << "File with size: " << file.size() << ", at path: " << file.get_path().c_str() << '\n';
}
