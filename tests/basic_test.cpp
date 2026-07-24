#include "word_counter.h"
#include <cassert>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <print>
#include <random>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace fs = std::filesystem;

// Naive implementation for benchmark comparison
std::unordered_map<std::string, size_t>
run_naive_word_counter(const std::string &filepath) {
  std::ifstream file(filepath);
  if (!file.is_open()) {
    throw std::runtime_error("Failed to open file in naive counter");
  }

  std::unordered_map<std::string, size_t> counts;
  std::string word;
  while (file >> word) {
    counts[word]++;
  }
  return counts;
}

// Generates a mock text file of target size in MB
void generate_huge_text_file(const std::string &filepath,
                             size_t target_size_mb) {
  if (fs::exists(filepath)) {
    return;
  }
  std::ofstream out(filepath, std::ios::binary);
  if (!out) {
    throw std::runtime_error("Could not create test text file");
  }

  // A small subset of words to pick from
  std::vector<std::string_view> vocabulary = {
      "apple",          "banana",       "cherry",         "date",
      "elderberry",     "fig",          "grape",          "honeydew",
      "kiwi",           "lemon",        "mango",          "nectarine",
      "orange",         "papaya",       "quince",         "raspberry",
      "strawberry",     "tangerine",    "ugli",           "valencia",
      "performance",    "concurrency",  "memory",         "mapping",
      "multithreading", "lowlatency",   "highthroughput", "benchmark",
      "lockfree",       "barrier",      "optimization",   "hardware",
      "cacheline",      "falsesharing", "atomic",         "mutex",
      "conditional",    "semaphore",    "pointer",        "reference"};

  std::mt19937 rng(1337); // Seeded for reproducibility
  std::uniform_int_distribution<size_t> dist(0, vocabulary.size() - 1);
  std::uniform_int_distribution<int> word_spacing(1, 4);

  size_t written_bytes = 0;
  const size_t target_bytes = target_size_mb * 1024 * 1024;

  std::string buffer;
  buffer.reserve(1024 * 1024); // 1MB buffer write

  while (written_bytes < target_bytes) {
    auto word = vocabulary[dist(rng)];
    buffer += word;

    // Add random whitespace variations (spaces, tabs, newlines)
    int spacing = word_spacing(rng);
    if (spacing == 1) {
      buffer += "\n";
    } else if (spacing == 2) {
      buffer += "  ";
    } else if (spacing == 3) {
      buffer += "\t";
    } else {
      buffer += " ";
    }

    if (buffer.size() >= 1024 * 1024) {
      out.write(buffer.data(), buffer.size());
      written_bytes += buffer.size();
      buffer.clear();
    }
  }
  if (!buffer.empty()) {
    out.write(buffer.data(), buffer.size());
    written_bytes += buffer.size();
  }
  out.close();
  std::println("Generated mock text file: {} ({} MB)", filepath,
               written_bytes / (1024 * 1024));
}

int main() {
  const std::string filepath = "huge_words_test.txt";
  const size_t test_file_size_mb = 500; // 500 MB file

  try {
    // 1. Generate the test file
    generate_huge_text_file(filepath, test_file_size_mb);

    // 2. Measure Naive Word Counter performance
    std::println("Running naive C++ input stream word counter...");
    auto start_naive = std::chrono::high_resolution_clock::now();
    auto naive_counts = run_naive_word_counter(filepath);
    auto end_naive = std::chrono::high_resolution_clock::now();
    auto duration_naive_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(end_naive -
                                                              start_naive)
            .count();
    std::println("Naive Counter finished in: {} ms. (Found {} distinct words, "
                 "total instances of 'performance' = {})",
                 duration_naive_ms, naive_counts.size(),
                 naive_counts["performance"]);

    // 3. Measure High-Performance Parallel WordCounter
    std::println("Running high-performance WordCounter...");
    auto start_hpf = std::chrono::high_resolution_clock::now();

    // WordCounter usage
    WordCounter counter(filepath);
    auto parallel_counts = counter.count_words();

    auto end_hpf = std::chrono::high_resolution_clock::now();
    auto duration_hpf_ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(end_hpf -
                                                              start_hpf)
            .count();
    std::println("WordCounter finished in: {} ms.", duration_hpf_ms);

    // 4. Verification Check
    std::println("Verifying results...");
    assert(parallel_counts.size() == naive_counts.size());
    for (const auto &[word, count] : naive_counts) {
      auto it = parallel_counts.find(word);
      assert(it != parallel_counts.end() && "Word missing in parallel counts");
      assert(it->second == count && "Word count mismatch");
    }
    std::println("Correctness check passed!");

    // 5. Performance Check
    double speedup = static_cast<double>(duration_naive_ms) / duration_hpf_ms;
    std::println("Speedup factor: {:.2f}x", speedup);

    // Assert at least 3x improvement over naive execution
#ifndef PROFILING
    assert(speedup >= 3.0 && "Implementation did not meet performance "
                             "constraints of >= 3x speedup.");
    std::println("Performance check passed!");
#else
    std::println("Performance check bypassed (profiling enabled).");
#endif

    // Clean up
    fs::remove(filepath);
  } catch (const std::exception &e) {
    std::println(stderr, "Error during execution: {}", e.what());
    if (fs::exists(filepath)) {
      fs::remove(filepath);
    }
    return 1;
  }

  return 0;
}