#include "neural_network.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>

NeuralNetwork::NeuralNetwork() = default;

NeuralNetwork::~NeuralNetwork() = default;

NeuralNetwork::NeuralNetwork(const std::string& filename) {
  std::ifstream input(filename);
  int layer_size = 0;
  while (input >> layer_size) {
    layers_.push_back(Layer(layer_size));
    ++layer_count_;
  }
  init_weights();
}

void NeuralNetwork::set_learn_coef(double learn_coef) {
  learn_coef_ = learn_coef;
}

void NeuralNetwork::load_input(const std::string& filename) {
  std::ifstream input(filename);
  const int neuron_count = layers_[0].size_;
  std::vector<double> values(neuron_count);
  int index = 0;
  double value = 0.0;
  while (input >> value) {
    values[index] = value;
    if (index == neuron_count - 1) {
      index = 0;
      inputs_.push_back(Layer(neuron_count, values));
      continue;
    }
    ++index;
  }
}

int NeuralNetwork::examples() const {
  return static_cast<int>(targets_.size());
}

void NeuralNetwork::load_targets(const std::string& filename) {
  std::ifstream input(filename);
  const int neuron_count = layers_[layer_count_ - 1].size_;
  std::vector<double> values(neuron_count);
  int index = 0;
  double value = 0.0;
  while (input >> value) {
    values[index] = value;
    if (index == neuron_count - 1) {
      index = 0;
      targets_.push_back(Layer(neuron_count, values));
      continue;
    }
    ++index;
  }
}

void NeuralNetwork::sync_weights(const std::string& filename) {
  std::ifstream input(filename);
  double value = 0.0;
  for (auto& weight_matrix : weights_) {
    for (int row = 0; row < weight_matrix.num_rows(); ++row) {
      for (int col = 0; col < weight_matrix.num_cols(); ++col) {
        input >> value;
        weight_matrix.set_element(row, col, value);
      }
    }
  }
}

void NeuralNetwork::train(int example_index) {
  const Layer target = targets_[example_index];
  layers_[0] = inputs_[example_index];
  layer_calc();

  const Layer final_output = layers_[layers_.size() - 1];
  std::vector<Layer> errors(layers_.size() - 1);
  errors[errors.size() - 1] = target - final_output;

  for (int i = static_cast<int>(errors.size()) - 2; i >= 0; --i) {
    /*
      NetMatrix(gradient, prev_layer) — внешнее произведение
    */
    errors[i] = Layer(layers_[i + 1].size_,
                      weights_[i + 1].transpose() * errors[i + 1].values_);
  }

  for (int i = static_cast<int>(layers_.size()) - 1; i > 0; --i) {
    /*
      This is the derivative of the activation function multiplied by the error.
      The activation function is the sigmoid (σ'(x) = σ(x)·(1−σ(x))).
    */
    const Layer gradient =
        (layers_[i] - 1.0) * (errors[i - 1] * layers_[i]) * learn_coef_;
    /*
      W = W - gradient * prev_layer
    */
    weights_[i - 1] -= NetMatrix(gradient.values_, layers_[i - 1].values_);
  }
}

void NeuralNetwork::query(const std::string& /*filename*/) {
  layers_[0] = inputs_[query_mode_];
  layer_calc();
}

void NeuralNetwork::save_output(const std::string& filename) const {
  std::ofstream output(filename);
  const Layer& output_layer = layers_[layers_.size() - 1];
  for (int i = 0; i < output_layer.size_; ++i) {
    output << output_layer.values_[i] << '\n';
  }
}

void NeuralNetwork::save_weights(const std::string& filename) const {
  std::ofstream output(filename);
  for (const auto& weight_matrix : weights_) {
    for (int row = 0; row < weight_matrix.num_rows(); ++row) {
      for (int col = 0; col < weight_matrix.num_cols(); ++col) {
        output << weight_matrix.element(row, col) << std::setw(10);
      }
      output << '\n';
    }
    output << '\n';
  }
}

void NeuralNetwork::show_weights() const {
  for (const auto& weight_matrix : weights_) {
    for (int row = 0; row < weight_matrix.num_rows(); ++row) {
      for (int col = 0; col < weight_matrix.num_cols(); ++col) {
        std::cout << weight_matrix.element(row, col) << std::setw(10);
      }
      std::cout << '\n';
    }
    std::cout << '\n';
  }
}

void NeuralNetwork::show_output() const {
  const Layer& output_layer = layers_[layers_.size() - 1];
  for (int i = 0; i < output_layer.size_; ++i) {
    std::cout << output_layer.values_[i] << '\n';
  }
}

double NeuralNetwork::sigmoid(double value) const {
  return 1.0 / (1.0 + std::exp(-value));
}

std::vector<double> NeuralNetwork::activation_function(
    std::vector<double> layer_values) {
  for (double& value : layer_values) {
    value = sigmoid(value);
  }
  return layer_values;
}

void NeuralNetwork::apply_bias(std::vector<double>& values) const {
  for (double& value : values) {
    int scale_count = 0;
    double magnitude = std::fabs(value);
    while (magnitude >= 1.0) {
      magnitude /= 10.0;
      ++scale_count;
    }
    if (value > 1.0) {
      value /= 10.0 * scale_count;
    }
    if (value < -1.0) {
      value /= 10.0 * scale_count;
    }
  }
}

void NeuralNetwork::init_weights() {
  weights_.resize(layers_.size() - 1);
  for (std::size_t i = 0; i < layers_.size() - 1; ++i) {
    weights_[i] = NetMatrix(layers_[i + 1].size_, layers_[i].size_);
  }
}

void NeuralNetwork::layer_calc() {
  for (std::size_t i = 0; i < layers_.size() - 1; ++i) {
    layers_[i + 1].values_ =
        activation_function(weights_[i] * layers_[i].values_);
  }
}

NetMatrix NeuralNetwork::gradient_descent(const Layer& error,
                                          const Layer& output,
                                          const Layer& previous) const {
  const Layer gradient = (output - 1.0) * (error * output) * learn_coef_;
  return NetMatrix(gradient.values_, previous.values_);
}
