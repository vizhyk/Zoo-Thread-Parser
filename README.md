
## Description

According to the requirements, the application must be able to process a file containing 5 billion lines.

Unfortunately, I cannot include the original 5-billion-line input file in this repository because its size is approximately 163 GB. As a result, the generated output files are approximately 40 GB each.

Therefore, I decided to include a 1-million-line input file in the repository so that the complete application can be built, run, and tested locally.

Proof of processing the full 5-billion-line file can be found in the screenshots in the next section.

### Expensive and Cheap Animals

Animals are divided into two categories based on their `amount_in_cents` value:

- **Expensive animals:** 70,000–100,000 cents
- **Cheap animals:** 1,000–69,999 cents

Two output files are used for each category. Records are written to the files in a round-robin manner to distribute the output approximately evenly.

## Screenshots

### Processing of a 5-billion-line file

<img width="1293" height="1018" alt="{1AE5D3BA-22F4-4B41-9ACD-19BB2DB6FE88}" src="https://github.com/user-attachments/assets/7005ec6e-fce8-40bb-bed9-f3201e761fc1" />


### Processing of a 1-million-line file

<img width="1231" height="811" alt="{78188BE6-4B1F-4F68-84F8-958332BD14CE}" src="https://github.com/user-attachments/assets/9c315456-d81c-4036-b9c4-b9e9541624bd" />



### Input and output files

The screenshots below show the 163 GB input file and the generated output files in Windows Explorer.

<img width="576" height="228" alt="{B07D9221-7890-4433-BE70-6338104F5F44}" src="https://github.com/user-attachments/assets/53734cb6-ec27-4a22-b65f-48d620d3cd27" />
<img width="549" height="346" alt="{F4CEB272-10EE-4D31-BAEB-B28AAA4D4EBC}" src="https://github.com/user-attachments/assets/1c7dd931-189a-494d-9a9d-96c1bc55abad" />


## Configuration

- **IDE:** CLion
- **Build System:** CMake
- **Toolchain:** MinGW32
- **Platform:** Windows only
- **Architecture:** x86 (32-bit)

- ## Architecture

The application uses a two-thread pipeline:

`Reader/Parser → BoundedQueue → Worker → OutputWriter`

- **`main.cpp`** — application entry point, starts and synchronizes the threads.
- **`file_reader.cpp`** — reads the input file line by line and passes lines to the parser.
- **`parser.cpp`** — validates and parses input lines using `string_view`, tuples, and regex.
- **`bounded_queue.h`** — thread-safe bounded queue used to transfer parsed records between threads.
- **`worker.cpp`** — processes parsed records and classifies animals as expensive or cheap.
- **`output_writer.cpp`** — writes processed records to four output files.
- **`stats.cpp`** — collects processing statistics.
- **`record.h` / `parsed_fields.h`** — data structures used to represent parsed input data.
