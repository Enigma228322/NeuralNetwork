#include "neural_network.h"

#include <gtest/gtest.h>

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

namespace {

class NeuralNetworkTest : public ::testing::Test {
 protected:
  void SetUp() override {
    dir_ = std::filesystem::temp_directory_path() /
           ("nn_test_" + std::to_string(::testing::UnitTest::GetInstance()
                                            ->current_test_info()
                                            ->result()
                                            ->start_timestamp()));
    std::filesystem::create_directories(dir_);
  }

  void TearDown() override {
    std::error_code ec;
    std::filesystem::remove_all(dir_, ec);
  }

  std::string Path(const std::string& name) const {
    return (dir_ / name).string();
  }

  void WriteFile(const std::string& name, const std::string& contents) const {
    std::ofstream out(Path(name));
    out << contents;
  }

  std::filesystem::path dir_;
};

TEST_F(NeuralNetworkTest, InferenceComputesSigmoidOfWeightedSum) {
  WriteFile("nodes.txt", "2 1\n");
  WriteFile("weights.txt", "1.0 -1.0\n");
  WriteFile("input.txt", "1.0\n0.0\n");
  WriteFile("targets.txt", "0.0\n");

  NeuralNetwork network(Path("nodes.txt"));
  network.set_learn_coef(1.0);
  network.load_input(Path("input.txt"));
  network.load_targets(Path("targets.txt"));
  network.sync_weights(Path("weights.txt"));

  network.query_mode_ = 0;
  network.query("");
  network.save_output(Path("output.txt"));

  std::ifstream out(Path("output.txt"));
  double value = 0.0;
  out >> value;

  const double expected = 1.0 / (1.0 + std::exp(-1.0));
  // save_output writes with default (6-digit) precision.
  EXPECT_NEAR(value, expected, 1e-5);
}

TEST_F(NeuralNetworkTest, ExampleCountReflectsLoadedTargets) {
  WriteFile("nodes.txt", "2 1\n");
  WriteFile("weights.txt", "0.5 0.5\n");
  WriteFile("input.txt", "0.0\n0.0\n1.0\n1.0\n");
  WriteFile("targets.txt", "0.0\n1.0\n");

  NeuralNetwork network(Path("nodes.txt"));
  network.set_learn_coef(1.0);
  network.load_input(Path("input.txt"));
  network.load_targets(Path("targets.txt"));
  network.sync_weights(Path("weights.txt"));

  EXPECT_EQ(network.examples(), 2);
}

TEST_F(NeuralNetworkTest, TrainingReducesError) {
  WriteFile("nodes.txt", "2 2 1\n");
  WriteFile("weights.txt", "0.1 -0.2 0.3 -0.4 0.5 -0.5\n");
  WriteFile("input.txt", "0.0\n0.0\n1.0\n1.0\n");
  WriteFile("targets.txt", "0.0\n1.0\n");

  NeuralNetwork network(Path("nodes.txt"));
  network.set_learn_coef(0.5);
  network.load_input(Path("input.txt"));
  network.load_targets(Path("targets.txt"));
  network.sync_weights(Path("weights.txt"));

  auto squared_error = [&](int example) {
    network.query_mode_ = example;
    network.query("");
    network.save_output(Path("out.txt"));
    std::ifstream out(Path("out.txt"));
    double v = 0.0;
    out >> v;
    const double target = (example == 0) ? 0.0 : 1.0;
    return (v - target) * (v - target);
  };

  const double err_before = squared_error(0) + squared_error(1);
  for (int i = 0; i < 2000; ++i) network.train(i % 2);
  const double err_after = squared_error(0) + squared_error(1);
  EXPECT_LT(err_after, err_before);
}

}  // namespace
