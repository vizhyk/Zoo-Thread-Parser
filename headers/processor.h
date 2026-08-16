//
// Created by Vitaliy Izhyk on 15.08.2026.
//

#ifndef PROCESSOR_H
#define PROCESSOR_H

#include "bounded_queue.h"
#include "output_writer.h"
#include "record.h"
#include "stats.h"

class Processor
{
public:
    Processor(BoundedQueue<RecordBatch>& queue, Stats& stats);
    void run();

private:
    BoundedQueue<RecordBatch>& queue_;
    Stats& stats_;
    OutputWriter writer_;
};

#endif //PROCESSOR_H
