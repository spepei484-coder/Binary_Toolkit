#pragma once

#include <filesystem>
#include <fstream>
#include <cstdint>

class _file_reader {
  private:
      std::filesystem::path path_;
      std::ifstream file_;

  public:
      _file_reader(const std::filesystem::path &path);
      void close();
      bool is_open() const;
      std::uintmax_t size();
      void seek(std::uintmax_t position);
      std::streampos position();
      std::ifstream &file();
};   
