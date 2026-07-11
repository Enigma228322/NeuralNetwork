#include "neural_network.h"

#include <cstdlib>
#include <ctime>

namespace {

constexpr char kNodesFile[] = "Nodes.txt";
constexpr char kInputFile[] = "input_layer.txt";
constexpr char kTargetsFile[] = "targets.txt";
constexpr char kOutputFile[] = "output_layer.txt";
constexpr char kWeightsFile[] = "weights.txt";

}  // namespace

int main() {
  std::srand(static_cast<unsigned>(std::time(nullptr)));

  NeuralNetwork network(kNodesFile);
  network.set_learn_coef(2.0);
  network.load_input(kInputFile);
  network.load_targets(kTargetsFile);
  network.sync_weights(kWeightsFile);

  const bool train = false;
  if (train) {
    for (int iteration = 0, example_index = 0; iteration < 1000;
         ++iteration, ++example_index) {
      if (example_index / network.examples() == 1) {
        example_index = 0;
      }
      network.train(example_index);
    }
    network.save_weights(kWeightsFile);
  } else {
    for (int example_index = 0; example_index < network.examples();
         ++example_index) {
      network.query_mode_ = example_index;
      network.query(kOutputFile);
      network.show_output();
      network.save_output(kOutputFile);
    }
  }

  return 0;
}
