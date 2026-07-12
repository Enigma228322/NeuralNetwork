#ifndef NEURALNETWORK_LAYER_H_
#define NEURALNETWORK_LAYER_H_

#include <vector>

class Layer {
 public:
  Layer() = default;
  explicit Layer(int size);
  Layer(int size, std::vector<double> values);

  Layer operator-(const Layer& other) const;
  Layer operator-(double value) const;
  double operator*(const Layer& other) const;
  Layer operator*(double value) const;

  double sum() const;

  std::vector<double> values_;
  int size_ = 0;
};

#endif  // NEURALNETWORK_LAYER_H_
