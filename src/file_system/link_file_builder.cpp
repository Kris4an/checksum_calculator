#include <algorithm>
#include <vector>
#include <stdexcept>
#include "link_file_builder.h"
#include "concrete_file.h"
#include "concrete_directory.h"
#include "normal_file.h"
#include <iostream>

using namespace std::filesystem;

bool is_parent_path(const path &parent, const path &child)
{
    auto result = std::mismatch(parent.begin(), parent.end(), child.begin());
    return result.first == parent.end();
}

abstract_file *link_file_builder::create(const path &p, std::vector<path> &history)
{
    if (is_symlink(p))
    {
        path link_path = read_symlink(p);
        if (link_path.is_relative())
            link_path = relative(p.parent_path() / link_path);

        if (!exists(link_path))
            return nullptr;

        // std::vector<path> history(link_history);
        history.push_back(p);

        if (is_symlink(link_path))
        {
            for (auto i : history)
            {
                if (equivalent(i, link_path))
                    return nullptr;
            }
        }
        if (is_directory(link_path))
        {
            for (auto i : history)
            {
                if (is_parent_path(link_path, i) || equivalent(link_path, i))
                    return nullptr;
            }
        }

        if (is_directory(p))
        {
            std::vector<abstract_file *> contents;
            for (auto const &dir_entry : directory_iterator(p))
            {
                abstract_file *entry = create(dir_entry.path(), history);
                if (entry)
                    contents.push_back(entry);
            }
            return new concrete_directory(p, contents);
        }

        concrete_file *file_ptr = new normal_file(p);
        if (canonize_paths)
            file_ptr->canonize();
        return file_ptr;
        //return create(link_path, history);
    }
    if (!exists(p))
    {
        throw std::invalid_argument("Invalid path: " + std::string(p.c_str()));
    }

    history.push_back(p);
    if (is_regular_file(p))
    {
        concrete_file *file_ptr = new normal_file(p);
        if (canonize_paths)
            file_ptr->canonize();
        return file_ptr;
    }
    if (is_directory(p))
    {
        std::vector<abstract_file *> contents;
        for (auto const &dir_entry : directory_iterator(p))
        {
            abstract_file *entry = create(dir_entry.path(), history);
            if (entry)
                contents.push_back(entry);
        }
        return new concrete_directory(p, contents);
    }

    return nullptr;
}

abstract_file *link_file_builder::create(const path &p)
{
    std::vector<path> history;
    return create(p, history);
}

link_file_builder::link_file_builder(bool absolute_paths)
    : abstract_file_builder(absolute_paths) {}