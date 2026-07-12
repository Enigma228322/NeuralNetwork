#ifndef NEURALNETWORK_NET_MATRIX_H_
#define NEURALNETWORK_NET_MATRIX_H_

#include <vector>

class NetMatrix {
 public:
  NetMatrix() = default;
  static NetMatrix create_zero(int num_rows, int num_cols);

  NetMatrix(int num_rows, int num_cols);
  NetMatrix(const std::vector<double>& first, const std::vector<double>& second);

  NetMatrix operator*(const NetMatrix& other) const;
  NetMatrix operator*(double value) const;
  void operator*=(double value);

  NetMatrix operator+(const NetMatrix& other) const;
  void operator+=(double value);
  void operator+=(const NetMatrix& other);

  NetMatrix operator-(const NetMatrix& other) const;
  void operator-=(const NetMatrix& other);
  void operator-=(double value);
  NetMatrix operator-(double value) const;

  std::vector<double> operator*(const std::vector<double>& vector) const;
  std::vector<double> transpose_multiply(
      const std::vector<double>& vector) const;
  void subtract_outer_product(const std::vector<double>& a,
                              const std::vector<double>& b);

  NetMatrix transpose() const;

  void set_element(int row, int col, double value);
  double element(int row, int col) const;
  void show() const;

  int num_rows() const { return num_rows_; }
  int num_cols() const { return num_cols_; }

 private:
  std::vector<double> data_;
  int num_rows_ = 0;
  int num_cols_ = 0;
};

#endif  // NEURALNETWORK_NET_MATRIX_H_
