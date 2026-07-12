#include "file_io.h"

#include <gtest/gtest.h>

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace {

class FileIoTest : public ::testing::Test {
 protected:
  void SetUp() override {
    dir_ = std::filesystem::temp_directory_path() /
           ("file_io_test_" +
            std::to_string(::testing::UnitTest::GetInstance()
                               ->current_test_info()
                               ->result()
                               ->start_timestamp()));
    std::filesystem::create_directories(dir_);
  }

  void TearDown() override {
    std::error_code ec;
    std::filesystem::remove_all(dir_, ec);
  }

  std::string Path(const std::string& name) const {
    return (dir_ / name).string();
  }

  void WriteText(const std::string& name, const std::string& contents) const {
    std::ofstream out(Path(name));
    out << contents;
  }

  std::string ReadText(const std::string& name) const {
    std::ifstream in(Path(name));
    return std::string(std::istreambuf_iterator<char>(in),
                       std::istreambuf_iterator<char>());
  }

  std::filesystem::path dir_;
};

TEST_F(FileIoTest, ReadReturnsEmptyForMissingFile) {
  const auto values = file_io::ReadAllDoubles(Path("does_not_exist.txt"));
  EXPECT_TRUE(values.empty());
}

TEST_F(FileIoTest, ReadReturnsEmptyForEmptyFile) {
  WriteText("empty.txt", "");
  const auto values = file_io::ReadAllDoubles(Path("empty.txt"));
  EXPECT_TRUE(values.empty());
}

TEST_F(FileIoTest, ReadParsesWhitespaceSeparatedDoubles) {
  WriteText("nums.txt", "1.0 2.5\n-3.25\t4e2 ");
  const auto values = file_io::ReadAllDoubles(Path("nums.txt"));
  ASSERT_EQ(values.size(), 4u);
  EXPECT_DOUBLE_EQ(values[0], 1.0);
  EXPECT_DOUBLE_EQ(values[1], 2.5);
  EXPECT_DOUBLE_EQ(values[2], -3.25);
  EXPECT_DOUBLE_EQ(values[3], 400.0);
}

TEST_F(FileIoTest, ReadStopsOnFirstInvalidToken) {
  WriteText("mixed.txt", "1.0 2.0 bad 3.0\n");
  const auto values = file_io::ReadAllDoubles(Path("mixed.txt"));
  ASSERT_EQ(values.size(), 2u);
  EXPECT_DOUBLE_EQ(values[0], 1.0);
  EXPECT_DOUBLE_EQ(values[1], 2.0);
}

TEST_F(FileIoTest, WriterProducesRoundTrippableDoubles) {
  {
    file_io::Writer writer(Path("out.txt"));
    writer.append_double(1.5);
    writer.append_char(' ');
    writer.append_double(-2.25);
    writer.append_char('\n');
    writer.append_double(1e-3);
    writer.append_char('\n');
  }
  const auto values = file_io::ReadAllDoubles(Path("out.txt"));
  ASSERT_EQ(values.size(), 3u);
  EXPECT_DOUBLE_EQ(values[0], 1.5);
  EXPECT_DOUBLE_EQ(values[1], -2.25);
  EXPECT_DOUBLE_EQ(values[2], 1e-3);
}

TEST_F(FileIoTest, WriterPadsWithLeadingSpaces) {
  {
    file_io::Writer writer(Path("padded.txt"));
    writer.append_double(1.0);
    writer.append_double_padded(2.0, 10);
    writer.append_char('\n');
  }
  const std::string text = ReadText("padded.txt");
  // "1" (1 char) then 9 spaces + "2" to fit width 10.
  EXPECT_EQ(text, "1         2\n");
}

TEST_F(FileIoTest, WriterFlushesOnDestruction) {
  const std::string path = Path("flush.txt");
  {
    file_io::Writer writer(path);
    writer.append_double(42.0);
  }
  const auto values = file_io::ReadAllDoubles(path);
  ASSERT_EQ(values.size(), 1u);
  EXPECT_DOUBLE_EQ(values[0], 42.0);
}

}  // namespace
