CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude
TARGET = neuralnet
SRCS = src/main.cc src/layer.cc src/net_matrix.cc src/neural_network.cc
OBJS = $(SRCS:.cc=.o)

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

src/%.o: src/%.cc
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS)
