#include <iostream>
#include <thread>
#include <string_view>
#include <vector>
#include <random>
#include <charconv>
#include <chrono>

#include "headers/file_reader.h"
#include "headers/parser.h"
#include "headers/processor.h"
#include "headers/stats.h"
#include "headers/record.h"
#include "headers/bounded_queue.h"

namespace
{

constexpr std::size_t chunk_size = 4 * 1024 * 1024;
constexpr std::size_t queue_capacity = 8;
constexpr std::size_t min_batch_size = 1;
constexpr std::size_t max_batch_size = 100;

bool convertToRecord(const ParsedFields& fields, Record& record)
{
    const std::string_view timestamp = std::get<0>(fields);
    const std::string_view animal_group = std::get<1>(fields);
    const std::string_view animal_name = std::get<2>(fields);
    const std::string_view amount = std::get<3>(fields);

    record.timestamp.assign(timestamp.data(),timestamp.size());
    record.animal_group.assign(animal_group.data(), animal_group.size());
    record.animal_name.assign(animal_name.data(),animal_name.size());

    const auto result =std::from_chars(amount.data(),amount.data() + amount.size(),record.amount_in_cents);

    return result.ec == std::errc{} && result.ptr == amount.data() + amount.size();
}

void readerThread(const std::string& filename, BoundedQueue<RecordBatch>& queue, Stats& stats)
{
    FileReader reader(filename, chunk_size);

    if (!reader.isOpen())
    {
        std::cerr << "Failed to open input file: " << filename << '\n';
        queue.close();
        return;
    }

    Parser parser;
    std::random_device random_device;
    std::mt19937 generator(random_device());
    std::uniform_int_distribution<std::size_t> batch_size_distribution(min_batch_size,max_batch_size);
    RecordBatch batch;
    batch.reserve(max_batch_size);
    DataPacket packet;

    while (reader.readPacket(packet))
    {
        std::size_t begin = 0;

        while (begin < packet.data.size())
        {
            const std::size_t newline_pos = packet.data.find('\n', begin);
            std::string_view line;
            if (newline_pos == std::string_view::npos)
            {
                line = std::string_view( packet.data.data() + begin, packet.data.size() - begin);
            }
            else
            {
                line = std::string_view(packet.data.data() + begin,newline_pos - begin);
            }

            if (!line.empty() && line.back() == '\r')
            {
                line.remove_suffix(1);
            }

            stats.addTotal();

            ParsedFields fields;

            if (parser.parse(line, fields))
            {
                Record record;

                if (convertToRecord(fields, record))
                {
                    batch.push_back(std::move(record));
                    stats.addValid();
                    const std::size_t target_size = batch_size_distribution(generator);

                    if (batch.size() >= target_size)
                    {
                        queue.push(std::move(batch));

                        batch = RecordBatch{};
                        batch.reserve(max_batch_size);
                    }
                }
                else
                {
                    stats.addInvalid();
                }
            }
            else
            {
                stats.addInvalid();
            }

            if (newline_pos == std::string_view::npos)
            {
                break;
            }

            begin = newline_pos + 1;
        }

        packet.data.clear();
    }

    if (!batch.empty())
    {
        queue.push(std::move(batch));
    }

    queue.close();
}

}

int main(int argc, char* argv[])
{

    std::cout << "Pointer size " << sizeof(void*)<< '\n'; // check the current toolchain. Output must be 4 for x32 toolchain.

    const auto start_time = std::chrono::steady_clock::now();
    const std::string filename = argc >= 2 ? argv[1]: "../input_1m.txt";

    BoundedQueue<RecordBatch> queue(queue_capacity);

    Stats reader_stats;
    Stats processor_stats;

    std::thread producer(readerThread, std::cref(filename), std::ref(queue), std::ref(reader_stats));
    Processor processor(queue, processor_stats);
    std::thread consumer([&processor](){processor.run();});

    producer.join();
    consumer.join();

    const auto end_time = std::chrono::steady_clock::now();
    const auto elapsed = std::chrono::duration_cast< std::chrono::milliseconds>(end_time - start_time);

    std::cout << "Total lines: " << reader_stats.total_lines << '\n';
    std::cout << "Correct lines: " << reader_stats.valid_lines << '\n';
    std::cout << "Corrupted lines: " << reader_stats.invalid_lines << '\n';
    std::cout << "Cheap animals: " << processor_stats.cheap_animals << '\n';
    std::cout << "Expensive animals: " << processor_stats.expensive_animals << '\n';
    std::cout << "Execution time: " << elapsed.count() << " ms\n";

    return 0;
}