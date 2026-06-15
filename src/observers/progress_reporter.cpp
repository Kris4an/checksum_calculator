#include "progress_reporter.h"
#include <format>

namespace ch = std::chrono;

progress_reporter::progress_reporter(std::ostream &out)
    : out_stream(out), bytes_processed(0), total_bytes_to_read(0), current_bytes_read(0),
      time_remaining(0), is_first_call(false) {}

void progress_reporter::on_charectes_proccess(uintmax_t processed)
{
    current_bytes_read += processed;
    bytes_processed += processed;

    if (is_first_call)
    {
        is_first_call = false;
        first_call = ch::steady_clock::now();
        refresh_display();
        return;
    }

    ch::time_point<ch::steady_clock> now = ch::steady_clock::now();

    const ch::duration<int64_t, std::micro> interval = ch::duration_cast<ch::microseconds>(now - first_call);

    time_remaining = static_cast<double>(total_bytes_to_read - bytes_processed) / (bytes_processed / (static_cast<double>(interval.count()) / 1000000.0));

    refresh_display();
}

void progress_reporter::on_new_file(const std::filesystem::path &p)
{
    current_file_string = p.filename(); //p.string();
    current_bytes_read = 0;
    refresh_display();
}

void progress_reporter::refresh_display()
{
    const double percent = 100.0 * (static_cast<double>(bytes_processed)) / static_cast<double>(total_bytes_to_read);

    if(percent > 100) time_remaining = 0;

    out_stream << "\033[2K\rCompleted: "
               << std::format("{:.2f}%", percent)
               << " Estimated time remaining: " << std::format("{:.2f}s", time_remaining)
               << " Processing file: " << current_file_string << "... "
               << current_bytes_read << " byte(s) read."
               << std::flush;
}

void progress_reporter::set_total(uintmax_t bytes)
{
    total_bytes_to_read = bytes;
    bytes_processed = 0;
    current_bytes_read = 0;
    is_first_call = true;
}

void progress_reporter::set_up_memento(memento* m)
{
    m->set_time(first_call);
}

void progress_reporter::restore(memento* m)
{
    first_call = ch::steady_clock::now() - m->get_time();
};