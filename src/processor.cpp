//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#include "../headers/processor.h"

Processor::Processor(BoundedQueue<RecordBatch>& queue, Stats& stats) : queue_(queue), stats_(stats)
{
}

void Processor::run()
{
    if (!writer_.isOpen())
    {
        return;
    }

    auto expensive_lambda = [this](const Record& record)
        {
            writer_.writeExpensive(record);
            stats_.addExpensive();
        };

    auto cheap_lambda = [this](const Record& record)
        {
            writer_.writeCheap(record);
            stats_.addCheap();
        };

    RecordBatch batch;

    while (queue_.pop(batch))
    {
        for (const Record& record : batch)
        {
            if (record.amount_in_cents >= 70000)
            {
                expensive_lambda(record);
            }
            else
            {
                cheap_lambda(record);
            }
        }

        batch.clear();
    }
}