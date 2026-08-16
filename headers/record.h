//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#ifndef RECORD_H
#define RECORD_H

#include <cstdint>
#include <vector>

struct Record
{
    std::string timestamp;
    std::string animal_group;
    std::string animal_name;
    std::int64_t amount_in_cents = 0;
};

using RecordBatch = std::vector<Record>;

#endif //RECORD_H
