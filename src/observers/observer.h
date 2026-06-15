#pragma once
#include <filesystem>
#include "memento.h"

class observer
{
public:
    virtual void on_charectes_proccess(uintmax_t proccessed) = 0;
    virtual void on_new_file(const std::filesystem::path& p) = 0;
    virtual void set_up_memento(memento* m) = 0;
    virtual void restore(memento* m) = 0;
    virtual ~observer() = default;
};