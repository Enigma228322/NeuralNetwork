#include "neural_network.h"

#include "file_io.h"

#include <cmath>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <utility>

NeuralNetwork::NeuralNetwork(const std::string& filename) {
  std::ifstream input(filename);
  int layer_size = 0;
  while (input >> layer_size) {
    layers_.emplace_back(layer_size);
    ++layer_count_;
  }
  init_weights();
}

void NeuralNetwork::set_learn_coef(double learn_coef) {
  learn_coef_ = learn_coef;
}

void NeuralNetwork::load_input(const std::string& filename) {
  const std::vector<double> flat = file_io::ReadAllDoubles(filename);
  const int neuron_count = layers_[0].size_;
  if (neuron_count <= 0) return;
  const std::size_t count = flat.size() / static_cast<std::size_t>(neuron_count);
  inputs_.reserve(inputs_.size() + count);
  for (std::size_t i = 0; i < count; ++i) {
    std::vector<double> chunk(
        flat.begin() + static_cast<std::ptrdiff_t>(i * neuron_count),
        flat.begin() + static_cast<std::ptrdiff_t>((i + 1) * neuron_count));
    inputs_.emplace_back(neuron_count, std::move(chunk));
  }
}

int NeuralNetwork::examples() const {
  return static_cast<int>(targets_.size());
}

void NeuralNetwork::load_targets(const std::string& filename) {
  const std::vector<double> flat = file_io::ReadAllDoubles(filename);
  const int neuron_count = layers_[layer_count_ - 1].size_;
  if (neuron_count <= 0) return;
  const std::size_t count = flat.size() / static_cast<std::size_t>(neuron_count);
  targets_.reserve(targets_.size() + count);
  for (std::size_t i = 0; i < count; ++i) {
    std::vector<double> chunk(
        flat.begin() + static_cast<std::ptrdiff_t>(i * neuron_count),
        flat.begin() + static_cast<std::ptrdiff_t>((i + 1) * neuron_count));
    targets_.emplace_back(neuron_count, std::move(chunk));
  }
}

void NeuralNetwork::sync_weights(const std::string& filename) {
  const std::vector<double> flat = file_io::ReadAllDoubles(filename);
  std::size_t idx = 0;
  for (auto& weight_matrix : weights_) {
    for (int row = 0; row < weight_matrix.num_rows(); ++row) {
      for (int col = 0; col < weight_matrix.num_cols(); ++col) {
        const double value = (idx < flat.size()) ? flat[idx] : 0.0;
        weight_matrix.set_element(row, col, value);
        ++idx;
      }
    }
  }
}

void NeuralNetwork::train(int example_index) {
  const Layer& target = targets_[example_index];
  layers_[0] = inputs_[example_index];
  layer_calc();

  const std::size_t layers_count = layers_.size();
  std::vector<Layer> errors(layers_count - 1);
  errors.back() = target - layers_.back();

  for (int i = static_cast<int>(errors.size()) - 2; i >= 0; --i) {
    /*
      NetMatrix(gradient, prev_layer) — внешнее произведение
    */
    errors[i] = Layer(
        layers_[i + 1].size_,
        weights_[i + 1].transpose_multiply(errors[i + 1].values_));
  }

  for (int i = static_cast<int>(layers_count) - 1; i > 0; --i) {
    /*
      This is the derivative of the activation function multiplied by the error.
      The activation function is the sigmoid (σ'(x) = σ(x)·(1−σ(x))).
    */
    const double scale = (errors[i - 1] * layers_[i]) * learn_coef_;
    const int layer_size = layers_[i].size_;
    std::vector<double> gradient(layer_size);
    const std::vector<double>& layer_values = layers_[i].values_;
    for (int j = 0; j < layer_size; ++j) {
      gradient[j] = (layer_values[j] - 1.0) * scale;
    }
    /*
      W -= outer(gradient, prev_layer)
    */
    weights_[i - 1].subtract_outer_product(gradient, layers_[i - 1].values_);
  }
}

void NeuralNetwork::query(const std::string& /*filename*/) {
  layers_[0] = inputs_[query_mode_];
  layer_calc();
}

void NeuralNetwork::save_output(const std::string& filename) const {
  file_io::Writer writer(filename);
  const Layer& output_layer = layers_.back();
  for (int i = 0; i < output_layer.size_; ++i) {
    writer.append_double(output_layer.values_[i]);
    writer.append_char('\n');
  }
}

void NeuralNetwork::save_weights(const std::string& filename) const {
  file_io::Writer writer(filename);
  for (const auto& weight_matrix : weights_) {
    const int rows = weight_matrix.num_rows();
    const int cols = weight_matrix.num_cols();
    for (int row = 0; row < rows; ++row) {
      if (cols > 0) {
        writer.append_double(weight_matrix.element(row, 0));
      }
      for (int col = 1; col < cols; ++col) {
        writer.append_double_padded(weight_matrix.element(row, col), 10);
      }
      writer.append_char('\n');
    }
    writer.append_char('\n');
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
  const Layer& output_layer = layers_.back();
  for (int i = 0; i < output_layer.size_; ++i) {
    std::cout << output_layer.values_[i] << '\n';
  }
}

double NeuralNetwork::sigmoid(double value) {
  return 1.0 / (1.0 + std::exp(-value));
}

std::vector<double> NeuralNetwork::activation_function(
    std::vector<double> layer_values) {
  for (double& value : layer_values) {
    value = sigmoid(value);
  }
  return layer_values;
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
