#pragma once
#include <vector>
#include <string>
#include <chrono>

class memento
{
    std::chrono::duration<int64_t, std::micro> time_since_actual_first_call;
public:
    void set_time(std::chrono::time_point<std::chrono::steady_clock> first_call);
    std::chrono::duration<int64_t, std::micro> get_time();
};