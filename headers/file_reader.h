//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#ifndef FILE_READER_H
#define FILE_READER_H

#include <fstream>
#include <cstddef>

#include "data_packet.h"

class FileReader
{

public:
    FileReader(const std::string& filename, std::size_t packet_size);
    bool readPacket(DataPacket& packet);
    bool isOpen() const;

private:
    std::ifstream file_;
    std::size_t packet_size_;
    std::string leftover_;
    bool eof_reached_ = false;
    bool final_chunk_returned_ = false;

};

#endif //FILE_READER_H
