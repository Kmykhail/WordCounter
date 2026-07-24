#include "word_counter.h"
#include <algorithm>
#include <cctype>
#include <cstddef>
#include <print>
#include <stdexcept>
#include <string_view>
#include <thread>
#include <vector>

constexpr size_t MB{1024 * 1024};
constexpr size_t WORKLOAD_PER_THREAD_MB{1};

namespace {
size_t getMaxThreads() {
  return std::max(1u, std::thread::hardware_concurrency());
}
} // namespace

WordCounter::WordCounter(std::string_view filePath) {
  _fileManager.openFile(filePath);
}

const WordCounter::wordString_count_t &WordCounter::count_words() {
  const size_t numThreads = getThreadsNumber();
#ifdef DEBUG
  std::println("___func: {}, thread numbers: {}", __func__, numThreads);
#endif
  const size_t fileSize = _fileManager.getFileSize();
  const size_t chunck_size = fileSize / numThreads;
  const char *mmapPtr = _fileManager.getMmapPtr();
  if (!mmapPtr) {
    throw std::runtime_error("mmap ptr nullptr");
  }

  std::vector<Worker> workers(numThreads);
  std::vector<std::jthread> threadPool;
  threadPool.reserve(numThreads);

  for (size_t i = 0; i < numThreads; ++i) {
    const char *rawStart = mmapPtr + (i * chunck_size);
    const char *rawEnd = (i == numThreads - 1)
                             ? mmapPtr + fileSize
                             : mmapPtr + (i + 1) * chunck_size;

    const char *absoluteEnd = mmapPtr + fileSize;
    threadPool.emplace_back([i, rawStart, rawEnd, absoluteEnd, &workers] {
      workers[i].do_work(i, rawStart, rawEnd, absoluteEnd);
    });
  }

  threadPool.clear();
  mergeWords(workers);

  return _uniqueWordCount;
}

size_t WordCounter::getThreadsNumber() const {
  size_t fileSizeMb = _fileManager.getFileSize() / (1 * MB);
  size_t numThreads =
      std::min(getMaxThreads(), fileSizeMb / WORKLOAD_PER_THREAD_MB);
  return numThreads ? numThreads : 1;
}

/*
- Worker has to start scanning the word from the start.
    StartWord - is the first letter or diggit which starts after SPACE/TAB

- Worker has to finish scanning the word if it isn't the end of current
  word.
    EndWord - it is the word where after last character can be symbol which
    isn't letter or diggit.
*/
void WordCounter::Worker::do_work(size_t workerId, const char *const rawStart,
                                  const char *const rawEnd,
                                  const char *const absoluteEnd) {
#ifdef DEBUG
  std::println("___func: {}, workerId: {}, threadId: {}, rawStart addr: {}, "
               "rawEnd addr: {}, absoluteEnd: {}",
               __func__, workerId, std::this_thread::get_id(),
               static_cast<void *>(&(*const_cast<char *>(rawStart))),
               static_cast<void *>(&(*const_cast<char *>(rawEnd))),
               static_cast<void *>(&(*const_cast<char *>(absoluteEnd))));
#endif

  auto curr = rawStart;
  if (workerId > 0 && curr < rawEnd) {
    if (std::isalnum(static_cast<unsigned char>(*(curr - 1)))) {
      while (curr < rawEnd && std::isalnum(static_cast<unsigned char>(*curr))) {
        curr++;
      }
    }
  }

  while (curr < rawEnd) {
    while (curr < rawEnd && std::isspace(static_cast<unsigned char>(*curr))) {
      curr++;
    }

    if (curr >= rawEnd) {
      break;
    }

    const char *startWord = curr;
    while (curr < absoluteEnd &&
           std::isalnum(static_cast<unsigned char>(*curr)))
      curr++;

    if (curr > startWord) {
      _wordCount[std::string_view(startWord, curr)]++;
    }
  }
}

void WordCounter::mergeWords(const std::vector<Worker> &workers) {
#ifdef DEBUG
  std::println("___fucn: {}", __func__);
#endif
  for (const auto &worker : workers) {
    for (const auto &[word, count] : worker._wordCount) {
      _uniqueWordCount[word] += count;
    }
  }
}