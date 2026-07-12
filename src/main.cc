#include "neural_network.h"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>

namespace {

constexpr char kNodesFile[] = "Nodes.txt";
constexpr char kInputFile[] = "input_layer.txt";
constexpr char kTargetsFile[] = "targets.txt";
constexpr char kOutputFile[] = "output_layer.txt";
constexpr char kWeightsFile[] = "weights.txt";
constexpr int kDefaultEpochs = 1000;

enum class Mode { kInference, kTrain };

struct Options {
  Mode mode = Mode::kInference;
  int epochs = kDefaultEpochs;
};

void print_usage(const char* program_name) {
  std::cerr << "Usage: " << program_name << " [--train | --inference] "
            << "[--epochs N]\n"
            << "\n"
            << "Options:\n"
            << "  --train       Train the network and save weights\n"
            << "  --inference   Run inference on all inputs (default)\n"
            << "  --epochs N    Number of training iterations (default: "
            << kDefaultEpochs << ")\n";
}

bool parse_int(const std::string& value, int* result) {
  try {
    std::size_t processed = 0;
    const int parsed = std::stoi(value, &processed);
    if (processed != value.size()) {
      return false;
    }
    *result = parsed;
    return true;
  } catch (...) {
    return false;
  }
}

bool parse_args(int argc, char* argv[], Options* options) {
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "--train") {
      options->mode = Mode::kTrain;
    } else if (arg == "--inference") {
      options->mode = Mode::kInference;
    } else if (arg == "--epochs") {
      if (i + 1 >= argc) {
        std::cerr << "Error: --epochs requires a value.\n";
        return false;
      }
      if (!parse_int(argv[++i], &options->epochs) || options->epochs <= 0) {
        std::cerr << "Error: --epochs must be a positive integer.\n";
        return false;
      }
    } else {
      std::cerr << "Error: unknown argument '" << arg << "'.\n";
      return false;
    }
  }
  return true;
}

void run_training(NeuralNetwork* network, int epochs) {
  for (int iteration = 0, example_index = 0; iteration < epochs;
       ++iteration, ++example_index) {
    if (example_index / network->examples() == 1) {
      example_index = 0;
    }
    network->train(example_index);
  }
  network->save_weights(kWeightsFile);
}

void run_inference(NeuralNetwork* network) {
  for (int example_index = 0; example_index < network->examples();
       ++example_index) {
    network->query_mode_ = example_index;
    network->query(kOutputFile);
    network->show_output();
    network->save_output(kOutputFile);
  }
}

}  // namespace

int main(int argc, char* argv[]) {
  Options options;
  if (!parse_args(argc, argv, &options)) {
    print_usage(argv[0]);
    return 1;
  }

  std::srand(static_cast<unsigned>(std::time(nullptr)));

  NeuralNetwork network(kNodesFile);
  network.set_learn_coef(2.0);
  network.load_input(kInputFile);
  network.load_targets(kTargetsFile);
  network.sync_weights(kWeightsFile);

  if (options.mode == Mode::kTrain) {
    run_training(&network, options.epochs);
  } else {
    run_inference(&network);
  }

  return 0;
}
