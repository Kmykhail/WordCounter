# High-Performance Parallel Word Counter

## Overview

This project implements a high-performance, parallel word counter designed to efficiently process large text files. The implementation leverages memory mapping, parallel processing, and zero-copy parsing to achieve significant performance improvements over traditional methods.

## Features

- **Memory Mapping**: Utilizes POSIX `mmap` for efficient file access.
- **Parallel Processing**: Distributes work across multiple threads to maximize CPU utilization.
- **Zero-Copy Parsing**: Avoids unnecessary data copying by using `std::string_view`.
- **Contention-Free Aggregation**: Each thread maintains its own word count map, reducing contention.

## Implementation Details

### Memory Mapping

The `FileManager` class handles file operations, including opening files and managing memory mapping. It ensures that resources are properly released using RAII principles.

### Parallel Word Extraction

The `WordCounter` class divides the memory-mapped file into chunks, each processed by a separate thread. Threads adjust their boundaries to ensure words are not split across chunks.

### Zero-Copy Parsing

Words are identified and counted using `std::string_view`, which references the memory-mapped buffer directly, minimizing overhead.

### Contention-Free Aggregation

Each thread maintains a local word count map. After processing, these maps are merged into a final result.

## Usage

1. **Generate a Test File**: The `main.cpp` file includes a function to generate a large text file for testing.
2. **Run the Naive Word Counter**: A baseline implementation is provided for performance comparison.
3. **Run the High-Performance Word Counter**: The `WordCounter` class is used to process the file in parallel.
4. **Verify Results**: The implementation includes checks to ensure correctness and performance improvements.

## Performance

The implementation is designed to achieve at least a 3x speedup over the naive word counter. This is verified through assertions in the `main.cpp` benchmark.

## Getting Started

To build and run the project, follow these steps:

1. **Build the Project**: Use CMake to configure and build the project.
2. **Run the Tests**: Execute the tests to verify functionality and performance.

## License

This project is licensed under the MIT License.
