#include <cstddef>
#include <fcntl.h>
#include <print>
#include <stdexcept>
#include <string_view>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include "file_manager.h"

void FileManager::closeFd() {
  if (_fd != -1) {
    close(_fd);
  }
}

FileManager::~FileManager() {
  closeFd();

  if (_mmapPtr) {
    if (munmap(_mmapPtr, _file_size) == -1) {
      std::println("munmap failed");
    }
  }
}

void FileManager::openFile(std::string_view filePath) {
#ifdef DEBUG
  std::println("___func: {}", __func__);
#endif

  if (filePath.empty()) {
    throw std::runtime_error("Empty filepath");
  }

  {
    std::string safePath(filePath);
    if (_fd = open(safePath.c_str(), O_RDONLY); _fd == -1) {
      throw std::runtime_error("Can't open file: " + safePath);
    }
  }

  struct stat sb;
  if (fstat(_fd, &sb) == -1) {
    closeFd();
    throw std::runtime_error("fstat error");
  }

  _mmapPtr = static_cast<char *>(
      mmap(nullptr, sb.st_size, PROT_READ, MAP_PRIVATE, _fd, 0));

  if (_mmapPtr == MAP_FAILED) {
    _mmapPtr = nullptr;
    closeFd();
    throw std::runtime_error("mmap failed");
  }
  _file_size = sb.st_size;
}

size_t FileManager::getFileSize() const { return _file_size; }

const char *FileManager::getMmapPtr() const { return _mmapPtr; }

