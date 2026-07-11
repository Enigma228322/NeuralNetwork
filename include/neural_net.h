#ifndef NEURALNETWORK_NEURAL_NET_H_
#define NEURALNETWORK_NEURAL_NET_H_

#include "layer.h"
#include "net_matrix.h"

#include <string>
#include <vector>

class NeuralNet {
 public:
  virtual ~NeuralNet() = default;

  virtual void init_weights() = 0;
  virtual void set_learn_coef(double learn_coef) = 0;
  virtual void load_input(const std::string& filename) = 0;
  virtual void load_targets(const std::string& filename) = 0;
  virtual void query(const std::string& filename) = 0;

 private:
  virtual std::vector<double> activation_function(
      std::vector<double> layer_values) = 0;
};

#endif  // NEURALNETWORK_NEURAL_NET_H_
