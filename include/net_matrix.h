#ifndef NEURALNETWORK_NET_MATRIX_H_
#define NEURALNETWORK_NET_MATRIX_H_

#include <vector>

class NetMatrix {
 public:
  NetMatrix();
  static NetMatrix create_zero(int num_rows, int num_cols);

  NetMatrix(int num_rows, int num_cols);
  NetMatrix(const NetMatrix& other);
  NetMatrix(const std::vector<double>& first, const std::vector<double>& second);

  NetMatrix& operator=(const NetMatrix& other);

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

  NetMatrix transpose() const;

  void set_element(int row, int col, double value);
  double element(int row, int col) const;
  void show() const;

  int num_rows() const;
  int num_cols() const;

 private:
  std::vector<std::vector<double>> matrix_;
  int num_rows_ = 0;
  int num_cols_ = 0;
};

#endif  // NEURALNETWORK_NET_MATRIX_H_
