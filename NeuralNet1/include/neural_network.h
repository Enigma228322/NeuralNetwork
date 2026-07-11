#ifndef NEURALNETWORK_NEURAL_NETWORK_H_
#define NEURALNETWORK_NEURAL_NETWORK_H_

#include "neural_net.h"

#include <string>
#include <vector>

class NeuralNetwork : public NeuralNet {
 public:
  NeuralNetwork();
  ~NeuralNetwork() override;

  explicit NeuralNetwork(const std::string& filename);

  void set_learn_coef(double learn_coef) override;
  void load_input(const std::string& filename) override;
  void load_targets(const std::string& filename) override;
  void query(const std::string& filename) override;

  int examples() const;
  void sync_weights(const std::string& filename);
  void train(int example_index);
  void save_output(const std::string& filename) const;
  void save_weights(const std::string& filename) const;
  void show_weights() const;
  void show_output() const;

  int query_mode_ = 0;

 private:
  double sigmoid(double value) const;
  std::vector<double> activation_function(
      std::vector<double> layer_values) override;
  void apply_bias(std::vector<double>& values) const;
  void init_weights() override;
  void layer_calc();
  NetMatrix gradient_descent(const Layer& error, const Layer& output,
                             const Layer& previous) const;

  double learn_coef_ = 0.0;
  std::vector<NetMatrix> weights_;
  std::vector<Layer> layers_;
  int layer_count_ = 0;
  std::vector<Layer> targets_;
  std::vector<Layer> inputs_;
};

#endif  // NEURALNETWORK_NEURAL_NETWORK_H_
