//
// Created by Vitaliy Izhyk on 16.08.2026.
//

#include <filesystem>
#include <windows.h>

#include "../headers/output_writer.h"

namespace
{

std::string makePath(
    const std::string& directory,
    const char* filename)
{
    return (
        std::filesystem::path(directory) /
        filename).string();
}

}

OutputWriter::OutputWriter()
{
    const std::string directory = getExecutableDirectory();

    cheap_files_[0].open(makePath(directory,"cheap_1.txt"),std::ios::out | std::ios::trunc);
    cheap_files_[1].open(makePath(directory,"cheap_2.txt"),std::ios::out | std::ios::trunc);
    expensive_files_[0].open(makePath(directory,"expensive_1.txt"),std::ios::out | std::ios::trunc);
    expensive_files_[1].open(makePath(directory,"expensive_2.txt"),std::ios::out | std::ios::trunc);
}

bool OutputWriter::isOpen() const
{
    return cheap_files_[0].is_open() &&
           cheap_files_[1].is_open() &&
           expensive_files_[0].is_open() &&
           expensive_files_[1].is_open();
}

void OutputWriter::writeCheap(const Record& record)
{
    writeRecord(cheap_files_[cheap_index_],record);
    cheap_index_ = (cheap_index_ + 1) % 2;
}

void OutputWriter::writeExpensive(const Record& record)
{
    writeRecord(expensive_files_[expensive_index_],record);
    expensive_index_ = (expensive_index_ + 1) % 2;
}

std::string OutputWriter::getExecutableDirectory()
{
    char buffer[MAX_PATH];
    const DWORD length = GetModuleFileNameA(nullptr, buffer,MAX_PATH);
    if (length == 0)
    {
        return ".";
    }
    std::filesystem::path path(std::string(buffer,length));
    return path.parent_path().string();
}

void OutputWriter::writeRecord(std::ofstream& file, const Record& record)
{
    file << record.timestamp << '\t' << record.animal_group << '\t' << record.animal_name << '\t' << record.amount_in_cents << '\n';
}