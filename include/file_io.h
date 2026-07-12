#ifndef NEURALNETWORK_FILE_IO_H_
#define NEURALNETWORK_FILE_IO_H_

#include <string>
#include <vector>

namespace file_io {

// Reads a whitespace-separated stream of doubles from `filename` via mmap +
// std::from_chars. Returns empty vector on error (missing file, empty file,
// mmap failure).
std::vector<double> ReadAllDoubles(const std::string& filename);

// Batched writer that formats doubles with std::to_chars and flushes via
// a single write() syscall at destruction (or on explicit flush()).
class Writer {
 public:
  explicit Writer(const std::string& filename);
  ~Writer();
  Writer(const Writer&) = delete;
  Writer& operator=(const Writer&) = delete;

  void append_double(double value);
  void append_double_padded(double value, int width);
  void append_char(char c);
  void flush();

 private:
  int fd_ = -1;
  std::string buffer_;
};

}  // namespace file_io

#endif  // NEURALNETWORK_FILE_IO_H_
