#pragma once
#include <chrono>
#include <ostream>
#include "observer.h"

class progress_reporter : public observer
{
private:
    uintmax_t current_bytes_read;
    uintmax_t bytes_processed;
    uintmax_t total_bytes_to_read;
    std::string current_file_string;
    std::ostream& out_stream;
    std::chrono::time_point<std::chrono::steady_clock> first_call;
    double time_remaining;
    bool is_first_call;

    void refresh_display();
public:
    progress_reporter(std::ostream& out);
    void on_charectes_proccess(uintmax_t processed) override;
    void on_new_file(const std::filesystem::path& p) override;
    void set_total(uintmax_t bytes);
    void set_up_memento(memento* m) override;
    void restore(memento* m) override;
};