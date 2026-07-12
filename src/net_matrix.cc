#include "net_matrix.h"

#include <cstddef>
#include <cstdlib>
#include <iostream>

NetMatrix NetMatrix::create_zero(int num_rows, int num_cols) {
  NetMatrix matrix;
  matrix.num_rows_ = num_rows;
  matrix.num_cols_ = num_cols;
  matrix.data_.assign(static_cast<std::size_t>(num_rows) * num_cols, 0.0);
  return matrix;
}

NetMatrix::NetMatrix(int num_rows, int num_cols)
    : data_(static_cast<std::size_t>(num_rows) * num_cols),
      num_rows_(num_rows),
      num_cols_(num_cols) {
  const double inv_rand_max = 1.0 / static_cast<double>(RAND_MAX);
  for (int i = 0; i < num_rows_; ++i) {
    for (int j = 0; j < num_cols_; ++j) {
      double value = static_cast<double>(std::rand()) * inv_rand_max;
      if (((i + j) & 1) == 0) value = -value;
      data_[static_cast<std::size_t>(i) * num_cols_ + j] = value;
    }
  }
}

NetMatrix::NetMatrix(const std::vector<double>& first,
                     const std::vector<double>& second)
    : data_(first.size() * second.size()),
      num_rows_(static_cast<int>(first.size())),
      num_cols_(static_cast<int>(second.size())) {
  for (int i = 0; i < num_rows_; ++i) {
    const double a = first[i];
    double* row = &data_[static_cast<std::size_t>(i) * num_cols_];
    for (int j = 0; j < num_cols_; ++j) {
      row[j] = a * second[j];
    }
  }
}

NetMatrix NetMatrix::operator*(const NetMatrix& other) const {
  NetMatrix result = create_zero(num_rows_, other.num_cols_);
  const int m = num_rows_;
  const int k_max = num_cols_;
  const int n = other.num_cols_;
  for (int i = 0; i < m; ++i) {
    double* out_row = &result.data_[static_cast<std::size_t>(i) * n];
    const double* a_row = &data_[static_cast<std::size_t>(i) * k_max];
    for (int k = 0; k < k_max; ++k) {
      const double a = a_row[k];
      const double* b_row = &other.data_[static_cast<std::size_t>(k) * n];
      for (int j = 0; j < n; ++j) {
        out_row[j] += a * b_row[j];
      }
    }
  }
  return result;
}

NetMatrix NetMatrix::operator*(double value) const {
  NetMatrix result = *this;
  for (double& element : result.data_) element *= value;
  return result;
}

void NetMatrix::operator*=(double value) {
  for (double& element : data_) element *= value;
}

NetMatrix NetMatrix::operator+(const NetMatrix& other) const {
  if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
    std::cerr << "Matrix dimensions do not match.\n";
  }
  NetMatrix result = *this;
  const std::size_t n = data_.size();
  for (std::size_t i = 0; i < n; ++i) result.data_[i] += other.data_[i];
  return result;
}

void NetMatrix::operator+=(double value) {
  for (double& element : data_) element += value;
}

void NetMatrix::operator+=(const NetMatrix& other) {
  if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
    std::cerr << "Matrix dimensions do not match.\n";
  }
  const std::size_t n = data_.size();
  for (std::size_t i = 0; i < n; ++i) data_[i] += other.data_[i];
}

NetMatrix NetMatrix::operator-(const NetMatrix& other) const {
  if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
    std::cerr << "Matrix dimensions do not match.\n";
  }
  NetMatrix result = create_zero(num_rows_, num_cols_);
  const std::size_t n = data_.size();
  for (std::size_t i = 0; i < n; ++i) result.data_[i] = data_[i] - other.data_[i];
  return result;
}

void NetMatrix::operator-=(const NetMatrix& other) {
  if (other.num_rows_ != num_rows_ || other.num_cols_ != num_cols_) {
    std::cerr << "Matrix dimensions do not match.\n";
  }
  const std::size_t n = data_.size();
  for (std::size_t i = 0; i < n; ++i) data_[i] -= other.data_[i];
}

void NetMatrix::operator-=(double value) {
  for (double& element : data_) element -= value;
}

NetMatrix NetMatrix::operator-(double value) const {
  NetMatrix result = create_zero(num_rows_, num_cols_);
  const std::size_t n = data_.size();
  for (std::size_t i = 0; i < n; ++i) result.data_[i] = data_[i] - value;
  return result;
}

std::vector<double> NetMatrix::operator*(
    const std::vector<double>& vector) const {
  std::vector<double> result(num_rows_, 0.0);
  for (int i = 0; i < num_rows_; ++i) {
    const double* row = &data_[static_cast<std::size_t>(i) * num_cols_];
    double sum = 0.0;
    for (int j = 0; j < num_cols_; ++j) sum += row[j] * vector[j];
    result[i] = sum;
  }
  return result;
}

std::vector<double> NetMatrix::transpose_multiply(
    const std::vector<double>& vector) const {
  std::vector<double> result(num_cols_, 0.0);
  for (int i = 0; i < num_rows_; ++i) {
    const double v = vector[i];
    const double* row = &data_[static_cast<std::size_t>(i) * num_cols_];
    for (int j = 0; j < num_cols_; ++j) result[j] += row[j] * v;
  }
  return result;
}

void NetMatrix::subtract_outer_product(const std::vector<double>& a,
                                       const std::vector<double>& b) {
  for (int i = 0; i < num_rows_; ++i) {
    const double ai = a[i];
    double* row = &data_[static_cast<std::size_t>(i) * num_cols_];
    for (int j = 0; j < num_cols_; ++j) row[j] -= ai * b[j];
  }
}

NetMatrix NetMatrix::transpose() const {
  NetMatrix result = create_zero(num_cols_, num_rows_);
  for (int i = 0; i < num_rows_; ++i) {
    for (int j = 0; j < num_cols_; ++j) {
      result.data_[static_cast<std::size_t>(j) * num_rows_ + i] =
          data_[static_cast<std::size_t>(i) * num_cols_ + j];
    }
  }
  return result;
}

void NetMatrix::set_element(int row, int col, double value) {
  data_[static_cast<std::size_t>(row) * num_cols_ + col] = value;
}

double NetMatrix::element(int row, int col) const {
  if (row < 0 || col < 0 || row >= num_rows_ || col >= num_cols_) {
    std::cerr << "Index out of matrix range.\n";
    return 0.0;
  }
  return data_[static_cast<std::size_t>(row) * num_cols_ + col];
}

void NetMatrix::show() const {
  if (data_.empty()) {
    std::cout << "Matrix is empty.\n";
    return;
  }
  for (int i = 0; i < num_rows_; ++i) {
    const double* row = &data_[static_cast<std::size_t>(i) * num_cols_];
    for (int j = 0; j < num_cols_; ++j) {
      std::cout << row[j] << ' ';
    }
    std::cout << '\n';
  }
}
