#ifndef NEURALNETWORK_LAYER_H_
#define NEURALNETWORK_LAYER_H_

#include <vector>

class Layer {
 public:
  Layer() = default;

  explicit Layer(int size) : size_(size) {}

  Layer(int size, const std::vector<double>& values)
      : values_(values), size_(size) {}

  Layer(const Layer& other) : values_(other.values_), size_(other.size_) {}

  Layer& operator=(const Layer& other) {
    size_ = other.size_;
    values_.resize(size_);
    for (int i = 0; i < size_; ++i) {
      values_[i] = other.values_[i];
    }
    return *this;
  }

  Layer operator-(const Layer& other) const {
    std::vector<double> result(size_);
    for (int i = 0; i < size_; ++i) {
      result[i] = values_[i] - other.values_[i];
    }
    return Layer(size_, result);
  }

  Layer operator-(double value) const {
    std::vector<double> result(size_);
    for (int i = 0; i < size_; ++i) {
      result[i] = values_[i] - value;
    }
    return Layer(size_, result);
  }

  double operator*(const Layer& other) const {
    double sum = 0.0;
    for (int i = 0; i < size_; ++i) {
      sum += values_[i] * other.values_[i];
    }
    return sum;
  }

  Layer operator*(double value) const {
    std::vector<double> result(size_);
    for (int i = 0; i < size_; ++i) {
      result[i] = values_[i] * value;
    }
    return Layer(size_, result);
  }

  double sum() const {
    double total = 0.0;
    for (int i = 0; i < size_; ++i) {
      total += values_[i];
    }
    return total;
  }

  std::vector<double> values_;
  int size_ = 0;
};

#endif  // NEURALNETWORK_LAYER_H_
