# Neural Network for Differential Equations

Course work (4th semester). A feedforward neural network that approximates solutions to simple differential equations. Scientific director: Kasatkin A.A.

The project is a C++ implementation built with **clang** and **C++17**. All network configuration and data are read from text files in the `NeuralNet1/` directory.

## How It Works

### Architecture

The network is a fully connected multilayer perceptron:

1. **Input layer** — training samples (e.g. coordinates or parameters).
2. **Hidden layers** — optional; count and size are defined in `Nodes.txt`.
3. **Output layer** — target values the network should predict.

Each layer is a vector of neuron activations. Connections between adjacent layers are stored as weight matrices (`NetMatr`). Forward propagation:

```
next_layer = sigmoid(weights * current_layer)
```

The sigmoid activation function maps values to the range (0, 1).

### Training (backpropagation)

When training is enabled in `src/Source.cpp`, the network:

1. Runs forward pass for one training example.
2. Computes output error: `target - output`.
3. Propagates errors backward through hidden layers.
4. Updates weights with gradient descent: `weights -= learning_rate * gradient`.

The learning rate is set via `SetLearnCoef()`.

### Inference (query mode)

In query mode (default), the network loads saved weights, runs forward pass for each input example, prints results to the console, and writes the last output to `output_layer.txt`.

## Project Structure

```
NeuralNet1/
├── include/
│   ├── INeuralNet.h        # Abstract interface for neural networks
│   ├── NeuralNetwork2.h    # Main implementation (forward pass, backprop, I/O)
│   ├── Layer.h             # Layer vector with element-wise operations
│   └── NetMatr.h           # Matrix class (multiply, transpose, random init)
├── src/
│   └── Source.cpp          # Entry point: load data, train or query
├── Makefile                # Build with clang++
├── Nodes.txt               # Layer sizes (input ... hidden ... output)
├── input_layer.txt         # Training/query inputs
├── targets.txt             # Expected outputs (used for training)
├── weights.txt             # Saved weight matrices
└── output_layer.txt        # Last inference result (generated)
```

## Data File Formats

### `Nodes.txt`

Space-separated neuron counts per layer, left to right:

```
3 1
```

Example above: 3 inputs, 1 output (no hidden layer). A deeper network might look like `10 20 10 2`.

### `input_layer.txt`

Values grouped by input layer size. For 3 inputs, every 3 lines form one example:

```
0
0
1
```

Blank lines between groups are allowed.

### `targets.txt`

One target value per line for each training example (size = output layer size). For a single output neuron:

```
0
0.1
0.2
```

### `weights.txt`

Weight matrices between layers, row by row. Each row contains `MSize()` values; matrices are separated by blank lines. Loaded with `SyncWeights()`; saved with `SaveWeights()` after training.

## Build and Run

Requirements: **clang** with C++17 support (macOS Xcode CLI tools or LLVM).

```bash
cd NeuralNet1
make
./neuralnet
```

Or build manually:

```bash
clang++ -std=c++17 -Wall -Wextra -O2 -Iinclude -o neuralnet src/Source.cpp
```

Clean build artifacts:

```bash
make clean
```

Run from the `NeuralNet1/` directory so relative paths to data files resolve correctly.

## Train vs Query

In `src/Source.cpp`, set the `train` flag:

```cpp
bool train = false;  // query mode (default)
bool train = true;   // train for 1000 iterations, then save weights
```

- **`train = false`** — load weights from `weights.txt`, run inference on all inputs, print and save output.
- **`train = true`** — run 1000 training steps cycling through examples, then overwrite `weights.txt`.

Adjust `SetLearnCoef(2)` and the training loop count as needed.

## Class Overview

| Class | Role |
|-------|------|
| `INeuralNet` | Virtual interface: weights init, input/target loading, query |
| `NeuralNetwork2` | Concrete network: sigmoid, backprop, file I/O |
| `Layer` | Neuron values with `+`, `-`, `*` operations for training math |
| `NetMatr` | Dense matrix: random init, multiply, transpose, element access |

## Example Workflow

1. Edit `Nodes.txt` to define network topology.
2. Prepare `input_layer.txt` and `targets.txt` with matching example counts.
3. Set `train = true`, run `./neuralnet` to train and save weights.
4. Set `train = false`, run again to evaluate and write `output_layer.txt`.
