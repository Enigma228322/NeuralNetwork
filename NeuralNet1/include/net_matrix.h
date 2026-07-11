#ifndef NEURALNETWORK_NET_MATRIX_H_
#define NEURALNETWORK_NET_MATRIX_H_

#include <cstdlib>
#include <iostream>
#include <vector>

class NetMatrix {
 public:
  NetMatrix() = default;

  static NetMatrix create_zero(int num_rows, int num_cols) {
    NetMatrix matrix;
    matrix.num_rows_ = num_rows;
    matrix.num_cols_ = num_cols;
    matrix.matrix_.assign(num_rows, std::vector<double>(num_cols, 0.0));
    return matrix;
  }

  NetMatrix(int num_rows, int num_cols)
      : num_rows_(num_rows), num_cols_(num_cols) {
    matrix_.resize(num_rows_, std::vector<double>(num_cols_, 0.0));
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        matrix_[i][j] = static_cast<double>(std::rand()) / RAND_MAX;
        matrix_[i][j] *= ((i + j) % 2 == 0) ? -1.0 : 1.0;
      }
    }
  }

  NetMatrix(const NetMatrix& other)
      : matrix_(other.matrix_),
        num_rows_(other.num_rows_),
        num_cols_(other.num_cols_) {}

  NetMatrix(const std::vector<double>& first, const std::vector<double>& second)
      : num_rows_(static_cast<int>(first.size())),
        num_cols_(static_cast<int>(second.size())) {
    matrix_.resize(num_rows_, std::vector<double>(num_cols_, 0.0));
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        matrix_[i][j] = first[i] * second[j];
      }
    }
  }

  NetMatrix& operator=(const NetMatrix& other) {
    num_rows_ = other.num_rows_;
    num_cols_ = other.num_cols_;
    matrix_ = other.matrix_;
    return *this;
  }

  NetMatrix operator*(const NetMatrix& other) const {
    NetMatrix result = create_zero(num_rows_, other.num_cols_);
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < other.num_cols_; ++j) {
        for (int k = 0; k < num_cols_; ++k) {
          result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
        }
      }
    }
    return result;
  }

  NetMatrix operator*(double value) const {
    NetMatrix result = *this;
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        result.matrix_[i][j] *= value;
      }
    }
    return result;
  }

  void operator*=(double value) {
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        matrix_[i][j] *= value;
      }
    }
  }

  NetMatrix operator+(const NetMatrix& other) const {
    if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
      std::cerr << "Matrix dimensions do not match.\n";
    }
    NetMatrix result = *this;
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        result.matrix_[i][j] += other.matrix_[i][j];
      }
    }
    return result;
  }

  void operator+=(double value) {
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        matrix_[i][j] += value;
      }
    }
  }

  void operator+=(const NetMatrix& other) {
    if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
      std::cerr << "Matrix dimensions do not match.\n";
    }
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        matrix_[i][j] += other.matrix_[i][j];
      }
    }
  }

  NetMatrix operator-(const NetMatrix& other) const {
    if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
      std::cerr << "Matrix dimensions do not match.\n";
    }
    NetMatrix result = create_zero(num_rows_, num_cols_);
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        result.matrix_[i][j] = matrix_[i][j] - other.matrix_[i][j];
      }
    }
    return result;
  }

  void operator-=(const NetMatrix& other) {
    if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
      std::cerr << "Matrix dimensions do not match.\n";
    }
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        matrix_[i][j] -= other.matrix_[i][j];
      }
    }
  }

  void operator-=(double value) {
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        matrix_[i][j] -= value;
      }
    }
  }

  NetMatrix operator-(double value) const {
    NetMatrix result = create_zero(num_rows_, num_cols_);
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        result.matrix_[i][j] = matrix_[i][j] - value;
      }
    }
    return result;
  }

  std::vector<double> operator*(const std::vector<double>& vector) const {
    std::vector<double> result(num_rows_, 0.0);
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        result[i] += matrix_[i][j] * vector[j];
      }
    }
    return result;
  }

  NetMatrix transpose() const {
    NetMatrix result = create_zero(num_cols_, num_rows_);
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        result.matrix_[j][i] = matrix_[i][j];
      }
    }
    return result;
  }

  void set_element(int row, int col, double value) {
    matrix_[row][col] = value;
  }

  double element(int row, int col) const {
    if (row < 0 || col < 0 || row >= num_rows_ || col >= num_cols_) {
      std::cerr << "Index out of matrix range.\n";
      return 0.0;
    }
    return matrix_[row][col];
  }

  void show() const {
    if (matrix_.empty()) {
      std::cout << "Matrix is empty.\n";
      return;
    }
    for (int i = 0; i < num_rows_; ++i) {
      for (int j = 0; j < num_cols_; ++j) {
        std::cout << matrix_[i][j] << ' ';
      }
      std::cout << '\n';
    }
  }

  int num_rows() const { return num_rows_; }
  int num_cols() const { return num_cols_; }

 private:
  std::vector<std::vector<double>> matrix_;
  int num_rows_ = 0;
  int num_cols_ = 0;
};

#endif  // NEURALNETWORK_NET_MATRIX_H_
