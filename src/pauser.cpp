#include <thread>
#include <chrono>
#include "pauser.h"
#include <iostream>

void pauser::check_for_pause()
{
    // std::this_thread::sleep_for(std::chrono::seconds(2));
    std::string input;

    while (!m_is_paused)
    {
        std::getline(std::cin, input);
        if(proccesing_finished) return;
        if (input == "p" || input == "pause")
        {
            std::lock_guard<std::mutex> lock(mtx);
            m_is_paused = true;
        }
    }
}

bool pauser::is_paused()
{
    std::lock_guard<std::mutex> lock(mtx);
    return m_is_paused;
}

void pauser::set_finished()
{
    proccesing_finished = true;
}

memento* pauser::get_memento()
{
    return &m_memento;
}

void pauser::resume()
{
    std::lock_guard<std::mutex> lock(mtx);
    proccesing_finished = false;
    m_is_paused = false;
}