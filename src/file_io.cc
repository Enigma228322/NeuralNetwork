#include "file_io.h"

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <charconv>
#include <cstddef>
#include <system_error>

namespace file_io {

std::vector<double> ReadAllDoubles(const std::string& filename) {
  std::vector<double> values;
  const int fd = ::open(filename.c_str(), O_RDONLY);
  if (fd < 0) return values;

  struct stat st;
  if (::fstat(fd, &st) != 0 || st.st_size <= 0) {
    ::close(fd);
    return values;
  }
  const std::size_t size = static_cast<std::size_t>(st.st_size);

  void* map = ::mmap(nullptr, size, PROT_READ, MAP_PRIVATE, fd, 0);
  ::close(fd);
  if (map == MAP_FAILED) return values;

  const char* ptr = static_cast<const char*>(map);
  const char* const end = ptr + size;
  // Rough heuristic: ~4 bytes per double on average in whitespace-separated
  // text; reserving avoids repeated reallocations.
  values.reserve(size / 4 + 1);

  while (ptr < end) {
    while (ptr < end &&
           (*ptr == ' ' || *ptr == '\t' || *ptr == '\n' || *ptr == '\r')) {
      ++ptr;
    }
    if (ptr >= end) break;
    double value = 0.0;
    const auto result = std::from_chars(ptr, end, value);
    if (result.ec != std::errc()) break;
    values.push_back(value);
    ptr = result.ptr;
  }

  ::munmap(map, size);
  return values;
}

namespace {

constexpr std::size_t kBufferReserve = 1 << 16;  // 64 KiB

int FormatDouble(char* dst, double value) {
  // Match iostream's default precision (6) so the on-disk format stays
  // recognizable and re-readable.
  const auto result = std::to_chars(dst, dst + 32, value,
                                    std::chars_format::general, 6);
  return static_cast<int>(result.ptr - dst);
}

}  // namespace

Writer::Writer(const std::string& filename) {
  fd_ = ::open(filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
  buffer_.reserve(kBufferReserve);
}

Writer::~Writer() {
  flush();
  if (fd_ >= 0) ::close(fd_);
}

void Writer::flush() {
  if (fd_ < 0 || buffer_.empty()) return;
  const char* data = buffer_.data();
  std::size_t remaining = buffer_.size();
  while (remaining > 0) {
    const ssize_t n = ::write(fd_, data, remaining);
    if (n <= 0) break;
    data += n;
    remaining -= static_cast<std::size_t>(n);
  }
  buffer_.clear();
}

void Writer::append_double(double value) {
  char stage[32];
  const int n = FormatDouble(stage, value);
  buffer_.append(stage, static_cast<std::size_t>(n));
}

void Writer::append_double_padded(double value, int width) {
  char stage[32];
  const int n = FormatDouble(stage, value);
  if (n < width) {
    buffer_.append(static_cast<std::size_t>(width - n), ' ');
  }
  buffer_.append(stage, static_cast<std::size_t>(n));
}

void Writer::append_char(char c) { buffer_.push_back(c); }

}  // namespace file_io
