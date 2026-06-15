#pragma once
#include <memory>
#include <vector>
#include "calculators/checksum_calculator.h"
#include "observers/observable.h"
#include "visitor.h"
#include "pauser.h"

class hash_stream_writer : public visitor, public observable
{
private:
    pauser* m_pauser;
    size_t history_size = 0;
    std::unique_ptr<checksum_calculator> calculator;
    std::vector<std::string> history;
    bool first_run = true;

    void proccess_file(concrete_file& file) override;
    virtual void format_print(const std::string& digest, const std::string& file_path) = 0;
protected:
    std::ostream& out_stream;
public:
    hash_stream_writer(std::unique_ptr<checksum_calculator> calc, std::ostream& out, pauser* p);
    void visit(concrete_directory& directory) override;
    void visit(concrete_file& file) override;
    void subscribe(observer* subscriber) override;
    void restore(memento* m);
};