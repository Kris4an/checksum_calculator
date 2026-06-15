#include "memento.h"

void memento::set_time(std::chrono::time_point<std::chrono::steady_clock> first_call)
{
    time_since_actual_first_call = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - first_call);
}

std::chrono::duration<int64_t, std::micro> memento::get_time()
{
    return time_since_actual_first_call; 
}