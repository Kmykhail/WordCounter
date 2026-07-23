#pragma once
#include <cstddef>
#include <string_view>

class FileManager {
private:
  char *_mmapPtr{nullptr};
  int _fd;
  size_t _file_size;

  void closeFd();

public:
  explicit FileManager() = default;
  ~FileManager();

  FileManager(const FileManager &) = delete;
  FileManager &operator=(const FileManager &) = delete;

  FileManager(FileManager &&) noexcept = default;
  FileManager &operator=(FileManager &&) noexcept = default;

  void openFile(std::string_view filePath);
  size_t getFileSize() const;
  const char *getMmapPtr() const;
};