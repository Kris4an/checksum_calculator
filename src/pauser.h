#pragma once
#include <mutex>
#include <atomic>
#include "memento.h"

class pauser
{
private:
    std::mutex mtx;
    std::atomic<bool> proccesing_finished = false;
    memento m_memento;
    bool m_is_paused = false;
public:
    void check_for_pause();
    bool is_paused();
    void resume();
    void set_finished();
    memento* get_memento();
};