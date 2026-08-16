cmake_minimum_required(VERSION 3.31)
project(thread_parser)

set(CMAKE_CXX_STANDARD 20)

add_executable(thread_parser main.cpp
        headers/record.h
        headers/parser.h
        headers/file_reader.h
        headers/processor.h
        headers/stats.h
        src/file_reader.cpp
        src/parser.cpp
        src/processor.cpp
        src/stats.cpp
        headers/bounded_queue.h
        headers/data_packet.h
        headers/output_writer.h
        src/output_writer.cpp
)
