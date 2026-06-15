#include "hash_stream_writer.h"
#include <fstream>
#include "../observers/progress_reporter.h"
#include <iostream>
#include <pauser.h>

hash_stream_writer::hash_stream_writer(std::unique_ptr<checksum_calculator> calc, std::ostream &out, pauser *p)
    : calculator(std::move(calc)), out_stream(out), m_pauser(p) {}

void hash_stream_writer::proccess_file(concrete_file &file)
{
    std::istream& fstr = file.open();

    for (auto i : subscribers)
    {
        i->on_new_file(file.get_path());
    }

    std::string digest = calculator->calculate(fstr);

    format_print(digest, file.get_path().string());

    file.close();
}

void hash_stream_writer::subscribe(observer *subscriber)
{
    subscribers.push_back(subscriber);
    calculator->subscribe(subscriber);
}

void hash_stream_writer::visit(concrete_directory &directory)
{
    const bool processed = std::binary_search(history.begin(), history.begin() + history_size, directory.get_path().string());
    if (processed)
        return;

    std::vector<std::string> history_copy(history);

    for (auto i : directory.get_contents())
    {
        if (m_pauser && m_pauser->is_paused())
        {
            for (auto i : subscribers)
                i->set_up_memento(m_pauser->get_memento());
            history_size = history.size();
            std::sort(history.begin(), history.end());
            return;
        }

        i->attach_visitor(this);
    }

    if (m_pauser && m_pauser->is_paused())
    {
        for (auto i : subscribers)
            i->set_up_memento(m_pauser->get_memento());
        history_size = history.size();
        std::sort(history.begin(), history.end());
        return;
    }

    history_copy.emplace_back(directory.get_path().string()); // това го направих нарочно, защото знам, че трябва да построи string-а директно във вектора

    history = std::move(history_copy);
}

void hash_stream_writer::visit(concrete_file &file)
{
    const bool processed = std::binary_search(history.begin(), history.begin() + history_size, file.get_path().string());

    if (processed)
        return;

    proccess_file(file);
    history.emplace_back(file.get_path().string());
}

void hash_stream_writer::restore(memento *m)
{
    for (auto i : subscribers)
        i->restore(m);
}