#include "binary_toolkit/file_reader.h"

#include <gtest/gtest.h>

class TestFile {
public:
  TestFile(const std::string &path, const std::string &content) : path_(path) {
    std::ofstream file(path, std::ios::binary);
    file << content;
  }
  ~TestFile() {
    std::filesystem::remove(path_);
  }

  TestFile(const TestFile &) = delete;
  TestFile &operator=(const TestFile &) = delete;

private:
  std::string path_;
};

TestFile testfile("test.bin", "Hello");

TEST(FileReaderTest, OpensFile) {
  _file_reader reader("test.bin");

  EXPECT_TRUE(reader.is_open());
}

TEST(FileReaderTest, ThrowsIfFileDoesNotExist) {

  EXPECT_THROW(_file_reader reader("nonexistent.bin"), std::runtime_error);
}
  
TEST(FileReaderTest, ReturnsCorrectSize) {
  _file_reader reader("test.bin");

  EXPECT_EQ(reader.size(), 5);
}

TEST(FileReaderTest, PreservesPositionAfterSize) {
  _file_reader reader("test.bin");
  reader.seek(3);
  reader.size();

  EXPECT_TRUE(std::streampos(3) == reader.position());
}

TEST(FileReaderTest, SeeksToPosition) {
  _file_reader reader("test.bin");
  reader.seek(5);

  EXPECT_EQ(reader.position(), std::streampos(5));
}

TEST(FileReaderTest, ReturnsCurrentPosition) {
  _file_reader reader("test.bin");
  reader.seek(5);

  EXPECT_EQ(reader.position(), std::streampos(5));
}

TEST(FileReaderTest, ClosesFile) {
  _file_reader reader("test.bin");
  reader.close();

  EXPECT_FALSE(reader.is_open());
}

TEST(FileReaderTest, ProvidesFileStream) {
  _file_reader reader("test.bin");
  std::ifstream &file(reader.file());
  std::string content;
  std::getline(file, content);

  EXPECT_EQ(content, "Hello");
}
