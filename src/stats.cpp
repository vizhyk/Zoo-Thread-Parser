//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#include "../headers/stats.h"

void Stats::addTotal()
{
    ++total_lines;
}

void Stats::addValid()
{
    ++valid_lines;
}

void Stats::addInvalid()
{
    ++invalid_lines;
}

void Stats::addCheap()
{
    ++cheap_animals;
}

void Stats::addExpensive()
{
    ++expensive_animals;
}