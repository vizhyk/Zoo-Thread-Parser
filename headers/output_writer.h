//
// Created by Vitaliy Izhyk on 16.08.2026.
//

#ifndef OUTPUT_WRITER_H
#define OUTPUT_WRITER_H

#include <cstddef>
#include <fstream>
#include <array>

#include "record.h"

class OutputWriter
{

public:

    OutputWriter();
    bool isOpen() const;
    void writeExpensive(const Record& record);
    void writeCheap(const Record& record);

private:
    std::array<std::ofstream, 2> expensive_files_;
    std::array<std::ofstream, 2> cheap_files_;
    std::size_t expensive_index_ = 0;
    std::size_t cheap_index_ = 0;

    static std::string getExecutableDirectory();
    void writeRecord(std::ofstream& file, const Record& record);

};

#endif //OUTPUT_WRITER_H
