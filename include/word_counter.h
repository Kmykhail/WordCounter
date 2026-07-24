#pragma once
#include <cstddef>
#include <cstdint>
#include <memory>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "file_manager.h"

class WordCounter {
private:
  class Worker {
  private:
    using wordView_count_t = std::unordered_map<std::string_view, size_t>;
    wordView_count_t _wordCount;

    friend WordCounter;

  public:
    Worker() = default;
    ~Worker() = default;
    void do_work(size_t workerId, const char *const rawStart,
                 const char *const rawEnd, const char *const absoluteEnd);
  };

  size_t getThreadsNumber() const;
  void mergeWords(const std::vector<Worker> &workers);

private:
  FileManager _fileManager;
  using wordString_count_t = std::unordered_map<std::string_view, size_t>;
  wordString_count_t _uniqueWordCount;

public:
  explicit WordCounter(std::string_view filePath);
  ~WordCounter() = default;

  WordCounter(const WordCounter &) = delete;
  WordCounter &operator=(const WordCounter &) = delete;

  WordCounter(WordCounter &&) noexcept = default;
  WordCounter &operator=(WordCounter &&) = delete;

  const wordString_count_t &count_words();
};