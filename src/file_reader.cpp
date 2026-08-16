//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#include "../headers/file_reader.h"

#include <algorithm>
#include <vector>


FileReader::FileReader(const std::string& filename, std::size_t packet_size)
    : file_(filename, std::ios::binary), packet_size_(packet_size_)
{
}

bool FileReader::isOpen() const
{
    return file_.is_open();
}

bool FileReader::readPacket(DataPacket& packet)
{
    packet.data.clear();

    if (final_chunk_returned_)
    {
        return false;
    }

    while (!eof_reached_)
    {
        std::vector<char> buffer(packet_size_);
        file_.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const std::streamsize bytes_read = file_.gcount();

        if (bytes_read > 0)
        {
            leftover_.append(buffer.data(), static_cast<std::size_t>(bytes_read));
        }

        if (file_.eof())
        {
            eof_reached_ = true;
        }

        const std::size_t newline_pos = leftover_.rfind('\n');

        if (newline_pos != std::string::npos)
        {
            const std::size_t complete_size = newline_pos + 1;
            packet.data.assign(leftover_.data(), complete_size);
            leftover_.erase(0,complete_size);
            return true;
        }

        if (bytes_read == 0)
        {
            eof_reached_ = true;
            break;
        }
    }

    if (!leftover_.empty())
    {
        packet.data = std::move(leftover_);
        leftover_.clear();
        final_chunk_returned_ = true;
        return true;
    }

    final_chunk_returned_ = true;

    return false;
}