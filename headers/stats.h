//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#ifndef STATS_H
#define STATS_H

#include <cstdint>

struct Stats
{
    std::uint64_t total_lines = 0;
    std::uint64_t valid_lines = 0;
    std::uint64_t invalid_lines = 0;
    std::uint64_t cheap_animals = 0;
    std::uint64_t expensive_animals = 0;

    void addTotal();
    void addValid();
    void addInvalid();

    void addCheap();
    void addExpensive();
};

#endif //STATS_H
