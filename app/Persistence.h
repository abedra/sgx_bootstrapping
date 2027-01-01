#pragma once

#include <cstdint>
#include <filesystem>
#include <fstream>
#include <utility>

struct Persistence {
  explicit Persistence(std::filesystem::path path)
    : path_(std::move(path))
  {}

  int save(const uint8_t* sealed_data, const size_t sealed_size) const {
    std::ofstream file(path_, std::ios::out | std::ios::binary);
    if (!file) {
      return 1;
    }

    file.write(reinterpret_cast<const char*>(sealed_data), sealed_size);
    file.close();
    return file.fail() ? 1 : 0;
  }

  int load(uint8_t* sealed_data, const size_t sealed_size) const {
    std::ifstream file(path_, std::ios::in | std::ios::binary);
    if (!file.read(reinterpret_cast<char*>(sealed_data), sealed_size)) {
      return 1;
    }

    return file.peek() == std::char_traits<char>::eof() && !file.bad() ? 0 : 1;
  }

  bool exists() const {
    return std::filesystem::exists(path_);
  }

  std::string path() const {
    return path_.string();
  }

private:
  std::filesystem::path path_;
};
