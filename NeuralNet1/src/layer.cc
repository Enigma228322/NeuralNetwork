#include "layer.h"

Layer::Layer() = default;

Layer::Layer(int size) : size_(size) {}

Layer::Layer(int size, const std::vector<double>& values)
    : values_(values), size_(size) {}

Layer::Layer(const Layer& other) : values_(other.values_), size_(other.size_) {}

Layer& Layer::operator=(const Layer& other) {
  size_ = other.size_;
  values_.resize(size_);
  for (int i = 0; i < size_; ++i) {
    values_[i] = other.values_[i];
  }
  return *this;
}

Layer Layer::operator-(const Layer& other) const {
  std::vector<double> result(size_);
  for (int i = 0; i < size_; ++i) {
    result[i] = values_[i] - other.values_[i];
  }
  return Layer(size_, result);
}

Layer Layer::operator-(double value) const {
  std::vector<double> result(size_);
  for (int i = 0; i < size_; ++i) {
    result[i] = values_[i] - value;
  }
  return Layer(size_, result);
}

double Layer::operator*(const Layer& other) const {
  double sum = 0.0;
  for (int i = 0; i < size_; ++i) {
    sum += values_[i] * other.values_[i];
  }
  return sum;
}

Layer Layer::operator*(double value) const {
  std::vector<double> result(size_);
  for (int i = 0; i < size_; ++i) {
    result[i] = values_[i] * value;
  }
  return Layer(size_, result);
}

double Layer::sum() const {
  double total = 0.0;
  for (int i = 0; i < size_; ++i) {
    total += values_[i];
  }
  return total;
}
